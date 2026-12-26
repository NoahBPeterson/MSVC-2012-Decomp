# RdrGetTuples (0x10129be0): where it stands

It has 16,731 bytes in two pieces and about 4,500 instructions. State on 2026-12-26:

| build of `src/reader/gettuples.cpp` | blocks with the original's instructions | also its registers | also its stack slots |
|---|---|---|---|
| with `lines.txt` forced | 709 of 710 | 706 | 705 |
| the state before (RedWatchWanderer, #940) | 676 of 710 | 629 | 621 |
| plain | 82% of the instructions (`check.py`) | | |

A block here starts at a jump target of the original, or behind a jump, and is looked up in ours by walking both flow graphs
in step from the entry, so block order and copied endings are not part of the count. (#940 split at more places and
counted 743 of 773 blocks for the state before.) Nothing is proven. The one block of 710 is the first: it differs only in how
the comparison writes `fs:[0x2c]`. What is left: two operand orders in the copy loop at 0x1012b4cb (two `swap` lines, whose
numbers change with every edit), then the proof with `prove_layout.py`.

`lines.txt` now ends with a `layout` line, the original's block order. Read from top to bottom, 4,394 of the original's 4,583
instructions stand in the same place (2,327 without that line).

## The files

* `src/reader/gettuples.cpp`: the source, built with `/GL` and `/LTCG`. It has bodies for a few callees (below) and callers
  with other arguments, because the link otherwise drops arguments the original passes. There is one file now for the
  source and for the forced build.
* `lines.txt`: the c2force lines for that file: a guessed profile (`counts`), registers, slots, `conv`, `order`. The
  numbered names (`t16277`) change with every source edit, and so can the `#k` behind a name, so the lines fit this file
  only. About 30 lines or keys are refused or hit nothing (`# c2force .. refused` in the log); they are left over from earlier texts.

The lines need c2scope 28171459 or later: the `counts` lines of the inlined callees use `cK@ID` keys (`c1@6=..`), which
older versions do not know. To build it with c2scope beside this repository:

```python
import sys
sys.path[:0] = ["../c2scope/tools", "tools", "tools/lib"]
import prove_layout as P
P.load(".")
lines = open("docs/handoff/10129be0/lines.txt").read().split("\n")
log, code = P.compile_(".", "src/reader/gettuples.cpp", [l for l in lines if l], "work/scratch/handoff")
print(code)
```

**Source lines as keys in `counts`.** The line of the main function has `L20#1=598599/179580` instead of `@N=..`: the
branch on source line 20, counted from the function's head (the head is 0), the first one on that line, taken / not
taken. `switch@L23=0:149650,1:181` is the switch on line 23, value:count. `@N` counts all branches of the function, so one
new `if` moves every key behind it; the `L` keys only move when lines are added above them inside the function. A comment
before the function moves nothing.

## What is known

Each was checked by building with the lines and comparing the block at the address with the original.

* **The thread's variables** are one struct, `tls_0`, whose block starts at 8 (`ThreadArea`). With `tls_8` as a variable of
  its own every access differs by 8 in the comparison.
* **The binary operators share one call** behind an inner switch that only sets the opcode: ten blocks have `mov edx,
  0x52e; push 0` in this order.
* **`TypeSystem::GetType` has its body in the file** (0x1012aa57 and 0x1012acb6, `RecordUnsafeCast`): the link then sees
  that the call writes no memory, and reloads behind it go away. In general, where ours loads a value again behind a call
  and the original does not, look for the callee's body first.
* **The other known callees.** After `Tuple::InsertListAfter` the original still uses edx, after `Tuple::Unlink` ecx: that
  needs their bodies in the file. `Tuple::MakeTmpIntrinsic` and `RdrEntry` get junk for arguments they do not read.
  `Tuple::Remove` (0x100a9fd0) does not read its second argument, so the call at 0x1012c745 has no `xor edx, edx`: a `conv` line.
* **0x1012b0ab**: the label's symbol is read twice and its count stored back though 0 is added. `CountOf` returns a reference
  with an `__assume`; `symbol->branchCount = CountOf(symbol) + count` gives the store without `volatile`.
* **The pool allocator** (`GetMem28`): where the new block does not become the current one, the address of its data is
  computed before its size is read (0x102b57b0). The three other copies of that code (0x1012c381, 0x1012c3a6, 0x102b56dd) need
  one line more: the block is the last value that gets a register (`prio .. last`).
* **Values passed by reference**: `AppendValueForCaller` reads `tuple` behind its first call, and `IsShortCircuitValue` reads
  `stack` again behind the call of `CmpLeafs`. With reference parameters eight blocks at 0x102b6057 to 0x102b6324 have the
  original's loads. In general, where the original reads a local variable again behind a call and ours keeps it in a
  register, look for a reference.
* **`FindRichTypeInline`** sets `type` to 0 behind the read of the table (0x1012a40e). This shows only with the type in ecx.
* **`PogoSwMakeSwitch`** does not read its second argument (a `conv` line), so there is no `mov edx, esi` at 0x102b5b87.
* **The pop of the tree stack** (0x1012a7da): `Back()` has a local for the end, `PopBack()` reads `_Mylast` twice. Seven other
  texts read the element through the first register or leave the copy out. This text also put 0x102b5780 and 0x102b5788 right.
* **`BranchListTuple` has a base class that sets the kind** (0x1012b031): the kind is then stored before the table of
  virtual functions. `MakeLabel` sets the opcode before the symbol (0x1012afa5).
* **`P1_ANDAND` and `P1_OROR`** merge into `tuple` (0x1012c115), as the unused value does. There is no variable `left`.
* **`P1_TRUNCATE`** sets the flag in two statements, one for a leaf and one for the result of an instruction (0x102b59db).
* **0x102b5d08** keeps its own push because one `tailmerge` line stops c2 from sharing it with the push of `P1_CONST`.
* **`vector::_Xlen`** gets no `this` at 0x1012ca6f: a `conv` line.
* **0x1012b4c5, the copy loop**: one pointer and the distance to the other, with the test for an empty range before it.
* **0x1012abc7**: `Dereference` takes the flags before the type; the copy of the type is then made in the original's order.
* **0x1012ac31**: `Dereference` keeps the value in a local for the append, because its address was taken before.
* **0x102b5ad3**: `exceptTail` is read before `exceptParent`: a local for it.
* **0x1012b65e**: the symbol of the value has a local before the call of `MakeBranch`.
* **0x1012b870**: the end of a call's code is stored in `tuple`, and `stack->tail` is set in both arms of the `if`.
* **Over 10,000 tuples.** Above that, `ComputeAddressTaken` (0x1010be60) keeps a single class of pointed-to memory. The
  original is above it. The two accessors `Block` and `State` are there for that; making them simpler goes below it.
* **One variable, `tuple`, serves many cases**: the labels of `P1_BRTRUE`, `P1_BRFALSE` and `P1_GOTO`, the switch value,
  the width of a bit field, the offset of `P1_ADD_IF_NOT_NULL`, `P1_SUB_BASE`, the end of a call's code and the unused
  return value. The store to `[esp+0x18]` shows it. `P1_LABEL` has a variable of its own.
* **Repeated loads** come from accessors that return through a reference with an `__assume` (`SymbolOf`, `NextOf`).
* **No `volatile`**: one such access anywhere keeps variables from sharing stack slots.
* **Cold blocks** are those with a count of exactly 0. Case counts are the `v@ID` keys of the `counts` lines.
* **Which value is allocated first** decides which one is stored and loaded again around a cold loop. Where the original has
  a store that ours lacks, a `prio .. first` or `last` line did it (0x1012b748, 0x1012b8ed), not another text.
* **The order of the `case` labels can be read off the original.** Code that never ran keeps the order of the source in the
  cold piece, and the blocks with a count of 0 at the end of the main piece (from 0x1012c983) repeat it. Both say:
  `NAME_VALUE, ADDRESS, BITFIELD, CONVERT, CONST, TRUNCATE, BRTRUE/BRFALSE, GOTO, LABEL, OVERFLOW, EFFECT, SWITCH, ARGUMENT,
  SCOPE_BEGIN, SCOPE_END, EXIT, INTRINSIC, POSTDEC, FIELD, EXCEPT_8E, CALLEE, TEMPORARY, ADD_IF_NOT_NULL, ADD_POINTER, SUB_BASE,
  NO_RETURN_VALUE, TEXT, ZERO`. Inside `P1_INTRINSIC`: 0x5fd, 0xd8, 0x6c2, 0x5fe, 0x65b. The other cases have no such code. The
  source has this order now.
* **That order decides registers.** Where no register is free, c2 borrows one from the value that is not used for the longest
  stretch of code around the place, counted in source order (`NColSearchForRegionWithGap`, `src/ncolor/gapsearch.cpp`). With
  the cases in the original's order all places where `node` (ebx) or the thread's pointer (edi) is borrowed agree with the
  original, without a line. 106 forced lines were not needed any more, and 15 blocks came right by taking lines away.
* **`(size - 1) & (at / 4)` in the queue** (0x10129cb0, 0x10129e14, 0x1012c98a, 0x102b585f): c2 overwrites a temporary that is
  set once before it overwrites a variable, and the first operand before the second. With the size read into a local first and
  no variable that is set twice, all four places have the original's registers without a line or a barrier.
* **`P1_ADDRESS`**: both arms set `value`, and one `stack->tail = value` stands behind them (0x1012c173, 0x102b58d7).
* The node's operator is in edx at the big switch (0x10129d18). One line for that fixed ten blocks.
* **Drop old lines after a change of text.** Without some lines that had been right for earlier texts 11 more blocks have
  the original's registers.
* Judge a source change twice, plain and with the lines carried over: a local pointer to the thread's state looked better
  plain and was worse forced, and `P1_GOTO` was the other way round.

## What did not work

* 0x1012aa57: a reference or a pointer to the thread's state keeps the base over the call too, but leaves an `add esi`.
* 0x1012b4c5: a loop with `++dest, ++first`, an index, a second pointer, the element passed by value, `while` for `for`.
* 0x1012b0ab: `+=` through `CountOf`, or reading the count through a value-returning accessor: the store is gone.
* 0x1012c73a: a local or `tuple` for the result of `MakeTmpIntrinsic`.

## What is left

1. The 14 blocks below, the registers of 6 more and the slots of 2.
2. The profile is guessed, not measured.
3. The proof. The check has what it needs since #943 (c2scope 28171459, and RedWatchWanderer's change to `tools/lib/linked.py`
   for the size of the cold piece).

| block | difference | cause |
|---|---|---|
| 0x10129be0 | the first instructions: order, `je` and `jne` | block order |
| 0x1012ca6f | the call of `_Xlen` | does not return; the walk does not reach it in ours |
| 0x1012bd0e, 0x1012c269, 0x102b5780, 0x102b5788 | none but the name of the callee | functions the linker folded; `data/functions.csv` has our names at those addresses |
| 0x1012afa5, 0x1012b031 | order of two stores | instruction order |
| 0x1012a7da, 0x1012a7dc | place of `mov eax, ecx` | registers |
| 0x1012b564 | the thread's pointer in ecx, the type in eax | registers |
| 0x102b5d63, 0x102b6324 | a temporary in eax, ours in ecx or edx | registers |
| 0x102b5d08 | not looked at yet | |
| 0x1012b4cb, 0x1012b4d0 | `[ecx + edx]`, ours `[edx + ecx]` | order of the operands |
| 0x102b59db, 0x102b6144, 0x102b62b1, 0x102b62b5 | a temporary in eax, ours in ecx or edx | registers |
| 0x1012c115, 0x102b60e1 | a stack slot | slots |
