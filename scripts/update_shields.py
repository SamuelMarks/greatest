#!/usr/bin/env python3
"""Update documentation and test coverage badges in README.md."""

import os
import re
import shutil
import subprocess
import sys


def get_color(pct):
    """Map coverage percentage to a shields.io badge color."""
    if pct >= 90.0:
        return "brightgreen"
    if pct >= 80.0:
        return "green"
    if pct >= 70.0:
        return "yellowgreen"
    if pct >= 60.0:
        return "yellow"
    return "red"


def get_doc_coverage():
    """Calculate Doxygen documentation coverage for greatest.h."""
    hdr = "greatest.h"
    if not os.path.isfile(hdr):
        return 0.0
    with open(hdr, "r", encoding="utf-8") as fh:
        raw_lines = fh.readlines()
    total = 0
    documented = 0
    for idx, raw in enumerate(raw_lines):
        line = raw.strip()
        if line.startswith("#if defined(GREATEST_IMPLEMENTATION)"):
            break
        if not raw or raw[0].isspace() or line.startswith('extern "C"'):
            continue
        if (
            line.startswith("extern ")
            or line == "NO_DISCARD"
            or line.startswith("NO_DISCARD ")
            or line == "greatest_err_t"
            or line.startswith("greatest_err_t ")
            or line == "greatest_test_res"
            or line.startswith("greatest_test_res ")
            or line.startswith("void greatest_")
            or line.startswith("void GREATEST_")
            or line.startswith("typedef ")
            or line.startswith("GREATEST_GNUC_EXT typedef ")
            or line.startswith("struct greatest_")
            or line.startswith("#define GREATEST_")
        ):
            total += 1
            prev = idx - 1
            while prev >= 0 and raw_lines[prev].strip() == "":
                prev -= 1
            if prev >= 0 and raw_lines[prev].strip().endswith("*/"):
                documented += 1
    if total == 0:
        return 0.0
    return (documented / total) * 100.0


def _detect_gcov(build_dir):
    """Detect matching gcov binary for the C compiler recorded in CMakeCache.txt."""
    if os.environ.get("GCOV"):
        return os.environ["GCOV"]
    cache_path = os.path.join(build_dir, "CMakeCache.txt")
    if not os.path.isfile(cache_path):
        return None
    with open(cache_path, "r", encoding="utf-8", errors="ignore") as fh:
        text = fh.read()
    match = re.search(
        r"^CMAKE_C_COMPILER:(?:FILEPATH|STRING|UNINITIALIZED)=(.+)$",
        text,
        re.MULTILINE,
    )
    if not match:
        return None
    cc_path = match.group(1).strip()
    cc_dir = os.path.dirname(cc_path)
    cc_name = os.path.basename(cc_path)
    ver_m = re.match(r"^(?:.*-)?gcc-(\d+(?:\.\d+)*)$", cc_name)
    if ver_m:
        cand = os.path.join(cc_dir, f"gcov-{ver_m.group(1)}")
        if os.path.isfile(cand):
            return cand
    return None


def get_test_coverage():
    """Calculate minimum of line and branch coverage via gcovr."""
    if os.name == "nt" or shutil.which("gcovr") is None:
        return None
    build_dir = next(
        (
            d
            for d in ("build_gcc", "build_cov_check")
            if os.path.isdir(d) and os.path.isfile(os.path.join(d, "CMakeCache.txt"))
        ),
        None,
    )
    if not build_dir:
        return None
    cmd = [
        "gcovr",
        "-r",
        ".",
        build_dir,
        "--config",
        "gcovr.cfg",
        "--gcov-ignore-parse-errors=all",
        "--print-summary",
    ]
    gcov_bin = _detect_gcov(build_dir)
    if gcov_bin:
        cmd.extend(["--gcov-executable", gcov_bin])
    res = subprocess.run(cmd, capture_output=True, text=True)
    if res.returncode != 0:
        return None
    line_m = re.search(r"lines:\s+([0-9.]+)%", res.stdout)
    branch_m = re.search(r"branches:\s+([0-9.]+)%", res.stdout)
    if line_m and branch_m:
        return min(float(line_m.group(1)), float(branch_m.group(1)))
    if line_m:
        return float(line_m.group(1))
    return None


def main():
    """Compute coverage metrics and refresh README.md shields."""
    doc_cov = get_doc_coverage()
    test_cov = get_test_coverage()

    print(f"Doc Coverage: {doc_cov:.1f}%")
    if test_cov is not None:
        print(f"Test Coverage: {test_cov:.1f}%")

    if not os.path.isfile("README.md"):
        return 0
    with open("README.md", "r", encoding="utf-8") as fh:
        readme = fh.read()

    readme = re.sub(r"\[!\[Doc Coverage\]\(.*?\)\]\(.*?\)\n?", "", readme)
    readme = re.sub(r"\[!\[Test Coverage\]\(.*?\)\]\(.*?\)\n?", "", readme)

    doc_shield = (
        f"[![Doc Coverage](https://img.shields.io/badge/docs-"
        f"{doc_cov:.0f}%25-{get_color(doc_cov)}.svg)](#)"
    )
    shields_block = doc_shield + "\n"
    if test_cov is not None:
        test_shield = (
            f"[![Test Coverage](https://img.shields.io/badge/coverage-"
            f"{test_cov:.0f}%25-{get_color(test_cov)}.svg)](#)"
        )
        shields_block += test_shield + "\n"

    ci_regex = r"(\[!\[CI\]\(.*?\)\]\(.*?\)\n)"
    if re.search(ci_regex, readme):
        readme = re.sub(ci_regex, r"\1" + shields_block, readme, count=1)

    with open("README.md", "w", encoding="utf-8") as fh:
        fh.write(readme)
    return 0


if __name__ == "__main__":
    sys.exit(main())
