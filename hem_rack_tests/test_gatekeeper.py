#!/usr/bin/env python3
# Minimal sanity-check harness for the gatekeeper. Run under pytest or plain python.
# Validates:
#   - the parser produces > 1000 params and > 100 meters when run against HEM-Elite-Rack
#   - no FAILs are introduced
#   - all defaults are within [min,max]

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / "tools"
DOCS = ROOT / "docs"


def test_gatekeeper_report_exists():
    report = DOCS / "hem_gatekeeper_report.json"
    assert report.exists(), "run tools/hem_gatekeeper.py first"
    data = json.loads(report.read_text())
    assert len(data["params"]) > 1000, "parser regressed - fewer than 1000 params"
    assert len(data["meters"]) > 100, "parser regressed - fewer than 100 meters"


def test_no_fails():
    report = DOCS / "hem_gatekeeper_report.json"
    data = json.loads(report.read_text())
    fails = [f for f in data["findings"] if f["level"] == "FAIL"]
    assert not fails, f"FAIL findings: {fails}"


def test_defaults_in_range():
    report = DOCS / "hem_gatekeeper_report.json"
    data = json.loads(report.read_text())
    bad = [p for p in data["params"] if not (p["vmin"] <= p["vdef"] <= p["vmax"])]
    assert not bad, f"defaults outside range: {bad[:5]}"


if __name__ == "__main__":
    test_gatekeeper_report_exists()
    test_no_fails()
    test_defaults_in_range()
    print("hem_rack_tests: ALL PASS")
