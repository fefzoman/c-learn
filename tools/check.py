"""Run the documented examples and check the project at its public boundaries."""
import pathlib
import subprocess
import sys

build = pathlib.Path(sys.argv[1]).resolve()
expected = {
    "01_intro": "step=2",
    "02_integers": "add overflow rejected=1",
    "03_expressions": "before=7, after=9, x=9",
    "04_addresses": "n=5",
    "05_pointers": "redirected=30",
    "06_arrays": "sum=60, distance=3",
    "07_lifetime": "ids=1,2",
    "08_allocation": "first=1, last=0, count=6",
    "09_strings": "UTF-8 bytes=12",
    "10_layout": "original=42, copy=99",
    "11_io": "lines=2, eof=1",
    "12_modules": "ids=1,2 calls=2",
    "13_abi": "original=1 returned=42",
    "14_representation": "round trip=1.25",
    "15_assertions": "max=-2 empty accepted=0",
    "17_callbacks": "-1 2 3",
    "test_project": "project checks passed",
}


def run(name, *args):
    return subprocess.run([str(build / name), *args], text=True, capture_output=True, timeout=15)


def require(condition, message):
    if not condition:
        raise SystemExit(message)


for name, fragment in expected.items():
    result = run(name)
    require(result.returncode == 0 and fragment in result.stdout and not result.stderr,
            f"{name}: code={result.returncode}\n{result.stdout}\n{result.stderr}")

for arguments in [[], ["12x"], [""], ["1", "2", "bad"], ["9" * 200]]:
    result = run("18_numbers", *arguments)
    require(result.returncode != 0 and ("usage:" in result.stderr or "invalid integer:" in result.stderr),
            f"Expected input rejection for {arguments}: {result}")
    require("Sanitizer" not in result.stderr and "runtime error:" not in result.stderr, result.stderr)

result = run("18_numbers", "3", "-2", "3", "10", "0")
require(result.returncode == 0 and not result.stderr and
        result.stdout == "count=5 min=-2 max=10\n-2 0 3 3 10\n", str(result))
result = run("18_numbers", "  +42  ")
require(result.returncode == 0 and result.stdout == "count=1 min=42 max=42\n42\n", str(result))
print(f"Passed: {len(expected)} programs, 7 CLI scenarios")
