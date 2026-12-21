#!/usr/bin/env python3
"""The Drummatic's 64 factory patterns -> firmware/src/drummatic_patterns.h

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


# ------------------------------------------------------------------------------------------------ banks B..D
# one bank of 64 per synth kit: 16 grooves x 4 (1 = main, 2 = variation, FILL = a fill in the last beat,
# BRK = a break). Written with roles, each kit maps a role to one of its keys (the 16 keys' codes by kit).
KIT_CODES = {
    "DRUMS": ["BD1", "BD2", "SD1", "SD2", "LT", "MT", "HT", "RIM", "COW", "HCP", "TAM", "CH", "OH", "CRS", "RID"],
    "ANALOG": ["BD1", "BD2", "SD1", "SD2", "SD3", "T1", "T2", "T3", "T4", "T5", "BOM", "HH", "OH", "CLK", "RIM"],
    "FM": ["BD1", "BD2", "SD1", "SD2", "LT", "MT", "HT", "WOOD", "BELL", "CLAP", "GLASS", "HAT", "OHAT", "GONG",
           "RIDE"],
}
ROLE = {   # role -> key code, per kit
    "DRUMS": dict(K="BD1", K2="BD2", S="SD1", S2="SD2", CP="HCP", CH="CH", OH="OH", TL="LT", TM="MT", TH="HT",
                  RIM="RIM", CB="COW", TB="TAM", CR="CRS", RD="RID", P1="COW", P2="TAM", X="SD2"),
    "ANALOG": dict(K="BD1", K2="BD2", S="SD1", S2="SD2", CP="SD3", CH="HH", OH="OH", TL="T5", TM="T3", TH="T1",
                   RIM="RIM", CB="CLK", TB="CLK", CR="BOM", RD="OH", P1="T2", P2="T4", X="SD3"),
    "FM": dict(K="BD1", K2="BD2", S="SD1", S2="SD2", CP="CLAP", CH="HAT", OH="OHAT", TL="LT", TM="MT", TH="HT",
               RIM="WOOD", CB="BELL", TB="GLASS", CR="GONG", RD="RIDE", P1="BELL", P2="WOOD", X="SD2"),
}
# the grooves: name, then the roles' lines (ACC = accent). 16 per kit.
G = {
    "DRUMS": [
        ("DISCO", dict(K=B, CP="....x.......x...", S="....x.......x...", CH=E, OH=OFF, TB=S, ACC=B)),
        ("HOUSE", dict(K=B, CP="....x.......x...", CH="..x...x...x...x.", OH="..x...x...x...x.", RIM="...x......x..x..", ACC=B)),
        ("ELECTRO", dict(K="x......x..x.....", S="....x.......x...", CH=S, CB="x..x..x.......x.", ACC="x...x...x...x...")),
        ("FUNK", dict(K="x.x.......x..x..", S="....x..x.x..x...", CH=E, OH=".......x........", ACC="x...x.......x...")),
        ("HIP HOP", dict(K="x......x..x.....", S="....x.......x...", CH=E, CP="....x.......x...", ACC=B)),
        ("BOOM BAP", dict(K="x.........x..x..", S="....x.......x..x", CH="x.x.x.xxx.x.x.x.", ACC="x...x.......x...")),
        ("NEW WAVE", dict(K="x...x...x...x...", S="....x.......x...", CH=S, TB="....x.......x...", ACC=B)),
        ("SYNTHPOP", dict(K="x.....x.x.......", S="....x.......x...", CP="....x.......x...", CH=E, OH="..............x.", ACC=B)),
        ("ROCK", dict(K="x.......xx......", S="....x.......x...", CH=E, CR="x...............", ACC="x...x...x...x...")),
        ("MOTOWN", dict(K="x.x...x.x.x...x.", S="....x.......x...", TB=B, CH=E, ACC=B)),
        ("ONE DROP", dict(K="........x.......", RIM="........x.......", CH="x.x.x.x.x.x.x.x.", OH="..............x.", ACC="........x.......")),
        ("BREAKBEAT", dict(K="x.x.......x.....", S="....x..x.x..x..x", CH=E, OH="..........x.....", ACC="x...x.......x...")),
        ("TECHNO", dict(K=B, CH=OFF, OH=OFF, RD=E, CP="....x.......x...", ACC=B)),
        ("ITALO", dict(K=B, S="....x.......x...", CP="....x.......x...", CH=S, OH=OFF, CB="...x...x...x...x", ACC=B)),
        ("MIAMI BASS", dict(K="x......x..x...x.", K2="...x............", CP="....x.......x...", CH=S, CB="..x...x...x...x.", ACC=B)),
        ("SHUFFLE", dict(K="x.....x.x.....x.", S="....x.......x...", CH="x..xx..xx..xx..x", ACC=B)),
    ],
    "ANALOG": [
        ("80S POP", dict(K="x.....x.x.......", S="....x.......x...", CH=E, TH="..............x.", ACC=B)),
        ("BALLAD", dict(K="x.........x.....", S="....x.......x...", CH=E, CR="x...............", ACC="x...x.......x...")),
        ("SYNTH ROCK", dict(K="x.x.....x.x.....", S="....x.......x...", CH=E, OH="......x.......x.", ACC=B)),
        ("TOM DISCO", dict(K=B, S="....x.......x...", TH="..x...x...x...x.", TM="...x.......x....", CH=S, ACC=B)),
        ("EBM", dict(K=E, S="....x.......x...", CH=OFF, CB="x...x...x...x...", ACC=B)),
        ("ELECTROFUNK", dict(K="x......x..x.....", S="....x.......x...", CP="....x.......x...", CH=S, P1="......x.......x.", ACC=B)),
        ("NEW BEAT", dict(K="x...x...x...x...", S="....x.......x...", K2="...x.......x....", CH=OFF, RIM="x..x..x.x..x..x.", ACC=B)),
        ("DARKWAVE", dict(K="x...x...x...x...", S="....x.......x...", CH=S, TL="...............x", ACC=B)),
        ("HI-NRG", dict(K=B, S="....x.......x...", CH=OFF, OH=OFF, CP="....x.......x...", ACC=B)),
        ("PEW PEW", dict(K="x.......x.......", S="....x.......x...", TH="..x.......x.....", TM="......x.......x.", CH=E, ACC=B)),
        ("TOM GROOVE", dict(K="x..x..x...x.....", TH="....x.......x...", TM="..x...x...x...x.", TL=".x.......x......", CH=E, ACC=B)),
        ("BIG BEAT", dict(K="x.........x.....", S="....x.......x...", CP="....x.......x...", CH=S, CR="x...............", ACC="x...x.......x...")),
        ("GOTH", dict(K="x.......x.x.....", S="....x.......x...", TL="..........x.x...", CH=E, ACC=B)),
        ("INDUSTRIAL", dict(K="x..x..x...x..x..", S="....x.......x...", CP="....x..x....x..x", RIM=S, ACC=B)),
        ("SPACE", dict(K="x...........x...", TH="..x.....x.......", TM=".....x.....x....", CR="x...............", CH=E, ACC="x.......x.......")),
        ("BOOM", dict(K="x.......x.......", CR="x.......x.......", S="....x.......x...", CH=E, ACC=B)),
    ],
    "FM": [
        ("FM POP", dict(K="x.....x.x.......", S="....x.......x...", CH=E, CB="..x.......x.....", ACC=B)),
        ("CITY POP", dict(K="x.....x...x.....", S="....x.......x...", CH=S, OH="..............x.", RIM="...x......x.....", ACC=B)),
        ("J-POP", dict(K="x...x...x...x...", S="....x.......x...", CH=E, TB="....x.......x...", ACC=B)),
        ("NEW JACK", dict(K="x..x..x...x.....", S="....x.......x...", CP="....x.......x...", CH="x.xxx.xxx.xxx.xx", ACC=B)),
        ("GARAGE", dict(K="x.........x.....", S="....x.......x...", CH="..x...x...x...x.", RIM="...x..x..x....x.", ACC=B)),
        ("2-STEP", dict(K="x......x..x.....", S="....x.......x...", CH="x.xxx.x.x.xxx.x.", CB=".......x........", ACC=B)),
        ("GLITCH", dict(K="x..x.x....x..x..", S="....x...x...x..x", CH="xx.x.xx.xx.x.xx.", TB="..x...........x.", ACC=B)),
        ("BELL HOUSE", dict(K=B, CP="....x.......x...", CH=OFF, CB="x..x..x...x..x..", ACC=B)),
        ("MINIMAL", dict(K=B, RIM="...x.....x....x.", CH=OFF, TB="......x.......x.", ACC=B)),
        ("FUTURE FUNK", dict(K="x.x...x...x.....", S="....x.......x...", CP="....x.......x...", CH=S, OH="......x.......x.", ACC=B)),
        ("SYNTHWAVE", dict(K="x...x...x...x...", S="....x.......x...", CH=E, CR="x...............", ACC=B)),
        ("TRAP", dict(K="x.........x.....", S="........x.......", CH="x.x.x.xxx.x.xxxx", ACC="x.......x.......")),
        ("DEEP HOUSE", dict(K=B, CP="....x.......x...", CH="..x...x...x...x.", RD=E, ACC=B)),
        ("TECH HOUSE", dict(K=B, CP="....x.......x...", CH=S, OH=OFF, RIM="..x.......x..x..", ACC=B)),
        ("GAMELAN", dict(K="x.......x.......", CB="x.x..x.x.x..x.x.", RIM="..x...x...x...x.", CR="x...............", TB="....x.......x...", ACC=B)),
        ("DUB", dict(K="x.......x.......", S="........x.......", RIM="....x.......x...", CH=E, CR="x...............", ACC="........x.......")),
    ],
}


def _or(a, b):
    return "".join("x" if "x" in (p, q) else "." for p, q in zip(a, b))


def _variants(lines):
    """main, variation, fill, break of one groove (role lines)"""
    v1 = dict(lines)
    v2 = dict(lines)                          # variation: a pickup kick, an open hat, the snare's ghost
    v2["K"] = _or(lines.get("K", "." * 16), "..............x.")
    v2["OH"] = _or(lines.get("OH", "." * 16), "......x.........")
    if "S" in lines:
        v2["S"] = _or(lines["S"], ".......x........")
    f = {r: p[:12] + "...." for r, p in lines.items() if r not in ("CR",)}   # fill: the last beat a roll
    f["K"] = lines.get("K", "." * 16)[:12] + "x..."
    f["TH"], f["TM"], f["TL"] = "............x...", ".............x..", "..............xx"
    f["S"] = lines.get("S", "." * 16)[:12] + "..x."
    f["ACC"] = lines.get("ACC", B)[:12] + "x.xx"
    br = {r: p for r, p in lines.items() if r in ("CH", "OH", "RD", "TB", "CB", "RIM", "P1")}   # break: no kick, no snare
    br["K"] = "x..............."
    br["CR"] = "x..............."
    br["ACC"] = "x..............."
    return v1, v2, f, br


def kit_bank(kit):
    out = []
    for name, lines in G[kit]:
        for suffix, v in zip((" 1", " 2", " FILL", " BRK"), _variants(lines)):
            d = {}
            for role, pat in v.items():
                code = "ACC" if role == "ACC" else ROLE[kit][role]
                d[code] = _or(d.get(code, "." * 16), pat)
            n = name + suffix
            if len(n) > 13:
                n = name[:13 - len(suffix)] + suffix
            out.append((n, d))
    assert len(out) == 64, (kit, len(out))
    return out


def rows_of(bank, codes):
    rows, names, resolved = [], [], []
    for name, lines in bank:
        assert len(name) <= 13, name
        steps = [0] * 16
        for code, pat in lines.items():
            if not pat:
                continue
            assert len(pat) == 16 and set(pat) <= set("x."), (name, code, pat)
            steps[15 if code == "ACC" else codes.index(code)] |= sum(1 << i for i, c in enumerate(pat) if c == "x")
        for s in range(16):              # the pairs share a voice: one hit per group per step (the sparser line
            for i in range(15):          # keeps the step, the busier one gives it up)
                for j in range(i + 1, 15):
                    if GROUP[i] == GROUP[j] and steps[i] >> s & 1 and steps[j] >> s & 1:
                        lose = i if bin(steps[i]).count("1") > bin(steps[j]).count("1") else j
                        steps[lose] &= ~(1 << s)
                        resolved.append(f"{name} {s + 1}: {codes[lose]}")
        rows.append(steps)
        names.append(name)
    return rows, names, resolved


def main(out):
    assert len(P) == 64, len(P)
    banks = [("DRUMS", kit_bank("DRUMS"), KIT_CODES["DRUMS"]), ("LATIN", P, CODES[:15])] + \
        [(k, kit_bank(k), KIT_CODES[k]) for k in ("ANALOG", "FM")]           # (A DRUMS, B LATIN: swapped)
    rows, names, nres = [], [], 0
    for kit, bank, codes in banks:
        r, n, res = rows_of(bank, codes)
        # the accent steps also kick: ACC (track 16) copied onto track 1, added to its own hits (not where track 2,
        # its shared voice, already plays)
        r = [[row[0] | (row[15] & ~row[1])] + list(row[1:]) for row in r]
        rows += r
        names += n
        nres += len(res)
    L = ["/* generated by tools/gen_patterns.py - the Drummatic's factory patterns: 4 banks of 64 (A DRUMS, B LATIN,",
         " * C ANALOG, D FM) */", "#pragma once",
         f"static const uint16_t T7_FACTORY[{len(rows)}][16] = {{"]
    for n, r in zip(names, rows):
        L.append("    {" + ", ".join(f"0x{v:04X}" for v in r) + f"}},   /* {n} */")
    L.append("};")
    L.append(f"static const char *const T7_PAT_NAME[{len(names)}] = {{")
    for i in range(0, len(names), 4):
        L.append("    " + " ".join(f'"{n}",' for n in names[i:i + 4]))
    L.append("};")
    Path(out).write_text("\n".join(L) + "\n")
    print(f"{out}: {len(rows)} patterns ({nres} shared-voice hits given up)")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else
         str(Path(__file__).resolve().parents[1] / "firmware" / "src" / "drummatic_patterns.h"))
