from pathlib import Path
import os
import sys

from platformio.__main__ import main


def find_project_dir():
    workspace_dir = os.environ.get("BUILD_WORKSPACE_DIRECTORY")
    if workspace_dir:
        candidate = Path(workspace_dir)
        if (candidate / "platformio.ini").is_file():
            return candidate

    cwd = Path.cwd()
    for candidate in (cwd, *cwd.parents):
        if (candidate / "platformio.ini").is_file():
            return candidate

    runfiles_dir = os.environ.get("RUNFILES_DIR")
    if runfiles_dir:
        candidates = [
            Path(runfiles_dir) / "_main",
            Path(runfiles_dir) / "smartcube",
        ]
        for candidate in candidates:
            if (candidate / "platformio.ini").is_file():
                return candidate

    raise SystemExit("Could not find the SmartCube platformio.ini")


project_dir = find_project_dir()
action = sys.argv[1] if len(sys.argv) > 1 else "build"

args = [
    "pio",
    "run",
    "--project-dir",
    str(project_dir),
    "--environment",
    "d1_mini_lite",
]

if action == "upload":
    args.extend(["--target", "upload"])
    if len(sys.argv) > 2:
        args.extend(["--upload-port", sys.argv[2]])
elif action != "build":
    raise SystemExit("Usage: pio.py build|upload [upload-port]")

raise SystemExit(main(args))
