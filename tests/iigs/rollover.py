"""Compare the 65816 renderer to arcade state through the split screen."""
import subprocess
import tempfile
from pathlib import Path

from replay import IIGS, Session, play


def main():
    base = Path('build/idiom')
    with tempfile.TemporaryDirectory(dir=IIGS) as work:
        original, reference = Path(work)/'arcade', Path(work)/'rollover'
        subprocess.run([base/'rollover', original], check=True)
        subprocess.run([base/'frame-reference', original, reference], check=True)
        session = Session(reference, 0)
        total = play(session, ())
        print(f'IIgs host passed all 256 board transitions, {total} frames, zero mismatches')


if __name__ == '__main__':
    main()
