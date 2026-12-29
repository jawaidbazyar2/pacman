#!/usr/bin/env python3
"""Run the fixed-address Pac-Man host on a full IIgs in GSSquared."""
from __future__ import annotations

import argparse
import os
import shutil
import struct
import subprocess
import tempfile
import time
from contextlib import contextmanager
from pathlib import Path

from gen_wave_data import (DOC_E1, DOC_OSCS, DOC_WAVE_ADDR, RESOLUTION, SR_INT,
                           TABLE_SIZE_CODE, doc_freq, doc_samples, doc_volume, wave_page)
from shr_dump_png import PALETTE_BYTES, PIXEL_BYTES, shr_to_png
try:
    from gs2debug import (BP_KIND_EXEC, DEVICE_ID_ENSONIQ, MEM_ENSONIQ, MEM_MAIN,
                          REG_E, REG_P, REG_PB, REG_PC, Client, ProtocolError)
except ImportError as exc:
    raise SystemExit("Set GS2_PY to gssquared/clients/python/src") from exc

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "build"
IIGS = Path(os.getenv('IIGS_BUILD', BUILD / 'iigs'))
HOST, GAME, STREAM = 0x020000, 0x060000, 0x070000
CHECK_MODE, FRAME_DONE = HOST + 3, HOST + 4
IO_PTR = 0x1e70
NTSC_TICKS = 262 * 912
IMAGES = [(HOST, IIGS / 'lower_host.bin'), (0x030000, BUILD / 'gfx/assets.bin'),
          (0x050000, IIGS / 'lower_game.bin'), (GAME, BUILD / 'pacman.bin')]
OFF_LATCH, OFF_VOICE, OFF_WORK = 42, 50, 2132
FRAME_BYTES = 3176
WAVE_PROM = ROOT / 'pacman/82s126.1m'
ENS_BLOB = 16 + 32 * 24
ENS_REGE1, ENS_RATE, ENS_OSC, ENS_OSC_SIZE = 9, 12, 16, 24


def ensoniq_state(client):
    """Read a version 1 DOC snapshot, including on builds with the stale ID 22."""
    device = getattr(client, '_pacman_doc_id', DEVICE_ID_ENSONIQ)
    try:
        blob = client.state_get(device)
    except ProtocolError as exc:
        # Some GSSquared clients still use 22 after Device_ID.hpp moved the DOC to 21.
        if device != 22 or exc.code != 6 or exc.message != 'unknown device':
            raise
        device = 21
        blob = client.state_get(device)
    if len(blob) != ENS_BLOB or struct.unpack_from('<I', blob)[0] != 1:
        raise ValueError(f'Unexpected Ensoniq snapshot for device {device}')
    client._pacman_doc_id = device
    return blob


@contextmanager
def emulator(gs2: Path, disk=None, settle=1.5, platform=5, *, offscreen=False):
    with tempfile.TemporaryDirectory(prefix='pac-gs2-', dir='/tmp') as work:
        socket = Path(work) / 'debug.sock'
        env = None
        if offscreen:
            home = Path(work).resolve()
            (home/'Documents').mkdir()
            env = dict(os.environ, HOME=str(home), CFFIXED_USER_HOME=str(home),
                       SDL_VIDEO_DRIVER='dummy', SDL_RENDER_DRIVER='software',
                       SDL_AUDIO_DRIVER='dummy')
            if disk:
                disk = shutil.copyfile(disk, home/disk.name)
        with (IIGS / 'emulator.log').open('wb') as log:
            cmd = [str(gs2.resolve()), '-p', str(platform), '--debug', str(socket), '--no-quit-confirm']
            if disk:
                cmd.append(f'-ds7d1={disk.resolve()}')
            proc = subprocess.Popen(cmd, stdout=log, stderr=log, env=env)
        deadline = time.monotonic() + 15
        while not socket.exists():
            if proc.poll() is not None or time.monotonic() > deadline:
                raise SystemExit('GSSquared did not open the socket. See build/iigs/emulator.log')
            time.sleep(0.05)
        with Client() as client:
            client.connect(str(socket))
            client.hello()
            try:
                # Let the firmware set the fast clock and the Sound GLU volume.
                time.sleep(settle)
                client.pause()
                client.wait_stopped(timeout=10)
                yield client
            finally:
                try:
                    client.quit()
                except (OSError, RuntimeError):
                    if proc.poll() is None:
                        raise
                proc.wait(timeout=10)


def load(client, address, data):
    for i in range(0, len(data), 16384):
        client.write_mem(MEM_MAIN, address + i, data[i:i+16384])


def inject(client, session=None):
    for addr, image in IMAGES:
        load(client, addr, image.read_bytes())
    if session is None:
        load(client, 0x042000, (BUILD / 'gfx/title.bin').read_bytes())
    else:
        load(client, CHECK_MODE, b'\1')
        load(client, GAME+0xf012, bytes((session.dsw1, 1)))
        load(client, IO_PTR, STREAM.to_bytes(3, "little"))
        load(client, STREAM, session.stream)
    client.set_regs(REG_PC | REG_PB | REG_P | REG_E, pc=0, pb=HOST >> 16, p=4, e=0)


class Session:
    """Start at reset. The only data sent to the game are the DIP and switch reads."""
    def __init__(self, path, limit):
        self.name = path.name
        self.frames = (path / 'frames').read_bytes()
        inputs = (path / 'inputs').read_bytes()
        if (self.frames[:12] != struct.pack('<4sII', b'MSPF', 3, FRAME_BYTES)
                or inputs[:8] != struct.pack('<4sI', b'INPT', 1)):
            raise ValueError(f'{path} needs a version 3 frame reference and version 1 inputs')
        self.dsw1 = self.frames[16]
        n, extra = divmod(len(self.frames) - 24, FRAME_BYTES)
        if extra or n < 1:
            raise ValueError(f'{path} incomplete frames')
        self.stream = bytearray()
        self.ends = []
        off = 8
        for _ in range(min(n, limit or n)):
            count, = struct.unpack_from('<H', inputs, off)
            off += 2
            self.stream.extend(inputs[off:off+count])
            off += count
            self.ends.append(STREAM + len(self.stream))
        if off > len(inputs) or (len(self.ends) == n and off != len(inputs)):
            raise ValueError(f'{path} inconsistent frames and inputs')

    def record(self, i):
        start = 24 + i*FRAME_BYTES
        return self.frames[start:start+FRAME_BYTES]

    def active(self, i):
        """Arcade game_mode and level_state both select normal play."""
        offset = 24 + i*FRAME_BYTES + OFF_WORK + 0x200
        return self.frames[offset] == self.frames[offset+4] == 3


def board_diff(rec, mem):
    # Same excluded return stack as idiom/corpus.c. WSG and latches
    # physically store four and one bits, respectively.
    for addr, want, got in (
        (0x4000, rec[84:2132], mem[:0x800]),
        (0x4c00, rec[2132:2901], mem[0xc00:0xf01]),
        (0x4fc0, rec[3092:3156], mem[0xfc0:0x1000]),
        (0x5000, rec[42:50], bytes(v & 1 for v in mem[0x1000:0x1008])),
        (0x5040, rec[50:82], bytes(v & 15 for v in mem[0x1040:0x1060])),
        (0x5060, rec[3156:3172], mem[0x1060:0x1070]),
        (0x50c0, rec[82:84], mem[0x10c0:0x10c2]),
    ):
        if want != got:
            j = next(j for j, v in enumerate(want) if got[j] != v)
            return f'board ${addr+j:04X} expected {want[j]:02X} got {got[j]:02X}'
    return ''


def doc_expected(rec: bytes) -> list[tuple[int, int, int]]:
    """(freq, vol, wavetable pointer) per oscillator 0-2, as lower_sound.s
    derives them from a frame record's voice registers and $5001."""
    voice = [b & 0x0F for b in rec[OFF_VOICE : OFF_VOICE + 32]]
    on = rec[OFF_LATCH + 1] & 1
    out = []
    for v in range(3):
        nib = [voice[0x10 + 5 * v + k] for k in range(5)]
        if v:
            nib[0] = 0
        # VolScale in wave_data.s: WSG n -> DOC n*4, 15 -> $3C.
        vol = doc_volume(voice[0x15 + 5 * v]) if on else 0
        out.append((doc_freq(nib), vol, wave_page(voice[5 + 5 * v]) << 8))
    return out


def doc_diff(rec: bytes, blob: bytes) -> str:
    """'' when the DOC's oscillators 0-2 match the record, else the first difference."""
    if len(blob) != ENS_BLOB:
        return f"Ensoniq state is {len(blob)} bytes, expected {ENS_BLOB}"
    if blob[ENS_REGE1] & 0x3e != DOC_E1 or blob[10] != DOC_OSCS:
        return f"DOC $E1 expected {DOC_E1:02X} got {blob[ENS_REGE1]:02X}"
    (rate,) = struct.unpack_from("<I", blob, ENS_RATE)
    if rate != SR_INT:
        return f"DOC output rate expected {SR_INT} got {rate}"
    for o, (freq, vol, ptr) in enumerate(doc_expected(rec)):
        base = ENS_OSC + o * ENS_OSC_SIZE
        (got_freq,) = struct.unpack_from("<H", blob, base)
        got_ctl, got_vol = blob[base + 4], blob[base + 5]
        (got_ptr,) = struct.unpack_from("<I", blob, base + 8)
        got_size, got_res = blob[base + 12], blob[base + 13]
        want = (freq, vol, ptr, 0, TABLE_SIZE_CODE, RESOLUTION)
        got = (got_freq, got_vol, got_ptr, got_ctl, got_size, got_res)
        if want != got:
            names = ("freq", "vol", "wave ptr", "control", "table size", "resolution")
            i = next(i for i in range(6) if want[i] != got[i])
            return f"DOC osc {o} {names[i]} expected {want[i]:X} got {got[i]:X}"
    return ""


def doc_ram_diff(client: Client) -> str:
    want = doc_samples(WAVE_PROM.read_bytes())
    got = client.read_mem(MEM_ENSONIQ, DOC_WAVE_ADDR, len(want))
    if got == want:
        return ""
    off = next(i for i in range(len(want)) if want[i] != got[i])
    return f"DOC RAM ${DOC_WAVE_ADDR + off:04X} expected {want[off]:02X} got {got[off]:02X}"


def snapshot(client, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(shr_to_png(client.read_mem(MEM_MAIN, 0x012000, PIXEL_BYTES),
                                client.read_mem(MEM_MAIN, 0x019e00, PALETTE_BYTES)))


def timing(ticks):
    if not ticks:
        return ''
    t = sorted(ticks)
    return (f'active frames {len(t)}   NTSC budget median {t[len(t)//2]/NTSC_TICKS:.1%} '
            f'p99 {t[99*len(t)//100]/NTSC_TICKS:.1%} '
            f'over {sum(n > NTSC_TICKS for n in t)}')


def check(client, s, snaps):
    inject(client, s)
    prev = None
    audible = 0
    active = []
    start = time.monotonic()
    print(f'{s.name}   {len(s.ends)} frames, {len(s.stream)} input bytes')
    for i, end in enumerate(s.ends):
        client.continue_()
        try:
            ev = client.wait_stopped(timeout=10)
        except TimeoutError:
            client.pause()
            ev = client.wait_stopped(timeout=5)
        if ev.pc != FRAME_DONE:
            raise SystemExit(f'{s.name} frame {i} stopped at ${ev.pc:06X} instead of FrameDone')
        rec = s.record(i)
        ptr = int.from_bytes(client.read_mem(MEM_MAIN, IO_PTR, 3), 'little')
        mem = client.read_mem(MEM_MAIN, GAME+0x4000, 0x10c2)
        blob = ensoniq_state(client)
        bad = ''
        if not i:
            if client.read_mem(MEM_MAIN, 0xe0c02b, 1)[0] & 16:
                raise SystemExit('LANGSEL still selects 50 Hz')
            bad = doc_ram_diff(client)
        if ptr != end:
            bad = f'input cursor expected {end:06X} got {ptr:06X}'
        bad = bad or board_diff(rec, mem) or doc_diff(rec, blob)
        if bad:
            snapshot(client, IIGS / f'{s.name}-{i}-error.png')
            raise SystemExit(f'{s.name} frame {i} {bad}')
        if i in snaps:
            snapshot(client, IIGS / f'{s.name}-{i}.png')
        audible += any(blob[ENS_OSC + k*ENS_OSC_SIZE + 5] for k in range(3))
        if prev is not None and s.active(i):
            active.append(ev.c14m - prev)
        prev = ev.c14m
        if (i+1) % 1000 == 0:
            print(f'  {i+1} in {time.monotonic()-start:.1f}s   {timing(active)}')
    print(f'{s.name} passed   {audible} audible frames   {time.monotonic()-start:.1f}s   {timing(active)}')
    return len(s.ends)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--gs2', type=Path, required=True)
    p.add_argument('--frames', type=int, default=600, help='frames per session, 0 for all')
    p.add_argument('--snap', type=int, action='append', default=[], help='save this frame as PNG')
    p.add_argument('--play', action='store_true', help='run the standalone host with live input')
    p.add_argument('sessions', type=Path, nargs='*')
    args = p.parse_args()
    if args.play == bool(args.sessions) or args.frames < 0:
        p.error('provide sessions or --play, with a nonnegative frame limit')
    with emulator(args.gs2) as client:
        if args.play:
            inject(client)
            client.continue_()
            input('Playing. Press Return in this terminal to quit GSSquared.')
        else:
            client.bp_set(kind=BP_KIND_EXEC, address=FRAME_DONE, domain=MEM_MAIN)
            total = sum(check(client, Session(d, args.frames), args.snap) for d in args.sessions)
            print(f'GSSquared passed {total} frames, {len(args.sessions)} sessions, zero mismatches')


if __name__ == '__main__':
    main()
