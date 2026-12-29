/* The sound engine: three effect channels and three song channels.
 *
 * Each frame the vertical blank runs the effects, then the songs. A
 * channel's `requests` holds one bit per requested sound; the highest set bit
 * plays. The routine writes four frequency bytes for its voice and
 * returns the volume, which the caller stores in the voice's volume byte.
 * vblank copies those bytes to the sound hardware at the start of the
 * next frame.
 */
#include "game.h"

#include <string.h>

/* ROM tables. */
#define VOLUME_TYPES   0x2F02u /* jump table for the 16 envelope types */
#define NOTE_DURATIONS 0x3BB0u /* frames per note, by bits 7-5 of a note */
#define NOTE_FREQS     0x3BB8u /* base frequency, by bits 3-0 of a note */
#define EFFECTS_CH1    0x3B30u /* 8 bytes per effect bit */
#define EFFECTS_CH2    0x3B40u
#define EFFECTS_CH3    0x3B80u
#define SONGS_CH1      0x3BC8u /* song pointers per channel */
#define SONGS_CH2      0x3BCCu
#define SONGS_CH3      0x3BD0u

/* Song bytes from $F0 up are commands. */
enum {
	SONG_JUMP = 0xF0,     /* the next word is the new song pointer */
	SONG_SELECT = 0xF1,   /* the next byte sets the wave select */
	SONG_OCTAVE = 0xF2,   /* the next byte sets the octave */
	SONG_VOLUME = 0xF3,   /* the next byte sets the volume */
	SONG_TYPE = 0xF4,     /* the next byte sets the envelope type */
	SONG_END = 0xFF       /* clear this song's bit */
};

static uint8_t swap_nibbles(uint8_t v)
{
	return (uint8_t)((uint8_t)(v << 4) | (v >> 4));
}

/* Stop the channel's current sound. Returns the volume, 0. */
static uint8_t silence(SoundChannel *ch, uint8_t *freq)
{
	if (ch->active_bit == 0)
		return 0;
	ch->active_bit = 0;
	ch->dir = 0;
	ch->freq = 0;
	ch->volume = 0;
	freq[0] = 0;
	freq[1] = 0;
	freq[2] = 0;
	freq[3] = 0;
	return 0;
}

/* Lower the volume by one, stopping at 0. */
static uint8_t fade(SoundChannel *ch)
{
	uint8_t v = (uint8_t)(ch->volume & 0x0Fu);

	if (v == 0)
		return 0;
	ch->volume = --v;
	return v;
}

/* $2F22-$2F54. Each higher decay setting doubles the period. The
 * unused envelope slots preserve the low byte from the ROM table. */
static uint8_t envelope(Board *b, SoundChannel *ch)
{
	if (ch->type == 0)
		return ch->volume;
	if (ch->type > 4)
		return rom8(b, (uint16_t)(VOLUME_TYPES + 2u * ch->type));
	unsigned mask = (1u << (ch->type - 1)) - 1u;
	return (b->ram.sound_counter & mask) ? ch->volume : fade(ch);
}

/* Store a frequency as the voice's four nibble bytes. Each byte also
 * keeps the other nibble; the hardware ignores the top four bits. */
static uint8_t set_freq(Board *b, SoundChannel *ch, uint8_t *freq, uint16_t f)
{
	freq[0] = (uint8_t)f;
	freq[1] = swap_nibbles((uint8_t)f);
	freq[2] = (uint8_t)(f >> 8);
	freq[3] = swap_nibbles((uint8_t)(f >> 8));
	return envelope(b, ch);
}

static uint8_t set_shifted_freq(Board *b, SoundChannel *ch, uint8_t *freq,
				uint8_t base, uint8_t shift)
{
	uint16_t f = base;

	while (shift-- != 0)
		f = (uint16_t)(f << 1);
	return set_freq(b, ch, freq, f);
}

/* A song note's frequency. Bit 4 of the note raises it an octave. */
static uint8_t song_freq(Board *b, SoundChannel *ch, uint8_t *freq)
{
	uint8_t shift = (uint8_t)(((ch->dir & 0x10u) ? 1u : 0u) + ch->sequence.octave);

	return set_shifted_freq(b, ch, freq, ch->freq, shift);
}

/* Start a note. Bits 7-5 pick the duration. Bits 4-0, when not zero,
 * are the pitch; zero holds the previous pitch. */
static uint8_t play_note(Board *b, SoundChannel *ch, uint8_t *freq, uint8_t note)
{
	if ((note & 0x1Fu) != 0)
		ch->dir = note;
	ch->volume = (ch->type & 0x08u) ? 0 : ch->sequence.volume0;
	ch->duration = rom8(b, (uint16_t)(NOTE_DURATIONS + (note >> 5)));
	if ((note & 0x1Fu) != 0)
		ch->freq = rom8(b, (uint16_t)(NOTE_FREQS + (note & 0x0Fu)));
	return song_freq(b, ch, freq);
}

static uint8_t song_byte(Board *b, SoundChannel *ch)
{
	return rom8(b, ch->sequence.position++);
}

/* Run song bytes from `p` until a note plays. */
static uint8_t run_song(Board *b, SoundChannel *ch, uint8_t *freq, uint16_t p)
{
	ch->sequence.position = p;
	for (;;) {
		uint8_t op = song_byte(b, ch);

		if (op < SONG_JUMP)
			return play_note(b, ch, freq, op);
		switch (op) {
		case SONG_JUMP:
			ch->sequence.position = rom16(b, ch->sequence.position);
			break;
		case SONG_SELECT:
			ch->sequence.select = song_byte(b, ch);
			break;
		case SONG_OCTAVE:
			ch->sequence.octave = song_byte(b, ch);
			break;
		case SONG_VOLUME:
			ch->sequence.volume0 = song_byte(b, ch);
			break;
		case SONG_TYPE:
			ch->type = song_byte(b, ch);
			break;
		case SONG_END:
			/* The bytes after the end marker still run. */
			ch->requests &= (uint8_t)~ch->active_bit;
			silence(ch, freq);
			break;
		default:
			break; /* $F5-$FE do nothing */
		}
	}
}

/* The highest set bit of a nonzero mask, and its index 0-7. */
static uint8_t top_bit(uint8_t mask, uint8_t *index)
{
	uint8_t bit = 0x80;
	uint8_t i = 7;

	while ((mask & bit) == 0) {
		bit >>= 1;
		i--;
	}
	*index = i;
	return bit;
}

/* One song channel. Returns the volume. */
static uint8_t song_channel(Board *b, SoundChannel *ch, uint8_t *freq,
			    uint16_t table)
{
	uint8_t index;
	uint8_t bit;

	if (ch->requests == 0)
		return silence(ch, freq);
	bit = top_bit(ch->requests, &index);
	if ((ch->active_bit & bit) == 0) {
		ch->active_bit = bit;
		return run_song(b, ch, freq, rom16(b, (uint16_t)(table + 2u * index)));
	}
	if (--ch->duration != 0)
		return song_freq(b, ch, freq);
	return run_song(b, ch, freq, ch->sequence.position);
}

/* An effect's frequency: step it, then shift by the octave. */
static uint8_t effect_freq(Board *b, SoundChannel *ch, uint8_t *freq)
{
	ch->freq = (uint8_t)(ch->freq + ch->sweep.step);
	return set_shifted_freq(b, ch, freq, ch->freq,
				(uint8_t)((ch->sweep.shape & 0x70u) >> 4));
}

/* Copy the effect's 8 table bytes and set up its first sweep. */
static void load_effect(Board *b, SoundChannel *ch, uint16_t table,
			uint8_t index)
{
	uint16_t src = (uint16_t)(table + 8u * index);
	memcpy(&ch->sweep, &b->rom[src], sizeof ch->sweep);
	ch->duration = (uint8_t)(ch->sweep.length & 0x7Fu);
	ch->freq = ch->sweep.base;
	ch->type = (uint8_t)(ch->sweep.volume0 >> 4);
	if ((ch->type & 0x08u) == 0) {
		ch->volume = ch->sweep.volume0;
		ch->dir = 0;
	}
}

/* One effect channel. Returns the volume. */
static uint8_t effect_channel(Board *b, SoundChannel *ch, uint8_t *freq,
			      uint16_t table)
{
	for (;;) {
		uint8_t index;
		uint8_t bit;

		if (ch->requests == 0)
			return silence(ch, freq);
		bit = top_bit(ch->requests, &index);
		if ((ch->active_bit & bit) == 0) {
			ch->active_bit = bit;
			load_effect(b, ch, table, index);
		}
		if (--ch->duration != 0)
			return effect_freq(b, ch, freq);

		/* End of a sweep. The last repeat clears the request. */
		if (ch->sweep.repeats != 0 && --ch->sweep.repeats == 0) {
			ch->requests &= (uint8_t)~bit;
			continue;
		}
		ch->duration = (uint8_t)(ch->sweep.length & 0x7Fu);
		if (ch->sweep.length & 0x80u) {
			/* Sweep back and forth. Every other sweep is the way back. */
			ch->sweep.step = (uint8_t)-ch->sweep.step;
			if ((ch->dir & 0x01u) == 0) {
				ch->dir |= 0x01u;
				return effect_freq(b, ch, freq);
			}
			/* A round trip is complete. */
			ch->dir &= (uint8_t)~0x01u;
		}
		ch->sweep.base = (uint8_t)(ch->sweep.base + ch->sweep.repeat_step);
		ch->freq = ch->sweep.base;
		ch->sweep.volume0 = (uint8_t)(ch->sweep.volume0 + ch->sweep.volume_step);
		if ((ch->type & 0x08u) == 0)
			ch->volume = ch->sweep.volume0;
		return effect_freq(b, ch, freq);
	}
}

/* $2D0C. Effects write four frequency nibbles to each voice. */
void sound_effects(Board *b)
{
	WorkRam *ram = &b->ram;
	Voices *v = &ram->voices;
	v->volume = effect_channel(b, &ram->effect[0], v->freq, EFFECTS_CH1);
	v->second.volume = effect_channel(b, &ram->effect[1], v->second.freq, EFFECTS_CH2);
	v->third.volume = effect_channel(b, &ram->effect[2], v->third.freq, EFFECTS_CH3);
	v->freq[4] = 0;
}

/* $2CC1. An active sequence overrides the corresponding effect. */
void sound_songs(Board *b)
{
	WorkRam *ram = &b->ram;
	Voices *v = &ram->voices;
	uint8_t *freq[] = { v->freq, v->second.freq, v->third.freq };
	uint8_t *volume[] = { &v->volume, &v->second.volume, &v->third.volume };
	static const uint16_t table[] = { SONGS_CH1, SONGS_CH2, SONGS_CH3 };
	for (unsigned i = 0; i < 3; ++i) {
		SoundChannel *ch = &ram->wave[i];
		uint8_t level = song_channel(b, ch, freq[i], table[i]);
		if (ch->requests)
			*volume[i] = level;
	}
}
