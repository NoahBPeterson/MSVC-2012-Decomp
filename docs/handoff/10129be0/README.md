# RdrGetTuples (0x10129be0): where it stands

We have handed this function back; whoever wants it can go on from here. It has 16,731 bytes in two pieces and about
4,500 instructions. State on 2026-12-26:

| build of `src/reader/gettuples.cpp` | blocks with the original's instructions | also its registers and stack slots |
|---|---|---|
| with `lines.txt` forced | 743 of 773 | 678 |
| plain | 82% of the instructions (`check.py`) | |

A block here is what stands between two jump targets or jumps of the original (773 of them; your count of 719 cuts
differently). For the count both flow graphs are walked in step from the entry, so block order and copied endings are not
part of it. Our code has 16,868 bytes. Measured the same way, the earlier state (633 of 719) had 704 and 660 of 773, once
the thread's variables had their right offsets. Nothing is proven.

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
* The node's operator is in edx at the big switch (0x10129d18). One line for that fixed ten blocks.
* **Drop old lines after a change of text.** Without some lines that had been right for earlier texts 11 more blocks have
  the original's registers.
* Judge a source change twice, plain and with the lines carried over: a local pointer to the thread's state looked better
  plain and was worse forced, and `P1_GOTO` was the other way round.

## What did not work

* 0x1012aa57: a reference or a pointer to the thread's state keeps the base over the call too, but leaves an `add esi`.
* 0x1012b4c5: a loop with `++dest, ++first`, an index, a second pointer, the element passed by value, `while` for `for`.
* 0x1012b0ab: `+=` through `CountOf`, or reading the count through a value-returning accessor: the store is gone.
* 0x1012a40e: `type = 0` in the `else` arm, before the test only, or behind the read of the table.
* 0x1012c73a: a local or `tuple` for the result of `MakeTmpIntrinsic`.

## What is left

1. The 30 blocks below.
2. Registers and slots of 65 more blocks.
3. Block order, only looked at: 14 blocks stand on the wrong side of hot and cold.
4. The profile is guessed, not measured.
5. The proof. The version of c2scope the check uses has to know the `cK@ID` keys (28171459), and `tools/lib/linked.py`
   needs the change below.

Six blocks differ only in the name of a called function whose code the linker shared; `data/functions.csv` lists our name
among those at that address, so they should be right: 0x1012bb3b (`operator!=`, 0x10133fe0), 0x1012bf82 and 0x1012c47c
(`empty`, 0x101379d0), 0x102b5698, 0x102b5746 and 0x102b5788 (`construct`, 0x100f2610).

The others. An empty cell means that the other side has an instruction more. "Guess" is a guess.

| block | original | ours | cause |
|---|---|---|---|
| 0x1012a06b |  | `xor ecx, ecx` | goes with 0x1012a40e |
| 0x1012a40e | `xor ecx, ecx; mov [esp + 0x14], edx` | `mov [esp + 0x14], edx` | the original sets ecx to 0 before the test, ours at the shared end; three places for `type = 0` in `FindRichTypeInline` did not help |
| 0x1012a77b |  | `lea eax, [esp + 0x58]` | the address is computed once more in ours; guess: a shared ending |
| 0x1012a7dc | `mov eax, ecx` | `mov eax, ecx` | order of the copy; guess: registers |
| 0x1012aa6c |  | `mov [esp + 0x10], ecx` | `RecordUnsafeCast`, first copy; guess: registers only (operator in esi, module in ecx and read again) |
| 0x1012aa8f | `mov ecx, [edi]; mov ecx, [ecx + 0x850]` | `mov ecx, [esi + 0x850]; mov edx, [esp + 0x10]` | same |
| 0x1012afb1 | `mov [esi + 0x2c], eax` | `mov [esi + 0x2c], eax` | order of two stores |
| 0x1012b03b | `mov [ecx], ??_7BranchListTuple@@6B@` | `mov [ecx], ??_7BranchListTuple@@6B@` | order of two stores |
| 0x1012b081 | `lea edx, [esi + 0x2c]` | `mov edx, 0x2c` | esi is 0 here: the original adds to it, ours has the constant |
| 0x1012b564 | `mov eax, [ebx + 8]; mov [esp + 0x10], eax; xor ecx, ecx` | `mov eax, [ebx + 8] ; mov [esp + 0x10], eax; xor ecx, ecx` | order; came with the `prio` line that puts `sym` into esi. Guess: the type should be in eax, the thread pointer in ecx |
| 0x1012bf5f | `cmp [SymbolRichTypesPopulated], esi` | `cmp [SymbolRichTypesPopulated], 0` | esi is 0 here; the original compares with it. Guess: the list is in esi there, in eax in ours |
| 0x1012c381 | `mov [esp + 0x20], edx` |  | the inline pool allocator in the tree stack: the original keeps the new block in a slot of its own and adds 8 to the register. Guess: block and data are one variable that changes |
| 0x1012c3a6 | `add edx, 8; mov eax, [esp + 0x20] ; mov [esp + 0x28], edx` | `mov ebx, [esp + 0x1c]; lea ecx, [edx + 8]; mov [esp + 0x30], ecx; mov ecx, ebx` | as 0x1012c381 |
| 0x1012c68c | `mov edx, eax` |  | the result goes through edx; a local for it and `tuple` for it did not help |
| 0x102b56dd | `mov eax, [esp + 0x20] ; add edx, 8; mov eax, [esp + 0x20] ; mov [esp + 0x28], edx` | `lea ecx, [edx + 8]; mov [esp + 0x30], ecx` | as 0x1012c381 |
| 0x102b57b0 | `mov eax, [esp + 0x20] ; add edx, 8; mov [esp + 0x24], edx` | `add edx, 8; mov [esp + 0x30], edx` | as 0x1012c381 |
| 0x1012b13f |  | `mov ecx, eax` | not looked into |
| 0x102b5b87 |  | `mov edx, esi` | not looked into |
| 0x102b6057 | `mov esi, [esp + 0xc]; mov [esp + 0x10], eax` |  | `stack` is loaded again and the first tuple is in a slot; `prio` last for it did not help |
| 0x102b60c2 | `mov eax, [esp + 0x10]` |  | same |
| 0x102b6144 | `mov edx, [esp + 0x18]; mov eax, [g_103ea4bc]; mov ecx, eax` | `mov esi, eax; mov edi, eax; mov eax, [g_103ea4bc]; mov ecx, eax` | the case for the unused return value. Guess: `tuple` stays in its slot [esp+0x18] there and is in a register in ours |
| 0x102b6309 | `cmp [esp + 0x18], 0` | `mov esi, [esp + 0x20] ; test esi, esi` | as 0x102b6144 |
| 0x102b6324 | `mov edx, [esp + 0x18]; mov ecx, eax` | `mov edi, eax; mov ecx, eax` | as 0x102b6144 |
| 0x1012ca6f | `call _Xlen` |  | a call that does not return; our walk does not reach it. Not looked into |

### The cold piece in `tools/lib/linked.py`

To find the cold piece the tool follows the jumps out of the main piece. In this function it decodes bytes of the jump
tables as code and gets targets that are none: the cold piece came out as 0x73b5 bytes instead of 0x10f0. The linker's map
says where cold code stands, the parts `.text$zy`; with that as a limit the size is right. The change is not in this pull
request. It was tried with this function only, not with the whole tree:

```diff
--- a/tools/lib/linked.py
+++ b/tools/lib/linked.py
@@ -26,4 +26,5 @@
         self.tls = next((lo for lo, _hi, i in self._bounds if self.sections[i][0] == ".tls"), None)
         self.names = {}
+        self.cold_parts = []
         text = open(mapfile, encoding="latin1").read()
         # where each part of a section starts (`0002:000000cf 00000044H .text$zy CODE`): cold code stands in parts of its
@@ -34,4 +35,6 @@
                          for n, o, k in re.findall(r"^ ([0-9a-f]{4}):([0-9a-f]{8}) ([0-9a-f]{8})H \S+ +\S+", text, re.M)
                          if 0 < int(n, 16) <= len(self._bounds)}
+        self.cold_parts = [(self._bounds[int(n, 16) - 1][0] + int(o, 16), self._bounds[int(n, 16) - 1][0] + int(o, 16) + int(k, 16))
+                           for n, o, k in re.findall(r"^ ([0-9a-f]{4}):([0-9a-f]{8}) ([0-9a-f]{8})H \.text\$zy ", text, re.M)]
         for m in re.finditer(r"^ [0-9a-f]{4}:[0-9a-f]{8} {7}(\S+) +([0-9a-f]{8}) (f?)", text, re.M):
             va = int(m.group(2), 16)
@@ -201,4 +204,5 @@
                     if not va <= t < va + len(raw) and t not in im.names:
                         todo.append(t)
+        todo = [t for t in todo if any(p <= t < q for p, q in im.cold_parts)]
         if not todo:
             return 0, 0
@@ -207,4 +211,6 @@
         while todo:
             a = todo.pop()
+            if not any(p <= a < q for p, q in im.cold_parts):
+                continue
             limit = limits.get(a, limit)
             while a not in seen and im._where(a):
```
