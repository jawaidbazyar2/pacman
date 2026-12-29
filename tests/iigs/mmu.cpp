/* Run both the 65816 host and the 65816 game between frame boundaries.
 * The small map models just the devices the fixed-address build touches.
 * The full emulator test checks actual DOC state and video timing. */
#include <cstdint>
#include <cstdio>
#include <memory>
#include "cpus/cpu_65816_impl.hpp"

namespace {
class TestBus final : public MMU {
public:
	uint8_t ram[0xc0000] = {};  // $07..$0B hold the recorded switch reads
	uint8_t doc[256] = {}, waves[65536] = {};
	uint8_t lang = 0xb8, speed = 4, ctl = 0, sound_data = 0;
	uint8_t vector[4] = {0x5c, 0x78, 0x56, 0x03}, scb[256] = {};
	uint8_t inten = 0x1f, adb = 0x54, vgc = 0x07;
	uint8_t video = 0, shadow = 0xff;
	bool motor = true;
	uint16_t addr = 0;
	unsigned dirty_cells = 0;
	NClock clock;
	cpu_state cpu{PROCESSOR_65816};
	bool failed = false;
	bool boundary = false, initialized = false;
	uint8_t line = 0;
	unsigned irq_count = 0;
	uint32_t jitter = 1;

	TestBus() : MMU(1, 256) {
		cpu.set_mmu(this);
		cpu.cpun = std::make_unique<CPU65816T<TraceDisabled>>(&clock);
		cpu.core = cpu.cpun.get();
		cpu.trace = false;
		cpu.E = 0;
		cpu.p = 4;
		cpu.pb = 2;
		cpu.pc = 0;
		cpu.irq_active = cpu.irq_asserted = cpu.rdy = cpu._reset_pending = false;
		cpu.halt = 0;
	}

	ReadRange get_read_range(uint32_t a) override {
		// A cached read must never bypass the soft switches in $00 or $01.
		if (a < 0x20000)
			return {};
		if (a < sizeof ram)
			return {ram + (a & 0xff0000), a & 0xff0000, 0x10000};
		return {};
	}

	void fault(const char *op, uint32_t a) {
		if (!failed)
			fprintf(stderr, "unexpected %s at $%06X\n", op, a);
		failed = cpu.clock_stopped = true;
	}

	// Replay normally has no live input. In the stress pass, mimic the
	// native ROM entry and preempt at varying instruction boundaries,
	// including inside blits and game code. The full IIgs checks timing.
	void scan_irq(uint8_t scanline) {
		const cpu_regs saved = cpu;
		line = scanline;
		vgc = 0xa2;
		cpu.irq_asserted = true;
		for (int i = 0; i < 64 && !cpu.clock_stopped; ++i) {
			cpu.cpun->execute_batch(&cpu, 1);
			if (!cpu.irq_asserted && !cpu.I) break;  // RTI
		}
		if (cpu.irq_asserted || cpu.pc != saved.pc || cpu.pb != saved.pb ||
		    cpu.db != saved.db || cpu.d != saved.d || cpu.sp != saved.sp ||
		    cpu.p != saved.p || cpu.E != saved.E || cpu.a != saved.a ||
		    cpu.x != saved.x || cpu.y != saved.y)
			fault("IRQ register change", (saved.pb << 16) | saved.pc);
		++irq_count;
	}

	uint8_t read(uint32_t a) override {
		if (a < 0x20000 && (a & 0xff00) == 0xc000) {
			fault("I/O read", a);
			return 0;
		}
		if (a < sizeof ram)
			return ram[a];
		if ((a & ~3u) == 0xe10010) return vector[a & 3];
		if ((a >> 8) == 0xe19d) return scb[a & 255];
		switch (a) {
		case 0xe0c000: case 0xe0c010: case 0xe0c025: return 0;
		case 0xe0c023: return vgc;
		case 0xe0c027: return adb;
		case 0xe0c041: return inten;
		case 0xe0c02b: return lang;
		case 0xe0c02e: return 0x80 | (line >> 1);
		case 0xe0c064: case 0xe0c065: return line == 160 ? 0x80 : 0;
		case 0xe0c070: return 0;
		case 0xe0c036: return speed;
		case 0xe0c0e8: motor = false; return 0;
		case 0xe0c03c: return ctl;
		case 0xe0c03d: {
			uint8_t value = sound_data;
			sound_data = (ctl & 0x40) ? waves[addr] : doc[addr & 255];
			if (ctl & 0x20) ++addr;
			return value;
		}
		case 0xe0c03e: return addr & 255;
		case 0xe0c03f: return addr >> 8;
		case 0xe100ca: return 7;
		default: fault("read", a); return 0;
		}
	}

	void write(uint32_t a, uint8_t v) override {
		if (a < sizeof ram) {
			if ((a & 0xffff00) == 0xc000 ||
			    (a >= 0x10000 && (a < 0x12000 || (a > 0x19e1f && a < 0x20000))) ||
			    (a >= 0x30000 && a < 0x40000) || (a >= 0x50000 && a < 0x64000) ||
			    a >= 0x70000) {
				fault("write", a);
				return;
			}
			ram[a] = v;
			if ((a >> 8) == 0x19d && !(shadow & 8)) scb[a & 255] = v;
			// DIRTY_COUNT is a word, cleared immediately after the tile pass.
			if (a == 0x4a801 && (v || ram[a-1]))
				dirty_cells = (unsigned(v) << 8) | ram[a-1];
			// Skip the initialization store but count the wrap at 65536.
			if (a == 0x4a901) {
				if (initialized) boundary = cpu.clock_stopped = true;
				initialized = true;
			}
			return;
		}
		if ((a & ~3u) == 0xe10010) { vector[a & 3] = v; return; }
		if ((a >> 8) == 0xe19d) { scb[a & 255] = v; return; }
		switch (a) {
		case 0xe0c023: vgc = (vgc & 0xf8) | (v & 7); break;
		case 0xe0c027: adb = v & 0x54; break;
		case 0xe0c032:
			vgc &= v | 0x9f;
			if (!(vgc & 0x20)) {
				vgc &= 0x7f;
				cpu.irq_asserted = false;
			}
			break;
		case 0xe0c041: inten = v & 0x1f; break;
		case 0xe0c029: video = v; break;
		case 0xe0c034: case 0xe0c050: break;
		case 0xe0c035: shadow = v; break;
		case 0xe0c02b: lang = v; break;
		case 0xe0c036: speed = v; break;
		case 0xe0c03c:
			if ((v & 15) != 7) fault("amplifier change", a);
			ctl = v;
			break;
		case 0xe0c03e: addr = (addr & 0xff00) | v; break;
		case 0xe0c03f: addr = (addr & 0xff) | (v << 8); break;
		case 0xe0c03d:
			if (ctl & 0x40) waves[addr] = v;
			else if (addr < 256) doc[addr] = v;
			else fault("DOC write", addr);
			if (ctl & 0x20) ++addr;
			break;
		default: fault("write", a);
		}
	}
};
std::unique_ptr<TestBus> bus;
}

extern "C" uint8_t *start_test() {
	bus = std::make_unique<TestBus>();
	return bus->ram;
}
extern "C" uint8_t *doc_regs() { return bus->doc; }
extern "C" uint8_t *doc_waves() { return bus->waves; }
extern "C" int ram_size() { return sizeof bus->ram; }

extern "C" void enable_test_irqs() {
	// $FFEE -> $FF00: CLV / JML $E10010. No ROM needed on this MMU.
	bus->ram[0xffee] = 0;
	bus->ram[0xffef] = 0xff;
	const uint8_t stub[] = {0xb8, 0x5c, 0x10, 0, 0xe1};
	for (unsigned i = 0; i < sizeof stub; ++i) bus->ram[0xff00+i] = stub[i];
	bus->vgc = 2;
	bus->cpu.I = 0;
}

extern "C" int test_irq_count() { return bus->irq_count; }

extern "C" int run_frame() {
	bus->boundary = bus->cpu.clock_stopped = false;
	bus->dirty_cells = 0;
	const bool stress = bus->initialized && bus->vgc == 2;
	if (stress) {
		for (uint8_t line : {151, 160, 186}) {
			bus->jitter = bus->jitter * 1664525u + 1013904223u;
			bus->cpu.cpun->execute_batch(&bus->cpu, 16 + (bus->jitter >> 20));
			if (bus->cpu.clock_stopped) break;
			bus->scan_irq(line);
			if (bus->failed) return 0;
		}
	}
	if (!bus->cpu.clock_stopped) bus->cpu.cpun->execute_batch(&bus->cpu, 2000000);
	return !bus->failed && bus->boundary && bus->lang == 0xa8 &&
	       bus->vector[0] == 0x5c && bus->vector[3] == 2 &&
	       !bus->inten && !bus->adb && bus->vgc == (stress ? 2 : 0) &&
	       bus->speed == 0x84 && !bus->motor && bus->video == 0xc1 &&
	       !(bus->shadow & 8);
}
extern "C" uint64_t test_cycles() { return bus->clock.get_cycles(); }
extern "C" int test_dirty_cells() { return bus->dirty_cells; }
