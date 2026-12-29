"""Exercise the installed command-line interface using bundled resources."""

import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

executable = Path(sys.argv[1]).resolve()
resources = Path(__file__).resolve().parents[1]
ansi = re.compile(r"\x1b\[[0-9;]*m")


def run(*arguments):
    return subprocess.run(
        [executable, "--path", resources, *arguments],
        capture_output=True,
        text=True,
        encoding="utf-8",
    )


def output(*arguments):
    result = run(*arguments)
    assert result.returncode == 0, result.stderr
    return ansi.sub("", result.stdout)


assert "1404-12-29" in output("--language", "en", "--dformat", "YYYY-MM-DD",
                             "-gc", "2026", "03", "20")
assert "2024-12-31" in output("--dformat", "YYYY-MM-DD", "-gc", "2024", "12", "31")
assert "آغاز نوروز" in output("-e", "-sh", "1405", "01", "01")
assert "+0000" in output("--timezone", "Etc/UTC", "-t")
assert "+0330" in output("--timezone", "Asia/Tehran", "-t")
assert "Usage:" in output("--help")
assert output("-d").count("|") == 2

nowruz = json.loads(run("--json", "-e", "-sh", "۱۴۰۵", "٠١", "1").stdout)
assert nowruz["GC"] == {"year": 2026, "month": 3, "day": 21}
assert nowruz["LH"] == {"year": 1447, "month": 10, "day": 1}
assert nowruz["weekday"] == 6
assert any("عید سعید فطر" in event for event in nowruz["events"])
assert any("آغاز نوروز" in event for event in nowruz["events"])
assert "زرتشت" in output("-e", "-sh", "1405", "01", "06")
assert "GC" in json.loads(run("--json").stdout)
records = run("-d", "-t", "--timezone", "Etc/UTC", "--json").stdout.splitlines()
assert len(records) == 2 and "events" not in json.loads(records[0])
assert json.loads(records[1])["offset"] == "+0000"
date_args = ["--dformat", "YYYY-MM-DD", "-gc", "2026", "3", "21"]
assert "۲۰۲۶-۰۳-۲۱" in output("--digits", "fa", *date_args)
assert "1405-01-01" in output("--digits", "en", *date_args)

for arguments in [
    ("--digits", "invalid", "-d"),
    ("--json", "-sh", "۱۴۰۵", "۱۲", "۳۰"),
    ("-gc", "2025", "02", "29"),
    ("-gc", "2024"),
    ("-lh", "1443", "12", "30"),
    ("-lh", "1444", "13", "01"),
    ("-sh", "99999999999999999999", "01", "01"),
    ("-sh", "1405junk", "01", "01"),
    ("--path",),
    ("--language", "eng"),
    ("--timezone", "x" * 100),
    ("--unknown",),
]:
    result = run(*arguments)
    assert result.returncode != 0 and result.stderr, arguments
    assert not result.stdout, (arguments, result.stdout)

with tempfile.TemporaryDirectory(prefix="lahzeh testing ") as directory:
    config = Path(directory) / "settings.conf"
    config.write_text(
        f"# Check paths with spaces and a final line without a newline.\n"
        f"path = {resources}\nlanguage = en\ndformat = YYYY-MM-DD",
        encoding="utf-8",
    )
    assert "1403-12-30" in output("-c", config, "-gc", "2025", "03", "20")
    config.write_text("digits = fa\n", encoding="utf-8")
    assert "۲۰۲۶-۰۳-۲۱" in output("-c", config, *date_args)
    assert "2026-03-21" in output("-c", config, "--digits", "en", *date_args)
    events = Path(directory) / "res/events/IR"
    events.mkdir(parents=True)
    text = 'quoted "event"\\path\tend'
    (events / "SH.xml").write_text(f"<M1><D1>{text}</D1></M1>", encoding="utf-8")
    result = run("--path", directory, "--json", "-e", *date_args)
    assert json.loads(result.stdout)["events"] == [text]
    config.write_text("language = " + "x" * 10000, encoding="utf-8")
    assert run("-c", config, "-d").returncode != 0

print("Command-line, event, time zone, and configuration checks passed.")
