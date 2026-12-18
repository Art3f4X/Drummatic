# SPDX-License-Identifier: GPL-3.0-only
"""Drummatic: the double-click Windows installer. One window, one Install button.

PyInstaller bundles this, fm1_install.py and the package (drummatic.fwsc). Retries "FM-1 not found" 3 times.
"""
import io
import os
import re
import sys
import threading
import time
import tkinter as tk

import mido.backends.rtmidi  # noqa: F401  (PyInstaller: the backend mido loads by name)
import fm1_install

HERE = getattr(sys, "_MEIPASS", os.path.dirname(os.path.abspath(__file__)))
PKG = os.path.join(HERE, "drummatic.fwsc")
BLUE, INK, BG = "#E8332A", "#222222", "#FFEFC4"  # red accent on cream


class Out(io.TextIOBase):
    """fm1_install's progress lines -> the window's status line"""
    def __init__(self, say):
        self.say = say

    def write(self, s):
        for part in re.split(r"[\r\n]", s.replace("\033[K", "")):
            if part.strip():
                self.say(part.strip())
        return len(s)


def main():
    root = tk.Tk()
    root.title("Drummatic installer")
    root.configure(bg=BG)
    root.geometry("440x260")
    root.resizable(False, False)
    strip = tk.Frame(root, bg=BG)                      # the kits' colours: red, orange, yellow, white
    strip.pack(fill="x")
    for c in ("#2EB1E3", "#E8332A", "#F28C28", "#FFFFFF"):   # the kits: SDS, LATIN, DRUMS, FM
        tk.Frame(strip, bg=c, height=10).pack(side="left", fill="x", expand=True)
    tk.Label(root, text="DRUMMATIC", font=("Segoe UI", 20, "bold"), bg=BG, fg=INK).pack(pady=(14, 0))
    tk.Label(root, text="Plug the FM-1 into this computer (USB data cable),\nthen press Install.",
             font=("Segoe UI", 10), bg=BG, fg=INK).pack(pady=8)
    status = tk.StringVar(value="Ready.")
    btn = tk.Button(root, text="Install", font=("Segoe UI", 14, "bold"), bg=BLUE, fg="white", width=14,
                    relief="flat", activebackground=INK, activeforeground="white")
    btn.pack(pady=6)
    tk.Label(root, textvariable=status, font=("Segoe UI", 9), bg=BG, fg=INK, wraplength=410).pack(pady=8)

    def say(t):
        root.after(0, status.set, t)

    def work():
        out, rc = Out(say), 1
        for attempt in range(3):
            err = io.StringIO()
            old = sys.stderr
            sys.stderr = err
            try:
                rc = fm1_install.main([PKG, "--yes"], out=out)
            finally:
                sys.stderr = old
            if rc != fm1_install.EXIT["notfound"]:
                break
            say(f"FM-1 not found, trying again ({attempt + 2}/3)...")
            time.sleep(3)
        if rc == 0:
            say("Done! The FM-1 restarts with Drummatic. You can close this window.")
        else:
            msg = err.getvalue().strip().splitlines()
            say("Did not work: " + (msg[-1] if msg else f"code {rc}")
                + "\nReplug the USB cable, close other music apps, and press Install again.")
        root.after(0, lambda: btn.config(state="normal", text="Install" if rc else "Done"))

    def go():
        btn.config(state="disabled", text="Installing...")
        say("Starting. Keep the cable in until it says Done.")
        threading.Thread(target=work, daemon=True).start()

    btn.config(command=go)
    root.mainloop()


if __name__ == "__main__":
    main()
