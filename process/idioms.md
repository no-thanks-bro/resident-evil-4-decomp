# Idioms: what made a miss match

One entry = symptom first, then the form that matched, then where. Three lines at most.
Search it, never read it through. Under 400 lines; merge instead of repeating.

Format: `[class] symptom in the asm -> what to write (function that proved it)`

## referent

## calls

## flow

[flow] dead `b` pairs at the end of a `-O0` function: every function has 2 (3 with a return value) until
the compiler has seen a function that only returns its parameter (`int f(int a) { return a; }`, a getter);
after that 0 (1). So they tell which inline functions stand before it in the file (em40 isEffJpn).
[flow] `beq` to a block at the end that loads 0 -> test the other way round with the early return first:
`if (type != 1) return 0.0f; return x;` (getBulletRatio)

## code

[code] `nop; nop` in front of `div.s`, `sqrt.s`, `div` in the middle of a block -> the division begins a
statement: give it its own line, `x = a * PI; x /= 127.0f;` (cPenWind::set)
[code] `pG->flag |= A; pG->flag |= B;` is one load for us, the original loads `pG` again -> the flag is
set by an inline with a reference or pointer, `FlagOn(pG->flag, A)`, em40 has Flg_on, STA_ON, DBG_OFF (HoldBinocular)
[code] a loop compares with a register that holds a constant (`slt` instead of `slti`) -> the count
is a variable set before the pointer: `int n = 75; COMB *p = tbl;` (itemCombineCheck)
[code] a constant stays in a saved register across calls, `addu x, x, $s2` at the end -> the variable starts with it:
`u32 r = 0x3f800000; r += Rnd() + ...;` (fRand0_1)
[code] the parameter's register is overwritten by `movz` -> assign to the parameter itself, `if (no == 0xff) no = 0x40;` (FlrAtSetDefVal)
[code] `andi x, id, 0xff` before `srl`/`andi 0x1f` of a bit field -> an inline with a `u8` parameter (IDSystem::setCk)
[code] the register keeps a member's value across a branch where ours loads it again -> a local
variable: `u8 no = t->ptn;` (cEsp4b::SetFreeWork, MotionCheckCrossFrame)

## regs

## order

## data, virtual tables, static objects

## vector unit

[code] `lqc2 vf20, lqc2 vf21, vadd.xyz vf22, vmove.w vf22,vf0, sqc2 vf22` -> an inline with one asm statement and "m"
operands (process/compiler_samples/O2/mot.cpp); in em40 these are PSVECAdd, PSVECSubtract, PSVECScale, TransMatrix.
