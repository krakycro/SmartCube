import argparse
import os
from pathlib import Path
import re
import sys
import time

import serial


STATUS_TIMEOUT_SECONDS = 30


def workspace_path(path: str) -> Path:
    candidate = Path(path)
    if candidate.is_absolute():
        return candidate

    workspace = os.environ.get("BUILD_WORKSPACE_DIRECTORY")
    if workspace:
        return Path(workspace) / candidate
    return Path.cwd() / candidate


def config_integer(name: str) -> int:
    config_path = workspace_path("project/library/SmartCube/src/SmartCubeConfig.h")
    contents = config_path.read_text(encoding="utf-8")
    match = re.search(
        rf"^\s*static\s+constexpr\s+.*\s+{re.escape(name)}\s*=\s*(\d+)\s*[uUlL]*\s*;",
        contents,
        flags=re.MULTILINE,
    )
    if match is None:
        raise ValueError(f"{name} is missing or not an integer literal in {config_path}")
    return int(match.group(1))


def wait_for_status(connection: serial.Serial, expected: str) -> None:
    deadline = time.monotonic() + STATUS_TIMEOUT_SECONDS
    while time.monotonic() < deadline:
        response = connection.readline().decode("utf-8", errors="replace").strip()
        if response == expected:
            return
        if response.startswith("SCFG ERROR"):
            raise RuntimeError(f"Device rejected settings upload: {response}")
    raise TimeoutError(f"Timed out waiting for device status {expected!r}")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Send only smartcube.ini to a running SmartCube over USB serial."
    )
    parser.add_argument("port", help="serial port, for example /dev/ttyUSB0 or COM3")
    parser.add_argument(
        "--ini",
        default="project/pio/data/smartcube.ini",
        help="INI file to send (default: %(default)s)",
    )
    args = parser.parse_args()

    ini_path = workspace_path(args.ini)
    payload = ini_path.read_bytes()
    max_bytes = config_integer("SerialSettingsUploadMaxBytes")
    if not payload or len(payload) > max_bytes:
        raise SystemExit(f"INI must be between 1 and {max_bytes} bytes")

    baud_rate = config_integer("SerialSettingsUploadBaudRate")
    connection = serial.Serial(port=None, baudrate=baud_rate, timeout=0.25, write_timeout=5)
    connection.port = args.port
    #connection.dtr = False
    #connection.rts = False

    try:
        connection.open()
        time.sleep(1)
        connection.write(f"SCFG/1 {len(payload)}\n".encode("ascii"))
        connection.flush()
        wait_for_status(connection, "SCFG READY")

        if connection.write(payload) != len(payload):
            raise RuntimeError("Serial write did not send the complete INI")
        connection.flush()
        wait_for_status(connection, "SCFG OK")
        print(f"Uploaded {ini_path} ({len(payload)} bytes); device is restarting.")
    finally:
        connection.close()


if __name__ == "__main__":
    try:
        main()
    except (OSError, RuntimeError, TimeoutError, serial.SerialException) as error:
        print(f"SmartCube settings upload failed: {error}", file=sys.stderr)
        raise SystemExit(1) from error
