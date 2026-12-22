# F3: the rebuild of the boot ELF

`tools/dk.sh python3 configure.py && tools/dk.sh ninja` (always both), `tools/verify.sh` checks. From nothing 23 s
(17 s of it splat), after one changed file 1-2 s.

| piece | what |
|---|---|
| `tools/split.py` | disc -> `asm/` through splat; its configuration is written from the ELF's sections, `config/units.csv`, `config/sections.csv` and the names of `tools/image.py`. Runs only when one of these changed |
| `configure.py` | `build.ninja`, linker script (every unit at its address in every section), `build/manifest.json`. A unit is C as soon as `src/<unit>.cpp` exists |
| `tools/deadstrip.py` | the original linker's removal of functions, on a compiled object |
| `tools/check_files.py`, `config/not_rebuilt.txt` | hashes of all 136 files; what is not rebuilt is named in the last line of `verify.sh`; an unlisted missing file, or a listed one that exists, is an error |

ELF header, section table and the vector unit overlays (`.DVP.overlay`: microcode that also lies in `.data`) are taken
over raw. `.sndata` is written by name: a C unit that lacks a named function, or has it under a wrong name, does not link.

## Leftovers of removed functions

The linker removed functions without a user, and all copies but the first of an inline function, in units of 8 bytes;
a function with an odd number of instructions leaves its last one and the padding word. Proof: the GCC runtime of main against the whole one in `em10`: of the nine functions removed
between `__unpack_f` and `fptoui` the six of odd size have their last words there, in order, the three of even size nothing.
Relocated fields of leftovers are 0. `.rodata` was not cleaned: second copies of virtual tables
and the literals of removed functions are still there.
A C unit gives them by itself when its classes are complete; `deadstrip.py -v` lists where source and game differ.
A leftover of an unknown function is taken from the disc, so it does not stop a unit.

First real test: `process/parked/light08/light08.cpp`, a complete C++ unit (constructor, virtual destructor, type_info).
With it the boot ELF keeps its hash; both leftovers at its end come from its own removed copies of `__tf5cUnit` and
`_$_5cUnit`. It waits only for shared headers.

## What the next parts need to know

- GCC writes inline functions and virtual tables into `.gnu.linkonce` sections. The game has them in `.text` and `.rodata`
  in the order of the compiler's output; the profile does that with a `sed` step (`sections`).
- `__ti...` (type_info nodes) are common variables: the linker put them at the end of `.bss`, now part of `lib`. All
  other commons too, probably. They still need a place of their own when `lib` is taken apart.
- Japanese strings are Shift-JIS; in `asm/` they are words. Sources need a conversion before the compiler.
- `INCLUDE_ASM`: no files per function yet (F6). The compiler's own assembler would have to read them, or the object gets
  them in a second step.
- Borders in `.data` and `.bss` are the first variable used by one unit only; `.bss` is the least certain.
- `tools/units.py --csv` gives a wrong `.rodata` start for `act_btn` (0x3af1b0 is the "bad_alloc" of the GCC runtime; right:
  0x3b5d90) and starts 12 units after their first virtual table; `config/sections.csv` has the corrected values.
- The clock of the container can be seconds ahead of the host's: a file edited right after a build looked older than it.
  `configure.py` corrects the times (`fresh()`); `ninja` alone can miss an edit.

## Optimisation level per unit

Not all of main is `-O1`. The type_info functions `__tf...` have one fixed form per level (`-O1`: registers are saved first,
then `lui`; `-O2`: `lui` in second place). Checked with the compiler: `__tf` at `-O2` is exactly the code of `__tf6cLight` and
`__tf6cEsp43`, at `-O1` that of `__tf8cLight08`. No unit has both forms. Units without a `__tf` are judged by how their functions
save registers (over 70% in one block: `-O1`, under 30%: `-O2`), which is weaker evidence.

`-O1`: cam_ctrl card ctrl11 ctrl12 ctrl14 em_bar em_wep eye_of_ada item map_obj mc mercenaries merchant mes
movie_browser obj13 obj14 obj15 obj16 obj19 obj1b obj1c obj1d obj20 obj26 obj41 obj_battery obj_bull obj_gon
obj_gondola obj_missile obj_pillar obj_robo obj_rocket obj_subwep obj_trolley obj_wep obj_yagura option pl_ashley
pl_damage pl_event pl_leon pl_npc ps2card ps2dvd ps2snd sscrn cam_app cam_qfps cockpit em_shield event examine filter
filter00 filter01 filter03 filter07 filter09 filter0a filter0c filter0d id_sys id_tex light07 light08 obj00 obj01
obj03 obj04 obj05 obj06 obj08 obj09 obj10 obj12 obj18 ps2otw ps2sofdec rnd CseBase ealMidSeq eflSifRpc emlPhd
emlRpcQueue emlSystem emlSe emlTsb

`-O2`: area at_check atari atari_info cam_motion camera cdataswap ctrl datactrl dmg dvd eff_sys em em_cloth em_set
em_atck em_barred em_barrel em_box em_door em_hit em_item em_mine em_rack em_rock em_switch em_torch em_tree em_window
eprintf esp_array esp_call esp_efm esp_sub espgen espgen00 espgen01 espgen02 espgen10 espgen42 espgen43 espgen45 est
EtcModel fade filter06 flr_at game geometry hermite item_model light light01 light02 light03 light05 main main_mem
main_sub math model motion obj obj02 pad path pen_cloth pl_class pl_sub pl_wep ps2_dealtim2 ps2_dma ps2gx ps2mtx ps2os
ps2scheduler ps2trans ps2vif1 pzl quake read roomdata route sce_at sce_cable sce_com sce_sys scr_smd se_at shape stage
sub TexRender TexSys title trans trans_light tv_mode view cloth data_swap em_obj esp00 esp01 esp02 esp03 esp04 esp05
esp06 esp07 esp08 esp09 esp0a esp0b esp0c esp0d esp0e esp0f esp10 esp11 esp12 esp13 esp14 esp15 esp16 esp17 esp18
esp19 esp1a esp1b esp3f esp40 esp41 esp42 esp43 esp44 esp45 esp46 esp47 esp48 esp49 esp4a esp4b esp4c esp4d esp4e
esp4f et foot_shadow ik ps2ot ps2gif ps2init

Open (too few functions, or mixed): light_area pl_push player act_btn ps2pad ssprim esp espgen40 espgen44 filter05 light04 light06
light10 ps2global ps2vi at_eff_info cinesco cons CseApi emlGuid emlMemMap eflSpuMap. `cselib` (Cse*, eal*, eml*, efl*) has other
flags anyway. Modules: `em09` to `em3f`, `pl…`, `sscrn`, `wep…` and the stages that have a `__tf` show the `-O1` form;
`em40` to `em4f` all have a third one (112 bytes), the unoptimised code of `em40`.
