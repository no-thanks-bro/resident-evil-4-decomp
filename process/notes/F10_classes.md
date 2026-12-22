# F10: the class map

`tools/classes.py` reads the classes from the code of all images: run it, do not copy its output here. How it works:
every function is run with types instead of values (`tools/classflow.py`); what is read or written at an offset of a
pointer to a class is a vote for a member. Sizes: `new`, arrays, the managers, the first member of a derived class, the last access.
`config/classes.csv` holds the sizes; a row whose last column starts with `hand` is kept and wins over the reading.

**The headers.** The members of about 265 classes in `include/*.h` come from it: every member stands at its offset and every
class has its size (checked by compiling each header). `?` behind an offset = the type is a guess from few or
contradicting uses. `size X or more` = nothing beyond X was seen; `size X` = known. Classes that exist only in
modules have no header yet: `classes.py cEm10 --fields` prints the lines.

**Proven by functions that match with these headers** (at `-O2`): `cModel` setRno, setAng, setSca, setParent; `cModelInfo` addTplAddr,
setTexBlendTbl, setBlendRatio, setBlendType, setSpecular; `cEm` setStatus, clearStatus (a status is a bit number: `1 << s`);
`cDmgInfo` both `set`, clear. They are not in `src/` yet. `cModelInfo::field_0x20` points to rows of 0x10 bytes with a colour at 5, 6, 7.

**Layout rules of this compiler**
- A class without a base has its virtual table pointer *behind* its own data (`cUnit` 0x8, `cManager` 0x18, `cEsp` 0x148): write the
  members, nothing for the pointer. A derived class uses the pointer of its base.
- `Vec` as a member aligns the class to 16 and rounds its size; a class that lies at an odd place inside another one
  has `tagVec` or `float` instead. The same for `long` and 8.
- `OTW : PS2VIF1, PS2GIF`: two pointers, at 0 and 4.

- The manager's constructor is given the size of an element (`cCtrlMgr`: 0x214). It can be more than the class
  uses itself: all kinds of `cCtrl` keep their data in `work`, so a derived class adds no members.

**Traps.** Members written through a pointer that is reused for another type give `?` types. Unions show as the
type of the majority. `int` may be an unsigned or an enum; only shifts, compares and divisions tell.

## The 40 most used classes

| class | functions that use it | size | | bases |
|---|---|---|---|---|
| `cModel` | 4088 | 0x3e0 | sure | cCoord : cUnit |
| `cCoord` | 2451 | 0x110 | sure | cUnit |
| `cEm` | 1964 | 0x4d0 | sure | cModel : cCoord : cUnit |
| `cUnit` | 1701 | 0xc | sure |  |
| `cRoomData` | 888 | 0x2c | at least |  |
| `MOTION_INFO` | 858 | 0xf0 | at least |  |
| `cEmWrap` | 765 | 0x1e64 | at least |  |
| `CameraControl` | 709 | 0x910 | at least |  |
| `cAtariInfo` | 679 | 0x70 | sure |  |
| `cDmgInfo` | 664 | 0x20 | at least |  |
| `cEm10` | 628 | 0xed0 | sure | cEm : cModel : cCoord : cUnit |
| `cSatMgr` | 609 | 0x24 | at least | cManager<cSat> |
| `cPlayer` | 559 | 0xac0 | at least | cEm : cModel : cCoord : cUnit |
| `tagVec` | 394 | 0x10 | sure |  |
| `cItemMgr` | 294 | 0x30 | at least |  |
| `IDSystem` | 289 | 0x54 | at least |  |
| `MessageControl` | 284 | 0x1020 | at least |  |
| `SUB_SCREEN` | 266 | 0x3f0 | at least |  |
| `cLightInfo` | 252 | 0x80 | at least |  |
| `Message` | 239 | 0xfc | at least |  |
| `cPlWep` | 234 | 0x44 | sure |  |
| `cObjWep` | 230 | 0x440 | at least | cObj : cModel : cCoord : cUnit |
| `OTW` | 229 | 0x18 | sure | PS2VIF1 |
| `EventMgr` | 227 | 0x158 | at least | cManager<Event> |
| `cManager<cEm>` | 208 | 0x1c | sure |  |
| `ID_UNIT` | 208 | 0x1b0 | at least |  |
| `cEmDoor` | 172 | 0xa10 | at least | cEm : cModel : cCoord : cUnit |
| `cR209Door` | 144 | 0x50 | at least |  |
| `cEsp` | 141 | 0x150 | at least |  |
| `cObjMgr` | 139 | 0x20 | at least | cManager<cObj> |
| `cManager<cObj>` | 131 | 0x1c | sure |  |
| `cActionButton` | 131 | 0x44 | at least |  |
| `cSubChar` | 129 | 0xa50 | at least | cEm : cModel : cCoord : cUnit |
| `cModInfoMgr` | 121 | 0x1c | at least | cManager<cModelInfo> |
| `cEmMgr` | 120 | 0x20 | at least | cManager<cEm> |
| `cModelInfo` | 119 | 0x130 | at least | cUnit |
| `cEmWep` | 116 | 0x760 | at least | cEm : cModel : cCoord : cUnit |
| `cEm39` | 112 | 0xf70 | at least | cEm : cModel : cCoord : cUnit |
| `Event` | 111 | 0x140 | sure | cUnit |
| `YARARE_INFO` | 111 | 0x40 | at least |  |
