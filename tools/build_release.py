"""Build a deterministic offline course archive."""

from __future__ import annotations

import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DIST = ROOT / "dist"
INCLUDED = (
    "exercises",
    "extras",
    "docs",
    "README.md",
    "CHANGELOG.md",
    "CITATION.cff",
    "CONTRIBUTING.md",
    "CODE_OF_CONDUCT.md",
    "SECURITY.md",
    "LICENSE",
    "VERSION",
)
FIXED_TIME = (2026, 1, 1, 0, 0, 0)


def main() -> None:
    version = (ROOT / "VERSION").read_text(encoding="utf-8").strip()
    output = DIST / f"Arduino-Programs-Guide-{version}.zip"
    DIST.mkdir(exist_ok=True)

    files: list[Path] = []
    for name in INCLUDED:
        path = ROOT / name
        files.extend(
            (candidate for candidate in path.rglob("*") if candidate.is_file())
            if path.is_dir()
            else (path,)
        )

    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED) as archive:
        for path in sorted(files, key=lambda item: item.as_posix()):
            relative = path.relative_to(ROOT).as_posix()
            info = zipfile.ZipInfo(f"Arduino-Programs-Guide/{relative}", FIXED_TIME)
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o100644 << 16
            archive.writestr(info, path.read_bytes())

    with zipfile.ZipFile(output) as archive:
        names = set(archive.namelist())
        sketches = [name for name in names if name.endswith(".ino")]
        if len(sketches) != 13:
            raise RuntimeError(f"expected 13 sketches, found {len(sketches)}")
        required = {
            "Arduino-Programs-Guide/CITATION.cff",
            "Arduino-Programs-Guide/docs/ASSESSMENT_RUBRIC.md",
            "Arduino-Programs-Guide/docs/INSTRUCTOR_CHECKLIST.md",
            "Arduino-Programs-Guide/docs/activities/README.md",
            "Arduino-Programs-Guide/docs/README.md",
            "Arduino-Programs-Guide/VERSION",
        }
        missing = required.difference(names)
        if missing:
            raise RuntimeError(f"release archive is missing: {sorted(missing)}")

    print(output)


if __name__ == "__main__":
    main()
