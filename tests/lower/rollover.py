#!/usr/bin/env python3
"""Run the native frame and arcade timing checks through board 256."""
from pathlib import Path
import subprocess
import tempfile


def main():
    base = Path("build/idiom")
    lower = Path("build/lower")
    with tempfile.TemporaryDirectory(dir=lower) as directory:
        original = Path(directory) / "arcade"
        session = Path(directory) / "reference"
        subprocess.run([base / "rollover", original], check=True)
        subprocess.run([base / "frame-reference", original, session], check=True)
        subprocess.run([lower / "pacman-lower", "--audit", "--batch", session], check=True)
        subprocess.run([lower / "pacman-lower-only", "--replay", session], check=True)
        with (lower / "rollover.log").open("w") as log:
            subprocess.run([lower / "probe", original], check=True, stdout=log)
        print(*((lower / "rollover.log").read_text().splitlines()[-2:]), sep="\n")


if __name__ == "__main__":
    main()
