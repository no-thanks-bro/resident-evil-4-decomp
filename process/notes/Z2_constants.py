#!/usr/bin/env python3
"""Numbers cast to an enum become the names that the headers have for them (process/notes/Z2_review.md).

    python3 process/notes/Z2_constants.py FILE...      from the root of the checkout; changes the files

Run it when no lane has open work in the files, then tools/verify.sh. Only the text changes, not the values.
"""
import re
import sys

OPEN_BOX = """DOORS DOOR_Y_MINUS DOOR_Y_PLUS LID_X_PLUS LID_X_MINUS LID_Z_PLUS LID_Z_MINUS PARTS_X_PLUS PARTS_X_MINUS
PARTS_Z_PLUS PARTS_Z_MINUS LID90_X_PLUS LID90_X_MINUS LID90_Z_PLUS LID90_Z_MINUS SLIDE_X_PLUS SLIDE_X_MINUS
SLIDE_Z_PLUS SLIDE_Z_MINUS DOOR_Y_MINUS_2 DOOR_Y_PLUS_2 FALL_TILT FALL DOORS_WIDE DOOR_WIDE_Y_MINUS
DOOR_WIDE_Y_PLUS""".split()
PRIORITY = (0, 2, 5, 6, 11, 12, 15)
NUM = r"(0x[0-9A-Fa-f]+|\d+)\b"


def convert(text):
    def prio(m):
        n = int(m[1], 0)
        return "SCE_PRIORITY_%d" % n if n in PRIORITY else m[0]

    text = re.sub(r"\(OpenBoxType\)" + NUM, lambda m: "OPEN_BOX_" + OPEN_BOX[int(m[1], 0)], text)
    text = re.sub(r"\(SCE_PRIORITY\)" + NUM, prio, text)
    text = re.sub(r"\(SCE_LEVEL\)(20|0x14)\b", "SCE_LEVEL_ANY", text)
    text = re.sub(r"\bSceExec\((20|0x14),", "SceExec(SCE_TASK_ANY,", text)
    return text


for path in sys.argv[1:]:
    with open(path, encoding="utf8", newline="") as f:
        old = f.read()
    new = convert(old)
    if new != old:
        with open(path, "w", encoding="utf8", newline="") as f:
            f.write(new)
