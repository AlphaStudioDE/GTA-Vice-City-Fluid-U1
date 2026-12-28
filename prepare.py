"""Prepare a private FluidU1 folder from a classic PC installation and a trusted ARM64 build."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil

HERE = Path(__file__).resolve().parent
manifest = json.loads((HERE / 'fluid-game.json').read_text())
sa = manifest['id'] == 'gtasa'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('installation', type=Path)
parser.add_argument('--runtime', type=Path, help='Trusted folder containing bin, engine and lib')
parser.add_argument('--overlay', type=Path, help='Matching upstream gamefiles directory for re3/reVC')
parser.add_argument('--output', type=Path, help='A new, empty destination folder')
args = parser.parse_args()
root = args.installation.resolve(strict=True)
dirs = {p.name.lower(): p for p in root.iterdir() if p.is_dir()}
needed = ['anim', 'audio', 'data', 'models', 'text']
missing = [s for s in needed if s not in dirs]
if missing:
    parser.error('Missing game directories: ' + ', '.join(missing))
for name in ['models/gta3.img', 'data/script/main.scm' if sa else 'models/gta3.dir'] + (['stream.ini'] if sa else []):
    if not (root / name).is_file() or not (root / name).stat().st_size:
        parser.error('Missing or empty file: ' + name)
if (root / 'models/gta3.img').stat().st_size < 100000000:
    parser.error('The model archive looks incomplete.')
print('Found classic PC data markers for', manifest['title'])
if not args.output:
    print('Data check only. No files copied. This does not verify every game asset.')
    raise SystemExit
if not args.runtime or (not sa and not args.overlay):
    parser.error('Provide --runtime and, for III or Vice City, --overlay.')
out = args.output.resolve()
if out.exists() or any(out.is_relative_to(x.resolve()) for x in (root, args.runtime, args.overlay) if x):
    parser.error('Choose a new folder outside all inputs.')
if not sa and not (args.overlay / 'gamecontrollerdb.txt').is_file():
    parser.error('Expected the matching gamefiles folder.')
members = [manifest['entry'], *manifest['runtime']]
expected = json.loads((HERE / 'runtime-sha256.json').read_bytes())
size = 0
for name in members:
    src = args.runtime / name
    if not src.resolve().is_relative_to(args.runtime.resolve()):
        parser.error('Invalid runtime path')
    with src.open('rb') as f:
        hdr = f.read(20)
    if hdr[:6] != b'\x7fELF\x02\x01' or hdr[18:] != b'\xb7\x00':
        parser.error('Expected Linux ARM64 ELF: ' + name)
    size += src.stat().st_size
    with src.open('rb') as binary:
        digest = hashlib.sha256()
        for block in iter(lambda: binary.read(1024 * 1024), b''):
            digest.update(block)
    if digest.hexdigest() != expected[name]:
        parser.error('Runtime does not match the reviewed R5 profile: ' + name)
if size > 128*1024**2:
    parser.error('Runtime exceeds the portable adapter limit.')
out.mkdir(parents=True)
for name in members:
    (out / name).parent.mkdir(exist_ok=True, parents=True)
    shutil.copyfile(args.runtime / name, out / name)
game = out / 'game'
def ignore(folder, names):
    return [n for n in names if (Path(folder)/n).is_symlink() or Path(n).suffix.lower() in {'.exe','.dll','.rgl'}]
for name in needed + ['movies','mp3','skins','txd']:
    if name in dirs:
        target = 'TEXT' if name == 'text' and not sa else name
        shutil.copytree(dirs[name], game / target, ignore=ignore)
if sa:
    shutil.copyfile(root/'stream.ini', game/'stream.ini')
else:
    shutil.copytree(args.overlay, game, dirs_exist_ok=True, ignore=ignore)
shutil.copyfile(HERE/'fluid-game.json', out/'fluid-game.json')
print('Prepared private package:', out)

