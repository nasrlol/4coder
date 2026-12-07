"""Test the built Linux layer with Xvfb and xdotool on PATH."""

from pathlib import Path
import os
import subprocess
import tempfile
import time


EDITOR = Path(__file__).resolve().parents[2] / "build" / "4ed"
CASES = [
    ("word-after", "alpha beta", "yiw0p", "aalphalpha beta"),
    ("word-before", "alpha beta", "yiw0P", "alphaalpha beta"),
    ("count", "ab", "vly03p", "aaaab"),
    ("count-undo", "ab", "vly03pu", "ab"),
    ("count-repeat", "ab", "vly03p.", "aaaaaaab"),
    ("line", "one\r\ntwo\r\n", "yy2p", "one\r\none\r\none\r\ntwo\r\n"),
    ("last-line", "one\ntwo", "jyyggp", "one\ntwo\ntwo"),
    ("visual-put", "abXYZ", "vlly0llvllpp", "ababXYZ"),
    ("visual-preserve", "abXYZ", "vlly0llvllPp", "abababZ"),
    ("visual-line", "one\ntwo\nzzz", "vlyjVp", "one\no\nzzz"),
    ("visual-block", "abc\ndef", "vly0l<C-v>jp", "aac\ndaf"),
    ("block-count", "12.\n34.\nabc\ndef", "<C-v>ljyggjj02p", "12.\n34.\n1212abc\n3434def"),
    ("small-delete", "abc", 'x"-p', "bac"),
    ("delete-put", "abc", "xp", "bac"),
    ("backspace-put", "abc", "lXp", "bac"),
    ("keep-last-yank", "abc", 'vly0lx"0p', "aca"),
    ("unicode-cursor", "éβ!", "vly0lpx", "éβ!"),
]


def key_names(sequence):
    keys = []
    while sequence:
        if sequence.startswith("<C-v>"):
            keys.append("ctrl+v")
            sequence = sequence[5:]
        else:
            c, sequence = sequence[0], sequence[1:]
            keys.append({"-": "minus", ".": "period", '"': "quotedbl"}.get(
                c, "shift+" + c.lower() if c.isupper() else c))
    return keys


def check(directory, name, initial, keys, expected):
    path = directory / (name + ".txt")
    path.write_bytes(initial.encode())
    with subprocess.Popen([EDITOR, path], cwd=directory) as editor:
        try:
            window = subprocess.check_output(
                ["xdotool", "search", "--sync", "--onlyvisible", "--class", "4coder"],
                timeout=10).splitlines()[0]
            subprocess.run(["xdotool", "windowfocus", "--sync", window], check=True, timeout=5)
            time.sleep(0.45)
            subprocess.run(["xdotool", "key", "--delay", "40", *key_names(keys)], check=True)
            if keys.endswith("u"):
                time.sleep(0.65)  # 4coder can finish undo after a fade.
            subprocess.run(["xdotool", "key", "ctrl+s"], check=True)
            time.sleep(0.25)
            actual = path.read_bytes()
            assert actual == expected.encode(), f"{name}: {actual!r}, expected {expected!r}"
        finally:
            editor.terminate()
            editor.wait(timeout=5)


if __name__ == "__main__":
    os.environ.setdefault("LIBGL_ALWAYS_SOFTWARE", "1")
    with tempfile.TemporaryDirectory() as work, subprocess.Popen(
        ["Xvfb", "-displayfd", "1", "-screen", "0", "1024x768x24", "-nolisten", "tcp"],
        stdout=subprocess.PIPE, text=True,
    ) as display:
        try:
            number = display.stdout.readline().strip()
            if not number.isdigit():
                raise RuntimeError("Xvfb did not provide a display number")
            os.environ["DISPLAY"] = ":" + number
            os.environ["XAUTHORITY"] = str(Path(work) / "Xauthority")
            for case in CASES:
                check(Path(work), *case)
        finally:
            display.terminate()
    print(f"{len(CASES)} Vim put checks passed")
