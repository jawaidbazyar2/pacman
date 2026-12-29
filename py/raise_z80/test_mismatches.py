"""Challenge the comparator on a disposable recording. Never touch corpus/."""
from pathlib import Path
import subprocess
import tempfile


def main():
    with tempfile.TemporaryDirectory(dir='build/c') as td:
        d = Path(td)
        exe = 'build/c/pacman-c'
        subprocess.run([exe, '--record', td, '--frames', '800', '--play1'], check=True)
        good = (d/'frames').read_bytes()
        data = (d/'inputs').read_bytes()
        assert len(good) == 24 + 3176 * 800

        def reject(msg):
            p = subprocess.run([exe, '--replay', td], capture_output=True, text=True)
            assert p.returncode == 1 and msg in p.stderr, (p.returncode, p.stderr, msg)
            print(p.stderr.strip())

        fields = [
            (8, 'PC'), (35, 'R'), (42, 'latch'), (50, 'voice'),
            (82, 'watchdog'), (84, 'tile'), (1108, 'color'),
            (2132 + 0x200, 'work+$4E00'), (2132 + 0x3be, 'work+$4FBE'),
            (3140, 'sprite'), (3156, 'sprpos'),
        ]
        for addr, label in fields:
            test = bytearray(good)
            test[24 + 3176 * 700 + addr] ^= 1
            (d/'frames').write_bytes(test)
            reject('frame 700 ' + label)
        (d/'frames').write_bytes(good[:-1])
        reject('whole number of records')
        (d/'frames').write_bytes(good)
        (d/'inputs').write_bytes(data + b'\0\0')
        reject('trailing input records')
        (d/'inputs').write_bytes(data[:-1])
        reject('frame 799')
        (d/'inputs').write_bytes(data)
        subprocess.run([exe, '--replay', td], check=True)


if __name__ == "__main__":
    main()
