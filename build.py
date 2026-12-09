#!/usr/bin/env python3
"""Build and package the ASI without requiring a game installation."""
from pathlib import Path
import hashlib, json, shutil, subprocess, sys, zipfile
ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT / 'tools'))
from patches import header

VERSION = '1.0.2'
NAME = 'RE1HD.UISpeedTweaks'


def compile_asi(build: Path, asi: Path, *flags: str) -> None:
    subprocess.run(['i686-w64-mingw32-gcc', '-std=c11', '-O2', '-Wall', '-Wextra', '-Werror', '-shared', *flags,
                    '-static-libgcc', '-Wl,--no-insert-timestamp', '-Wl,--image-base,0x63bc0000',
                    '-I' + str(build), str(ROOT / 'src/ui_speed_tweaks.c'), '-o', str(asi)], check=True)


def main() -> None:
    build = ROOT / 'build'
    build.mkdir(exist_ok=True)
    (build / 'patches.h').write_text(header())
    if '--debug' in sys.argv[1:]:
        # Logs every screen fade to RE1HD.UISpeedTweaks.log; never packaged.
        asi = build / 'debug' / f'{NAME}.asi'
        asi.parent.mkdir(exist_ok=True)
        compile_asi(build, asi, '-DFADE_LOG')
        print(asi)
        return
    scripts = ROOT / 'dist/scripts'
    scripts.mkdir(parents=True, exist_ok=True)
    asi = scripts / f'{NAME}.asi'
    compile_asi(build, asi)
    ini = scripts / f'{NAME}.ini'
    shutil.copy2(ROOT / f'{NAME}.ini', ini)
    archive = ROOT / f'dist/RE1-HD-UI-Speed-Tweaks-{VERSION}.zip'
    with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED) as z:
        for path in [asi, ini]:
            z.write(path, 'scripts/' + path.name)
        for name in ['README.md', 'README.ko.md', 'LICENSE']:
            z.write(ROOT / name, name)
    report = {'asi_sha256': hashlib.sha256(asi.read_bytes()).hexdigest(),
              'package_sha256': hashlib.sha256(archive.read_bytes()).hexdigest()}
    (build / 'build-report.json').write_text(json.dumps(report, indent=2) + '\n')
    print(archive)


if __name__ == '__main__':
    main()
