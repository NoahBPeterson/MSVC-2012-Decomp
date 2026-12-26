# RdrGetTuples (0x10129be0): where it stands

Claimed (pull request 940). It has 16,731 bytes in two pieces and about 4,500 instructions. State on 2026-12-26:

| build of `src/reader/gettuples.cpp` | blocks with the original's instructions | also its registers and stack slots |
|---|---|---|
| with `lines.txt` forced | 720 of 773 | 636 |
| plain | 82% of the instructions (`check.py`) | |

A block here is what stands between two jump targets or jumps of the original (773 of them). Block order is not counted.
Nothing here is proven yet.

## The files

* `src/reader/gettuples.cpp`: the source, built with `/GL` and `/LTCG`. It has bodies for a few callees (below) and callers
  with other arguments, because the link otherwise drops arguments the original passes.
* `lines.txt`: the c2force lines for that file: a guessed profile (`counts`), registers, slots, `conv`, `order`. The
  numbered names (`t16277`) change with every source edit, so the lines fit this file only. The keys of the main
  function's `counts` line are source lines, counted from the function's head.

To build it with c2scope 28171459 or later beside this repository:

```python
import sys
sys.path[:0] = ["../c2scope/tools", "tools", "tools/lib"]
import prove_layout as P
P.load(".")
lines = open("docs/handoff/10129be0/lines.txt").read().split("\n")
log, code = P.compile_(".", "src/reader/gettuples.cpp", [l for l in lines if l], "work/scratch/handoff")
print(code)
```

## What is known

* **Over 10,000 tuples.** Above that, `ComputeAddressTaken` (0x1010be60) keeps a single class of pointed-to memory. The
  original is above it. The two accessors `Block` and `State` are there for that; making them simpler goes below it.
* **One variable, `tuple`, serves many cases**: the labels of `P1_BRTRUE`, `P1_BRFALSE` and `P1_GOTO`, the switch value,
  the width of a bit field, the offset of `P1_ADD_IF_NOT_NULL`, `P1_SUB_BASE` and the unused return value. The store to
  `[esp+0x18]` shows it. `P1_LABEL` has a variable of its own.
* **Repeated loads** come from accessors that return through a reference with an `__assume` (`SymbolOf`, `NextOf`).
* **Known callees.** After `Tuple::InsertListAfter` the original still uses edx, after `Tuple::Unlink` ecx: that needs
  their bodies in the file. `Tuple::MakeTmpIntrinsic` and `RdrEntry` get junk for arguments they do not read.
* `TypeSystem::GetType` has its body in the file too: with it the link sees that the call writes no memory, and the
  reloads behind it go away. `Tuple::Remove` (0x100a9fd0) does not read its second argument (a `conv` line).
* **The copy loop at 0x1012b4c5** is one pointer and the distance to the other.
* **No `volatile`**: one such access anywhere keeps variables from sharing stack slots.
* **The binary operators share one call** behind an inner switch that only sets the opcode: ten blocks have `mov edx,
  0x52e; push 0` in this order.
* **Cold blocks** are those with a count of exactly 0. Case counts are the `v@ID` keys of the `counts` lines.
* The node's operator is in edx at the big switch (0x10129d18). One line for that fixed ten blocks.
* Judge a source change twice, plain and with the lines carried over: a local pointer to the thread's state looked better
  plain and was worse forced, and `P1_GOTO` was the other way round.

## What did not work

* `tuple` for the end of a call's code (0x1012b882), though the original stores it there: 603 blocks instead of 633.

## What is left

1. The blocks below, where the instructions differ or a neighbour's code stands in the block. Some differ only by
   where a block ends or which copy of a shared ending is kept, which belongs to the block order.
2. Registers and slots of 84 more blocks.
3. Block order, then the proof. For it `tools/lib/linked.py` has to look for the cold piece in `.text$zy` only, and to
   compare thread variables by their offset. The c2scope version the check uses has to know the `cK@ID` keys (28171459).

Blocks that differ:

```
10129be0 10129c78 10129c93 10129cb2 10129cde 10129f2e 1012a06b 1012a40e 1012a656 1012a77b 1012aa6c 1012aa8f
1012ab8b 1012ac4e 1012acf2 1012ad45 1012afb1 1012b03b 1012b081 1012b13f 1012b53b 1012b564 1012b58d 1012b748
1012b870 1012b8b1 1012b91f 1012bb3b 1012bf5f 1012bf82 1012c0c3 1012c381 1012c3a6 1012c47c 1012c494 1012c68c
1012c9b4 1012ca6f 102b5698 102b56dd 102b5746 102b5788 102b57b0 102b5957 102b5966 102b5b78 102b5b87 102b6057
102b60c2 102b6144 102b6309 102b6324 102b64be
```
