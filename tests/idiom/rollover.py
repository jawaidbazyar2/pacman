"""Check board 256 and the wrap to board 1 without keeping the two traces."""
from pathlib import Path
import subprocess
import tempfile


def main():
    build = Path('build/idiom')
    with tempfile.TemporaryDirectory(dir=build) as scratch:
        arcade = Path(scratch) / 'arcade'
        native = Path(scratch) / 'native'
        subprocess.run([build / 'rollover', arcade], check=True)
        subprocess.run([build / 'frame-reference', arcade, native], check=True)
        subprocess.run([build / 'pacman-idiom', '--replay', native], check=True)
        result = subprocess.run([build / 'probe', arcade], check=True,
                                stdout=subprocess.PIPE, text=True)
        print(*result.stdout.splitlines()[-2:], sep='\n')


if __name__ == '__main__':
    main()
