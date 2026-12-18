import argparse
import os
from pathlib import Path
import re


SETTING_FIELDS = {
    "display.refresh_hz": ("DisplayRefreshFrequencyHz", False),
    "display.contrast": ("OledContrast", False),
    "buttons.debounce_ms": ("ButtonDebounceMs", False),
    "buttons.long_click_ms": ("ButtonLongClickMs", False),
    "buzzer.frequency_hz": ("BeepFrequencyHz", False),
    "buzzer.duration_ms": ("BeepDurationMs", False),
    "battery.divider_top_ohms": ("BatteryDividerTopOhms", True),
    "battery.divider_bottom_ohms": ("BatteryDividerBottomOhms", True),
    "battery.voltage_maximum": ("BatteryVoltageMaximum", True),
    "battery.voltage_minimum": ("BatteryVoltageMinimum", True),
}


def workspace_path(path: str) -> Path:
    candidate = Path(path)
    if candidate.is_absolute():
        return candidate

    workspace = os.environ.get("BUILD_WORKSPACE_DIRECTORY")
    if workspace:
        return Path(workspace) / candidate
    return Path.cwd() / candidate


def read_config(path: Path) -> dict[str, str]:
    contents = path.read_text(encoding="utf-8")
    declarations = dict(
        re.findall(
            r"^\s*static\s+constexpr\s+.*\s+(\w+)\s*=\s*([^;]+);",
            contents,
            flags=re.MULTILINE,
        )
    )

    values = {}
    for ini_key, (config_key, is_float) in SETTING_FIELDS.items():
        raw_value = declarations.get(config_key)
        if raw_value is None:
            raise ValueError(f"{config_key} is missing from {path}")

        number = re.fullmatch(r"\s*(\d+(?:\.\d*)?|\.\d+)\s*[uUlLfF]*\s*", raw_value)
        if number is None:
            raise ValueError(f"{config_key} must be a numeric literal, got {raw_value!r}")

        numeric_value = float(number.group(1)) if is_float else int(number.group(1))
        values[ini_key] = f"{numeric_value:g}" if is_float else str(numeric_value)

    return values


def render_ini(values: dict[str, str]) -> str:
    sections = {
        "display": ("display.refresh_hz", "display.contrast"),
        "buttons": ("buttons.debounce_ms", "buttons.long_click_ms"),
        "buzzer": ("buzzer.frequency_hz", "buzzer.duration_ms"),
        "battery": (
            "battery.divider_top_ohms",
            "battery.divider_bottom_ohms",
            "battery.voltage_maximum",
            "battery.voltage_minimum",
        ),
    }

    return "\n\n".join(
        "[{}]\n{}".format(
            section,
            "\n".join(f"{key.rsplit('.', 1)[1]}={values[key]}" for key in keys),
        )
        for section, keys in sections.items()
    ) + "\n"


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate smartcube.ini runtime defaults from SmartCubeConfig.h."
    )
    parser.add_argument(
        "--config",
        default="project/library/SmartCube/src/SmartCubeConfig.h",
        help="SmartCubeConfig.h path (default: %(default)s)",
    )
    parser.add_argument(
        "--output",
        default="project/pio/data/smartcube.ini",
        help="output INI path (default: %(default)s)",
    )
    args = parser.parse_args()

    config_path = workspace_path(args.config)
    output_path = workspace_path(args.output)
    output_path.parent.mkdir(parents=True, exist_ok=True)
    output_path.write_text(render_ini(read_config(config_path)), encoding="utf-8")
    print(f"Wrote {output_path}")


if __name__ == "__main__":
    main()
