"""Recreate missing Z80 recordings and verify the original input and frame hashes."""
import hashlib
from pathlib import Path
import subprocess
import tempfile


def verify(folder, expected):
    for name, digest in expected.items():
        path = folder / name
        with path.open('rb') as stream:
            if hashlib.file_digest(stream, 'sha256').hexdigest() != digest:
                raise SystemExit(f'{path} differs from the original recording')


def main():
    corpus = Path('corpus')
    corpus.mkdir(exist_ok=True)
    sessions = {}
    for row in Path('c/validation/stages.sha256').read_text().splitlines():
        digest, name = row.split()
        path = Path(name)
        if path.parent.parent == corpus:
            sessions.setdefault(path.parent, {})[path.name] = digest

    for target, expected in sessions.items():
        if target.exists():
            verify(target, expected)
        else:
            with tempfile.TemporaryDirectory(dir=corpus) as tmp:
                folder = Path(tmp) / target.name
                if target.name in ('attract', 'play1'):
                    cmd = ['build/lift/pacman-lift', '--record', folder, '--frames', '4800']
                    if target.name == 'play1':
                        cmd.append('--play1')
                    subprocess.run(cmd, check=True)
                else:
                    switches = Path(__file__).with_name(target.name + '.txt')
                    with switches.open() as stream:
                        subprocess.run(['build/c/record-inputs', folder], stdin=stream, check=True)
                verify(folder, expected)
                folder.rename(target)
        print(f'{target} verified')


if __name__ == '__main__':
    main()
