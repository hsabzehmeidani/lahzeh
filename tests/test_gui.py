"""Run under Xvfb with xdotool. Verify navigation in the installed GTK app."""

import subprocess
import sys
import time


def xdo(*args):
    return subprocess.check_output(["xdotool", *args], text=True, timeout=10).strip()


def wait_for_title(window, matches):
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline:
        title = xdo("getwindowname", window)
        if matches(title):
            return title
        time.sleep(0.05)
    raise AssertionError(f"Unexpected calendar title: {title}")


with subprocess.Popen([sys.argv[1]]) as app:
    try:
        window = xdo("search", "--sync", "--onlyvisible", "--pid", str(app.pid)).splitlines()[0]
        xdo("windowfocus", "--sync", window)
        today = wait_for_title(window, lambda title: title.startswith("لحظه — "))
        for key in ("Page_Down", "Page_Up"):
            xdo("key", key)
            wait_for_title(window, lambda title: title != today)
            xdo("key", "Home")
            wait_for_title(window, lambda title: title == today)
    finally:
        if app.poll() is None:
            app.terminate()
        else:
            raise AssertionError(f"GTK app exited with status {app.returncode}")
