"""Package a checked universal build and matching sources without game data."""
from pathlib import Path
import subprocess
import sys
from zipfile import ZipFile, ZIP_DEFLATED

root = Path(__file__).resolve().parent
output = root / "build"
version = "ccc_remastered-v1.5.1"
docs = ["README.md", "LICENSE", "Chili-PC-LICENSE.txt"]
sources = docs + [
    "docs/ChiliDualAnalog-Controls.md", "docs/ChiliDualAnalog-Controls.pdf",
    ".github/workflows/build.yml", ".gitignore", "build_modern.py", "config.c", "input.h", "modern.S",
    "modern.h", "modern_code.h", "sites.inc", "verify.py", "plugin.ini",
    "package.py", "src/Makefile", "src/check.py", "src/ccc_remastered.ini", "src/ccc_remastered_custom.ini",
    "src/disc.h", "src/exports.exp", "src/main.c", "src/mock.h",
    "src/ppsspp.h", "src/pressure.h", "src/test.c",
]

if __name__ == "__main__":
    subprocess.run([sys.executable, "src/check.py"], cwd=root, check=True)
    output.mkdir(exist_ok=True)
    for suffix in ("", "-source"):
        path = output / (version + suffix + ".zip")
        with ZipFile(path, "w", ZIP_DEFLATED) as archive:
            if not suffix:
                for name in docs + ["src/ccc_remastered.prx", "src/ccc_remastered.ini", "src/ccc_remastered_custom.ini", "plugin.ini"]:
                    archive.write(root / name, Path(name).name)
            for name in sources:
                archive.write(root / name, name if suffix else "source/" + name)
        with ZipFile(path) as archive:
            if archive.testzip() is not None:
                raise ValueError(f"Corrupt archive {path}")
        print(path.name)
