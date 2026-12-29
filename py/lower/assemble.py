#!/usr/bin/env python3
"""Merlin writes listings next to the input. Keep those under build/."""
from pathlib import Path
import re
import shutil
import subprocess
import sys

root = Path("build/lower")
work = root / "asm"
work.mkdir(parents=True, exist_ok=True)
for path in list(Path("lower").glob("*.s")) + [root / "entries.s"]:
    shutil.copyfile(path, work / path.name)
fields = re.findall(r"X\((\w+),\s*0x([0-9A-Fa-f]+)\)", Path("idiom/ram.c").read_text())
(work / "fields.s").write_text("".join(f"{name}\tequ\t$" + addr + "\n" for name, addr in fields))
image = work / "lower.bin"
image.unlink(missing_ok=True)
cmd = [str(Path(arg).resolve()) for arg in sys.argv[1:]]
run = subprocess.run([cmd[0], "-V", cmd[1], "link.s"], cwd=work,
                     stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
(work / "merlin.log").write_bytes(run.stdout)
if run.returncode or b"[Error]" in run.stdout or not image.exists():
    sys.stderr.buffer.write(run.stdout[-2200:])
    raise SystemExit("Merlin failed, see build/lower/asm/merlin.log")
data = image.read_bytes()
n = (root / "entries.s").read_text().count("\trtl")
if len(data) > 65536 or any(data[i*4:i*4+4:3] != b"\x20\x6b" for i in range(n)):
    raise SystemExit("invalid entry table or code bank overflow")
shutil.copyfile(image, root / "lower.bin")
