#!/usr/bin/env python3
"""List the course examples to be built, as JSON.

Usage:
  list_examples.py               all examples
  list_examples.py --base REF    only the examples changed since REF
  list_examples.py --filter I2C  only the paths starting with I2C
  list_examples.py --target X    build for chip X instead of the chip of each example
"""
import argparse
import json
import re
import subprocess
from pathlib import Path

DEFAULT_TARGET = "esp32s2"  # Franzininho WiFi LAB01

# Examples that do not run on the ESP32-S2 and have no tracked sdkconfig
TARGET_BY_PATH = {
    "Bluetooth/": "esp32",
    "ULP/ulp_fsm/ulp_adc": "esp32",
}


def git(*args):
    return subprocess.check_output(["git", *args], text=True).splitlines()


def get_target(folder, tracked):
    for name in ("sdkconfig", "sdkconfig.defaults"):
        file = f"{folder}/{name}"
        if file in tracked:
            match = re.search(r'^CONFIG_IDF_TARGET="(\w+)"', Path(file).read_text(errors="replace"), re.M)
            if match:
                return match.group(1)
    for prefix, target in TARGET_BY_PATH.items():
        if folder.startswith(prefix):
            return target
    return DEFAULT_TARGET


parser = argparse.ArgumentParser()
parser.add_argument("--base")
parser.add_argument("--filter", default="")
parser.add_argument("--target", default="", help="use this chip for all examples")
options = parser.parse_args()

tracked = set(git("-c", "core.quotePath=false", "ls-files"))
folders = sorted(
    str(Path(f).parent)
    for f in tracked
    if f.endswith("/CMakeLists.txt")
    and "managed_components/" not in f
    and re.search(r"^\s*project\s*\(", Path(f).read_text(errors="replace"), re.M)
)

if options.base:
    changed = git("-c", "core.quotePath=false", "diff", "--name-only", f"{options.base}...HEAD")
    # If the CI itself changed, build everything
    if not any(f.startswith(".github/") for f in changed):
        folders = [d for d in folders if any(f.startswith(d + "/") for f in changed)]

folders = [d for d in folders if d.startswith(options.filter)]
print(json.dumps([{"path": d, "target": options.target or get_target(d, tracked)} for d in folders]))
