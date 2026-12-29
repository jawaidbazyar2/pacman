#ifdef __APPLE__
#define _DARWIN_C_SOURCE
#else
#define _POSIX_C_SOURCE 200809L
#endif
#include "lift.h"

#include <SDL3/SDL.h>

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <unistd.h>
#define LIFT_AUDIO_HZ 48000
#define LIFT_SAMPLES_PER_FRAME 792
#define LIFT_FRAME_NS 16500000ull

static const char *k_rom = "build/pacman.bin";
static const char *k_tiles = "pacman/pacman.5e";
static const char *k_sprites = "pacman/pacman.5f";
static const char *k_color = "pacman/82s123.7f";
static const char *k_palette = "pacman/82s126.4a";
static const char *k_wave = "pacman/82s126.1m";

static void usage(void)
{
	fprintf(stderr,
		"usage: pacman-idiom [--rom PATH] [--record DIR [--frames N [--play1]] | --replay DIR [--video] | --check N]\n"
		"  Use make idiom-check for arcade recordings, then replay build/idiom/reference/NAME.\n"
		"  keypad 8/4/6/2 move, 0 coin, Enter 1P, keypad + or top-row 2 for 2P, F9 record, Esc quit\n");
}

static void load_assets(Board *b)
{
	video_load(b, k_tiles, k_sprites, k_color, k_palette);
	audio_load(b, k_wave);
	if (!b->gfx.have_gfx)
		fprintf(stderr, "pacman-idiom: tile/sprite ROMs not found, using a fallback picture\n");
	if (!b->audio.have_prom)
		fprintf(stderr, "pacman-idiom: waveform PROM not found, sound stays silent\n");
}

static int run_check(Board *b, int n)
{
	uint8_t *recs = malloc((size_t)n * LIFT_FRAME_BYTES);
	if (!recs) {
		fprintf(stderr, "pacman-idiom: out of memory\n");
		return 1;
	}

	for (int i = 0; i < n; i++) {
		board_frame(b);
		if (b->mismatch) {
			free(recs);
			return 1;
		}
		memcpy(recs + (size_t)i * LIFT_FRAME_BYTES, b->corpus.packed, LIFT_FRAME_BYTES);
	}

	b->frame_index = 0;
	b->mismatch = 0;
	game_reset(b);

	for (int i = 0; i < n; i++) {
		board_frame(b);
		if (b->mismatch) {
			free(recs);
			return 1;
		}
		if (memcmp(recs + (size_t)i * LIFT_FRAME_BYTES, b->corpus.packed,
			   LIFT_FRAME_BYTES) != 0) {
			char detail[96];
			corpus_diff_at(recs + (size_t)i * LIFT_FRAME_BYTES, b->corpus.packed,
				       detail, sizeof detail);
			fprintf(stderr, "idiom-check: attract diverge at frame %d: %s\n",
				i, detail);
			free(recs);
			return 1;
		}
	}

	const char *dir = "build/idiom/check-corpus";
	b->frame_index = 0;
	b->mismatch = 0;
	game_reset(b);
	if (corpus_open_record(b, dir) != 0) {
		fprintf(stderr, "idiom-check: cannot record %s\n", dir);
		free(recs);
		return 1;
	}
	for (int i = 0; i < n && !b->mismatch; i++)
		board_frame(b);
	corpus_close(b);
	if (b->mismatch) {
		fprintf(stderr, "idiom-check: %s\n", b->corpus.mismatch_msg);
		free(recs);
		return 1;
	}

	if (corpus_open_replay(b, dir) != 0) {
		fprintf(stderr, "idiom-check: cannot replay %s\n", dir);
		free(recs);
		return 1;
	}
	for (int i = 0; i < n; i++) {
		board_frame(b);
		if (b->mismatch) {
			fprintf(stderr, "idiom-check: replay mismatch: %s\n",
				b->corpus.mismatch_msg);
			corpus_close(b);
			free(recs);
			return 1;
		}
	}
	corpus_close(b);
	free(recs);
	printf("idiom-check: %d frames, cold starts and replay ok\n", n);
	return 0;
}

static int replay_headless(Board *b)
{
	while (b->frame_index < b->corpus.play_count && !b->mismatch)
		board_frame(b);
	if (b->mismatch) {
		fprintf(stderr, "pacman-idiom: trace mismatch: %s\n", b->corpus.mismatch_msg);
		return 1;
	}
	if (fgetc(b->corpus.inputs) != EOF) {
		fprintf(stderr, "pacman-idiom: trailing input records\n");
		return 1;
	}
	printf("pacman-idiom: replay %u frames ok\n", b->corpus.play_count);
	return 0;
}

static int parse_count(const char *text)
{
	char *end;
	long value = strtol(text, &end, 10);
	return end != text && !*end && value > 0 && value <= INT_MAX ? (int)value : 0;
}

static char *session_dir(void)
{
	mkdir("corpus", 0755);
	mkdir("corpus/idiom", 0755);
	time_t now = time(NULL);
	struct tm tm;
	localtime_r(&now, &tm);
	char *dir = malloc(80);
	if (!dir)
		return NULL;
	strftime(dir, 80, "corpus/idiom/session-%Y%m%d-%H%M%S-XXXXXX", &tm);
	if (mkdtemp(dir))
		return dir;
	free(dir);
	return NULL;
}

static int play(Board *b)
{
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
		fprintf(stderr, "pacman-idiom: SDL_Init: %s\n", SDL_GetError());
		return 1;
	}

	SDL_Window *win = SDL_CreateWindow("Pac-Man",
	             LIFT_SCREEN_W * 3, LIFT_SCREEN_H * 3, 0);
	SDL_Renderer *ren = win ? SDL_CreateRenderer(win, NULL) : NULL;
	SDL_Texture *tex = ren ? SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGB24,
	                   SDL_TEXTUREACCESS_STREAMING, LIFT_SCREEN_W, LIFT_SCREEN_H) : NULL;
	uint8_t *pixels = malloc((size_t)LIFT_SCREEN_W * LIFT_SCREEN_H * 3);
	if (!tex || !pixels) {
		fprintf(stderr, "pacman-idiom: video: %s\n", pixels ? SDL_GetError() : "out of memory");
		free(pixels);
		SDL_Quit();
		return 1;
	}
	SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);

	SDL_AudioSpec spec;
	SDL_zero(spec);
	spec.format = SDL_AUDIO_F32;
	spec.channels = 1;
	spec.freq = LIFT_AUDIO_HZ;
	/* One small hardware buffer. The default queue was holding a third of a second. */
	SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "512");
	SDL_AudioStream *audio = SDL_OpenAudioDeviceStream(
		SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
	float samples[LIFT_SAMPLES_PER_FRAME];
	if (audio)
		SDL_ResumeAudioStreamDevice(audio);

	uint64_t t0 = SDL_GetTicksNS();
	uint32_t shown = 0;
	int rc = 0;

	while (!b->input.quit) {
		SDL_Event ev;
		while (SDL_PollEvent(&ev)) {
			if (ev.type == SDL_EVENT_QUIT)
				b->input.quit = 1;
			if (ev.type == SDL_EVENT_KEY_DOWN && !ev.key.repeat) {
				if (ev.key.scancode == SDL_SCANCODE_ESCAPE)
					b->input.quit = 1;
				if (ev.key.scancode == SDL_SCANCODE_F9)
					b->input.toggle_record = 1;
			}
		}
		if (b->input.quit)
			break;

		if (b->input.toggle_record && !b->corpus.replaying) {
			b->input.toggle_record = 0;
			if (b->corpus.recording) {
				corpus_close(b);
				fprintf(stderr, "pacman-idiom: recording stopped\n");
			} else {
				char *dir = session_dir();
				game_reset(b);
				b->frame_index = 0;
				b->mismatch = 0;
				if (dir && corpus_open_record(b, dir) == 0)
					fprintf(stderr, "pacman-idiom: recording %s\n", dir);
				else
					fprintf(stderr, "pacman-idiom: could not start recording\n");
				free(dir);
				t0 = SDL_GetTicksNS();
				shown = 0;
			}
		}

		if (!b->corpus.replaying)
			input_poll(b);
		board_frame(b);
		if (b->mismatch) {
			fprintf(stderr, "pacman-idiom: trace mismatch: %s\n",
				b->corpus.mismatch_msg);
			rc = 1;
			break;
		}
		video_render(b, pixels, LIFT_SCREEN_W * 3);
		SDL_UpdateTexture(tex, NULL, pixels, LIFT_SCREEN_W * 3);
		SDL_RenderTexture(ren, tex, NULL, NULL);
		SDL_RenderPresent(ren);
		if (audio) {
			/* Keep at most two frames queued. A startup hitch used to
			 * fast-forward the loop and leave a third of a second sitting here. */
			int queued = SDL_GetAudioStreamQueued(audio);
			if (queued > (int)sizeof samples * 2)
				SDL_ClearAudioStream(audio);
			audio_render(b, samples, LIFT_SAMPLES_PER_FRAME);
			SDL_PutAudioStreamData(audio, samples,
					       (int)sizeof samples);
		}

		/* Video replays use the same cadence as live input. */
		shown++;
		uint64_t target = t0 + (uint64_t)shown * LIFT_FRAME_NS;
		uint64_t now = SDL_GetTicksNS();
		if (now < target)
			SDL_DelayNS(target - now);
		else if (now > target + LIFT_FRAME_NS)
			t0 = now - (uint64_t)shown * LIFT_FRAME_NS;
		if (b->corpus.replaying && b->frame_index == b->corpus.play_count) {
			if (fgetc(b->corpus.inputs) != EOF) {
				fprintf(stderr, "pacman-idiom: trailing input records\n");
				rc = 1;
			}
			break;
		}
	}

	free(pixels);
	if (tex)
		SDL_DestroyTexture(tex);
	if (ren)
		SDL_DestroyRenderer(ren);
	if (win)
		SDL_DestroyWindow(win);
	if (audio)
		SDL_DestroyAudioStream(audio);
	SDL_Quit();
	return rc;
}

/* Drive active-low switches only. The game code handles all state changes. */
static int record_frames(Board *b, int n, int play1)
{
	for (int i = 0; i < n; i++) {
		if (play1) {
			static const uint8_t turns[] = {2, 1, 4, 1, 2, 8, 4, 8};
			b->input.clear_in0 = (i >= 400 && i < 406) ? 0x20 : 0;
			b->input.clear_in1 = (i >= 450 && i < 456) ? 0x20 : 0;
			if (i >= 700)
				b->input.clear_in0 = turns[((i - 700) / 48) % 8];
		}
		board_frame(b);
		if (b->mismatch) {
			fprintf(stderr, "pacman-idiom: %s\n", b->corpus.mismatch_msg);
			return 1;
		}
	}
	printf("pacman-idiom: recorded %d frames in %s\n", n, b->corpus.dir);
	return 0;
}

int main(int argc, char **argv)
{
	const char *record = NULL;
	const char *replay = NULL;
	int check_n = 0, frames = 0, play1 = 0;
	int video = 0;

	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "--rom") == 0 && i + 1 < argc) {
			k_rom = argv[++i];
		} else if (strcmp(argv[i], "--record") == 0 && i + 1 < argc) {
			record = argv[++i];
		} else if (strcmp(argv[i], "--replay") == 0 && i + 1 < argc) {
			replay = argv[++i];
		} else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) {
			frames = parse_count(argv[++i]);
			if (frames <= 0)
				return 1;
		} else if (strcmp(argv[i], "--play1") == 0) {
			play1 = 1;
		} else if (strcmp(argv[i], "--video") == 0) {
			video = 1;
		} else if (strcmp(argv[i], "--check") == 0 && i + 1 < argc) {
			check_n = parse_count(argv[++i]);
			if (!check_n)
				return 1;
		} else if (strcmp(argv[i], "--help") == 0) {
			usage();
			return 0;
		} else {
			usage();
			return 1;
		}
	}

	if ((record && replay) || (check_n && (record || replay || video)) ||
	    (frames && !record) || (play1 && !frames)) {
		usage();
		return 1;
	}
	Board *b = calloc(1, sizeof *b);
	if (!b) {
		fprintf(stderr, "pacman-idiom: out of memory\n");
		return 1;
	}
	board_init(b);
	board_load_rom(b, k_rom);
	load_assets(b);

	int rc = 0;
	if (check_n > 0) {
		rc = run_check(b, check_n);
	} else if (replay) {
		if (corpus_open_replay(b, replay) != 0)
			rc = 1;
		else if (video)
			rc = play(b);
		else
			rc = replay_headless(b);
	} else {
		if (record && corpus_open_record(b, record) != 0) {
			fprintf(stderr, "pacman-idiom: cannot record %s\n", record);
			rc = 1;
		} else if (frames)
			rc = record_frames(b, frames, play1);
		else
			rc = play(b);
	}

	corpus_close(b);
	free(b);
	return rc;
}
