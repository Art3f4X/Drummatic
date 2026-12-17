#!/usr/bin/env python3
"""The TR-727 mode's 64 factory patterns -> firmware/src/tr727_patterns.h

One bar of 16ths each. 'x' = hit, '.' = rest. Instruments by the 727 key codes:
HBG LBG MHC OHC LCG HTB LTB HAG LAG CAB MRC SWH LWH QUI STC ACC (ACC = accent track).
Bank A: Afro-Cuban / Caribbean, B: Brazil / Latin America, C: dance (disco, house, electro, 80s),
D: variations, breaks and fills.
"""
import sys
from pathlib import Path

CODES = ["HBG", "LBG", "MHC", "OHC", "LCG", "HTB", "LTB", "HAG", "LAG", "CAB", "MRC", "SWH", "LWH", "QUI", "STC", "ACC"]
GROUP = [0, 0, 1, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, None]

B = "x...x...x...x..."   # beats
E = "x.x.x.x.x.x.x.x."   # 8ths
S = "xxxxxxxxxxxxxxxx"   # 16ths
OFF = "..x...x...x...x."  # off-beat 8ths

P = [
    # ---------------------------------------------------------------- A: Afro-Cuban / Caribbean
    ("SON 3-2", dict(HAG="x..x..x...x.x...", MHC="....x.......x...", OHC="..............x.",
                     LCG="...............x", CAB=E, HBG="x.x.x.x.x.x.....", LBG="............x.x.", ACC=B)),
    ("SON 2-3", dict(HAG="..x.x...x..x..x.", MHC="....x.......x...", OHC="..............x.",
                     LCG="...............x", CAB=E, HBG="x.x.x.x.x.x.....", LBG="............x.x.", ACC=B)),
    ("RUMBA 3-2", dict(HAG="x..x...x..x.x...", MHC="..x...x.....x...", OHC="......x.x.....x.",
                       LCG="...x.......x....", MRC=S, ACC="x...x...x...x...")),
    ("MAMBO", dict(HAG="x.x.x.x.x.x.x.x.", LAG="x.......x.......", MHC="....x.......x...",
                   OHC="..............xx", HTB="x..x..x...x.x...", LTB="........x.......", MRC=E, ACC=B)),
    ("CHA CHA", dict(HAG="x...x...x...x...", MHC="....x.......x...", OHC="............x.x.",
                     LCG="..............x.", HTB="x...x...x...xx..", CAB=E, MRC="..x...x...x...x.", ACC=B)),
    ("GUAGUANCO", dict(HAG="x..x...x..x.x...", MHC="x...x...x...x...", OHC="..x.....x.x.....",
                       LCG="......x.......x.", MRC=E, QUI="................", ACC="x.....x...x.....")),
    ("SONGO", dict(HAG="x..x..x...x.x...", MHC="..x...x...x...x.", OHC="x.......x.......",
                   LCG=".......x.......x", HTB="....x.......x...", LTB="......x.......x.", CAB=S, ACC="x...x...x...x...")),
    ("BEMBE 4/4", dict(HAG="x.x.xx.x.x.x....", LAG="........x.......", MHC="x...x...x...x...",
                       OHC="..x...x...x...x.", LCG="...............x", MRC=E, ACC=B)),
    ("MERENGUE", dict(HBG="x.x.x.x.x.x.x.x.", LBG=".x.x.x.x.x.x.x.x", MHC="....x.......x...",
                      OHC="..........xx..xx", CAB=S, HAG="x...x...x...x...", ACC=B)),
    ("BACHATA", dict(HBG="x.x.x...x.x.x...", LBG="......x.......x.", HAG="..x...x...x...x.",
                     MRC=S, LCG="x.......x.......", ACC=B)),
    ("CUMBIA", dict(MRC=S, HAG="..x...x...x...x.", MHC="x.......x.......", OHC="..x...x...x...x.",
                    LCG="....x.......x...", HBG="", ACC=OFF)),
    ("CALYPSO", dict(HAG="x..x..x.x..x..x.", LCG="x.......x.......", OHC="...x..x....x..x.",
                     CAB=E, STC="x...............", ACC=B)),
    ("SOCA", dict(LCG="x...x...x...x...", OHC="...x..x....x..x.", HAG="..x...x...x...x.",
                  CAB=S, SWH="....x.......x...", ACC=B)),
    ("REGGAE", dict(LCG="........x.......", MHC="....x.......x...", OHC="..x...x...x...x.",
                    CAB=E, HTB="..x...x...x...x.", ACC="....x.......x...")),
    ("DEMBOW", dict(LCG="x...x...x...x...", HTB="...x..x....x..x.", OHC="...x..x....x..x.",
                    MRC=E, HAG="x...x...x...x...", ACC="...x..x....x..x.")),
    ("DANZON", dict(HAG="x..x..x...x.x...", HTB="x...x.x.x.x.x...", LTB="........x.......",
                    MHC="....x.......x...", OHC="..............x.", MRC=E, ACC=B)),
    # ---------------------------------------------------------------- B: Brazil / Latin America
    ("SAMBA", dict(LCG="...x...x...x...x", MHC="x...x...x...x...", OHC="..x.....x.x.....",
                   HAG="x.x..x.x.x.x..x.", LAG="..........x.....", CAB=S, SWH="x...........x...", ACC="...x...x...x...x")),
    ("SAMBA 2", dict(LCG="...x...x...x...x", HBG="x.xx.x.xx.xx.x.x", LBG=".x....x...x...x.",
                     HAG="x.x..x.x.x.x..x.", MRC=S, LWH="x...............", ACC="x..x..x...x..x..")),
    ("BOSSA NOVA", dict(HAG="x..x..x...x..x..", LCG="x......xx......x", CAB=E, MHC="....x.......x...", ACC=B)),
    ("BOSSA 2", dict(HAG="x..x..x..x..x...", LCG="x..x....x..x....", MRC=E, HTB="..x.......x.....", ACC=B)),
    ("BAIAO", dict(LCG="x..x....x..x....", OHC="......x.......x.", HAG="x.x.x.x.x.x.x.x.",
                   LAG="..x.......x.....", CAB=S, ACC="x..x....x..x....")),
    ("PARTIDO ALTO", dict(HAG=".x..x.x..x..x.x.", HBG="x.x.x.x.x.x.x.x.", LBG="...x.......x....",
                          LCG="...x...x...x...x", MRC=S, ACC=".x..x.x..x..x.x.")),
    ("MARACATU", dict(LCG="x..x..x.x..x..x.", HTB="x.xxx.xxx.xxx.xx", LTB="....x.......x...",
                      HAG="x...x.x.x...x.x.", LAG="..x.......x.....", MRC=E, ACC="x..x..x.........")),
    ("AFOXE", dict(HAG="x.xx.x.x.x.xx.x.", LAG="..x.......x.....", MHC="x...x...x...x...",
                   OHC="......x.......x.", CAB=S, ACC=B)),
    ("FREVO", dict(HTB="x.xxx.xxx.xxx.xx", LTB="...x...x...x...x", LCG="x.......x.......",
                   HAG="x...x...x...x...", MRC=S, ACC="x...x...x...x...")),
    ("CANDOMBE", dict(HTB="x..x..x.x.x...x.", LCG="x...x..x....x...", OHC="..x....x..x...x.",
                      MHC="....x.......x...", MRC=E, ACC="x.....x.....x...")),
    ("TANGO", dict(LCG="x..x....x..x....", HTB="x..x..x...x.....", HAG="x...x...x...x...",
                   CAB=E, ACC="x..x..x...x.....")),
    ("MILONGA", dict(LCG="x..x..x.x..x..x.", MHC="....x.......x...", HAG="x..x..x.x..x..x.",
                     MRC=E, ACC="x..x..x.x..x..x.")),
    ("JOROPO", dict(MRC=S, HBG="x.xx.xx.xx.xx.x.", LBG="........x.......", LCG="x.....x.....x...",
                    ACC="x.....x.....x...")),
    ("PLENA", dict(HBG="x.xx.xx.x.xx.xx.", LBG="x.......x.......", LCG="...x...x...x...x",
                   CAB=E, HAG="x...x...x...x...", ACC=B)),
    ("BOMBA", dict(LCG="x..x..x.x..x..x.", MHC="..x...x...x...x.", OHC="x.......x.......",
                   MRC=S, HAG="x...x...x...x...", ACC="x..x..x.x..x..x.")),
    ("LANDO", dict(HAG="x..x..x...x.x...", LCG="x.....x.x.....x.", OHC="...x.......x....",
                   CAB=E, QUI="....x...........", ACC="x.....x.x.....x.")),
    # ---------------------------------------------------------------- C: dance / 80s
    ("DISCO PERC", dict(LCG="x...x...x...x...", OHC="..x...x...x...x.", MRC=S, HAG="..x...x...x...x.",
                        HTB="....x.......x...", ACC=OFF)),
    ("HOUSE PERC", dict(LCG="x...x...x...x...", MHC="...x.......x....", OHC="......x.......x.",
                        CAB=OFF, MRC="xxxxxxxxxxxxxxxx", HBG="..x.....x.x.....", ACC=OFF)),
    ("DEEP HOUSE", dict(LCG="x...x...x...x...", HBG="..x..x....x..x..", LBG="......x.......x.",
                        CAB=OFF, HAG="........x.......", ACC=B)),
    ("LATIN HOUSE", dict(LCG="x...x...x...x...", HAG="x..x..x...x.x...", MHC="..x...x...x...x.",
                         OHC="......x.......x.", MRC=S, HTB="............x.x.", ACC=B)),
    ("TRIBAL", dict(LCG="x...x...x...x...", LTB="..x.....x.x.....", HTB="......x.......x.",
                    HBG="x.xx.xx.x.xx.xx.", LBG="...x......x.....", CAB=OFF, ACC=B)),
    ("ELECTRO", dict(LCG="x......x..x.....", HTB="....x.......x...", CAB=E, HAG="x.....x...x.....",
                     QUI="............x...", ACC="....x.......x...")),
    ("ELECTRO 2", dict(LCG="x.....x...x.x...", LTB="....x.......x...", MRC=S, HAG="..x...x.....x...",
                       SWH="........x.......", ACC="....x.......x...")),
    ("FREESTYLE", dict(LCG="x..x..x...x.....", HTB="....x.......x...", LTB="...........x.x..",
                       CAB=S, HAG="x..x..x...x.x...", ACC="x...x...x...x...")),
    ("MIAMI BASS", dict(LCG="x......x..x...x.", HTB="....x.......x...", MRC=E, HAG="..x.....x.x.....",
                        ACC="....x.......x...")),
    ("NEW JACK", dict(LCG="x..x...x..x.....", HTB="....x.......x...", LTB=".........x......",
                      CAB="x.xxx.xxx.xxx.xx", ACC="....x.......x...")),
    ("SYNTH POP", dict(LCG="x.......x.......", HTB="....x.......x...", HAG="x.x.x.x.x.x.x.x.",
                       MRC=S, STC="x...............", ACC=B)),
    ("ITALO", dict(LCG="x...x...x...x...", OHC="..x...x...x...x.", HAG="..x...x...x...x.",
                   CAB=S, MHC="....x.......x...", ACC=OFF)),
    ("HI-NRG", dict(LCG="x...x...x...x...", HTB="....x.......x...", OHC="..x...x...x...x.",
                    MRC=S, HAG="x.x.x.x.x.x.x.x.", ACC="x...x...x...x...")),
    ("BALEARIC", dict(LCG="x.......x.......", HBG="..x..x....x..x..", LBG="x.......x.......",
                      CAB=E, STC="x...............", HAG="......x.......x.", ACC=B)),
    ("DOWNTEMPO", dict(LCG="x.....x...x.....", HTB="....x.......x...", CAB=E, HBG="......x......x..",
                       QUI="................", ACC="....x.......x...")),
    ("BREAKBEAT", dict(LCG="x.x.......x.....", LTB="....x.......x...", CAB=S, HAG="..x.....x...x...",
                       ACC="....x.......x...")),
    # ---------------------------------------------------------------- D: variations, breaks, fills
    ("CONGA SOLO", dict(MHC="x.x.x...x.x.x...", OHC="...x...x...x..x.", LCG=".x...x.x.x...x.x",
                        ACC="x...x...x...x...")),
    ("BONGO SOLO", dict(HBG="x.xx.xx.xxx.x.xx", LBG=".x..x..x...x.x..", ACC="x..x..x...x.x...")),
    ("TIMBALE FILL", dict(HTB="x.x.x.x.xxxxxxxx", LTB=".x.x.x.x........", STC="x...............",
                          ACC="x...x...x...xxxx")),
    ("AGOGO TALK", dict(HAG="x.x..x.x.x..x.x.", LAG=".x.xx.x.x.xx.x.x", MRC=E, ACC=B)),
    ("SHAKER GROOVE", dict(CAB="x.x.x.x.x.x.x.x.", MRC=".x.x.x.x.x.x.x.x", LCG="x.......x.......",
                           ACC="..x...x...x...x.")),
    ("WHISTLE BLOW", dict(SWH="x.x.x.x.........", LWH="........x.......", LCG="x...x...x...x...",
                          OHC="..x...x...x...x.", MRC=S, ACC=B)),
    ("CARNIVAL", dict(LCG="...x...x...x...x", HTB="x.xxx.xxx.xxx.xx", SWH="x.x.x.x.x.x.x.x.",
                      HAG="x.x..x.x.x.x..x.", MRC=S, ACC="x...x...x...x...")),
    ("QUIJADA HITS", dict(QUI="x.......x.......", LCG="x...x...x...x...", HBG="..x...x...x...x.",
                          CAB=E, ACC=B)),
    ("STAR CHIMES", dict(STC="x.......x.......", HAG="x..x..x...x.x...", LCG="x.......x.......",
                         MRC=E, ACC=B)),
    ("SLOW SON", dict(HAG="x..x..x...x.x...", LCG="x.......x.......", OHC="......x.......x.",
                      MRC=E, ACC=B)),
    ("FAST SAMBA", dict(LCG="...x...x...x...x", HBG="xxxxxxxxxxxxxxxx", LBG="x...x...x...x...",
                        HAG="x.x..x.x.x.x..x.", CAB=S, ACC="...x...x...x...x")),
    ("6/8 FEEL", dict(HAG="x.x.xx.x.x.x....", LCG="x.....x.....x...", OHC="...x.....x......",
                      MRC="x..x..x..x..x..x", ACC="x.....x.....x...")),
    ("BREAK 1", dict(LCG="x...............", HTB="....x.x.x.x.x.x.", LTB=".....x.x.x.x.x.x",
                     ACC="x...........xxxx")),
    ("BREAK 2", dict(MHC="x.x.x.x.........", OHC="........x.x.x.x.", LCG=".x.x.x.x.x.x.x.x",
                     STC="x...............", ACC="x.......x.......")),
    ("ROLL FILL", dict(HBG="x.x.x.x.x.x.x.x.", LBG=".x.x.x.x.x.x.x.x", HTB="............xxxx",
                       ACC="x...x...x...xxxx")),
    ("ALL IN", dict(LCG="x...x...x...x...", OHC="..x...x...x...x.", HAG="x..x..x...x.x...",
                    HTB="....x.......x...", CAB=S, SWH="x...............", STC="........x.......",
                    QUI="............x...", ACC=B)),
]


def main(out):
    assert len(P) == 64, len(P)
    rows, names, errs, resolved = [], [], [], []
    for name, lines in P:
        assert len(name) <= 13, name
        steps = [0] * 16
        for code, pat in lines.items():
            if not pat:
                continue
            assert len(pat) == 16 and set(pat) <= set("x."), (name, code, pat)
            steps[CODES.index(code)] = sum(1 << i for i, c in enumerate(pat) if c == "x")
        for s in range(16):              # the 727's pairs share a voice: one hit per group per step, as on the
            for i in range(15):          # 727 (the sparser line keeps the step, the busier one gives it up)
                for j in range(i + 1, 15):
                    if GROUP[i] == GROUP[j] and steps[i] >> s & 1 and steps[j] >> s & 1:
                        lose = i if bin(steps[i]).count("1") > bin(steps[j]).count("1") else j
                        steps[lose] &= ~(1 << s)
                        resolved.append(f"{name} {s + 1}: {CODES[lose]}")
        rows.append(steps)
        names.append(name)
    if errs:
        sys.exit("\n".join(errs))
    L = ["/* generated by tools/gen_727_patterns.py - the TR-727 mode's 64 factory patterns */", "#pragma once",
         f"static const uint16_t T7_FACTORY[64][16] = {{"]
    for n, r in zip(names, rows):
        L.append("    {" + ", ".join(f"0x{v:04X}" for v in r) + f"}},   /* {n} */")
    L.append("};")
    L.append("static const char *const T7_PAT_NAME[64] = {")
    for i in range(0, 64, 4):
        L.append("    " + " ".join(f'"{n}",' for n in names[i:i + 4]))
    L.append("};")
    Path(out).write_text("\n".join(L) + "\n")
    print(f"{out}: 64 patterns ({len(resolved)} shared-voice hits given up)")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else
         str(Path(__file__).resolve().parents[1] / "firmware" / "src" / "tr727_patterns.h"))
