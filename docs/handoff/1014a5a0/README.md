# RdrFunction (0x1014a5a0): state of the work

Source: `src/reader/subq_1014a5a0.cpp`. It began as chaosen3's text (#932); NoahBPeterson took it to 593 of 600 blocks (#947).
RedWatchWanderer holds it since 2026-12-27 and goes on from there. `lines.txt` beside this file holds the c2force lines of the best build so far.

| 2026-12-27 02:30 UTC | state of #947 | now |
|---|---|---|
| size (the original: 9,827 bytes, 8,341 hot, 1,486 cold; 413 branches) | 9,925 | 9,859 |
| blocks with the original's instructions, registers and stack slots left out | 628 of 638 | 635 of 638 |
| the same with the original's registers and stack slots | 604 | 636 |

These figures are of another measure than the ones before (593 / 579 / 514 of 600 for the state of #947): it cuts the blocks finer. The
two have not been compared block by block, and the two rows of the table are counted separately, so the second can be the higher one. The blocks left differ in a name only, or are paired wrongly by the measure (0x1014a609), read by hand.
A measure that pairs blocks by their contents does not see a branch that leads to the wrong place; those are listed under "What is left".

Build it with the lines (from c2scope):

    uv run tools/prove_layout.py --repo REPO 0x1014a5a0 --force ...    # or c2force.py --directives lines.txt

## How the profile was made

* The original's own blocks were counted by running the real compiler over 22 source files, `/O1` and `/O2`: 22,873 calls of
  this function. Blocks that never ran get 0, which moves them to the cold piece.
* All counts are multiplied by 100. Otherwise small ones round to 0 in helpers that are inlined, and the code goes cold.
* A branch has four counters: `@N`/`@N+1` for the test, `@N+2`/`@N+3` for the test at the bottom of a rotated loop.
* `@0` is the function's entry. A line that sets it switches the whole profile off, without a message.
* A branch of ours that has no partner in the original gets lopsided counts (990 to 10), not 0 to 0.
* The two switches with a peeled first case: `v@1` and `v@3` with `vflags` 2. `switch@L..` needs the label number of the
  current source, so it changes when the source does. `v@2` switches the profile off; `v@4` adds a range check.
* Where the original falls through forwards into a branch's other arm, that arm was the likelier one in Microsoft's training,
  whatever our own count says. Ten of 349 branches contradicted our count: the tuple pools were mostly empty there, and
  mostly filled in our run. Only with an empty pool on the way straight on does c2 know the pointer to be 0, and make the
  size with `lea edx, [ebx + 50h]`.
* Editing the source renumbers the counters: pair the blocks again, twice, before judging the edit.

* Where the inflow of a test is 0, c2 does not weigh it. Two arms that never ran in our count got a small one (`@454`,
  `@1434`): the training must have come there, because the order of the tests for 6 and 7 behind them is the reversed one.

* A test for 6 or 7 with a second test for 7 behind it (0x1014c3e3, 0x1014c475): the original keeps both tests for 7. That came with the
  source order 6, 7 (`IsStructOrVector`) and counts that make 6 the likelier one. With 7 first, c2 leads the first test for 7 past the
  second one, whatever the counts or the branch status say. The plain tests (`IsBlock`) need the order 7, 6: with 6 first two of them
  (0x1014a772, 0x102b512d) turn round.
* `callee` read again at 0x1014a762 although `edx` still holds it: this was a count. The `switch` on the metadata kind is small, so c2 keeps
  its counts in a value table: `v@2=2:N,4:N,1:N` (by the order of the cases, 1 = default), not `switch@`. Without it the path through
  0x1014c415 counts as never run, and the piece of `callee` in `edx` goes on over 0x1014a762 (`NColBestCoverage`: a block without a use
  is left out when entries from outside have run).
* 39 of 165 lines were taken out again because they had come to do harm; `t7580` first and in `eax` is new.

* The loop that looks for a list's end (`LinkListAfter`) tests only at its head in the original (0x1014c586, 0x1014c5f9, 0x102b54c2):
  `bi@9.0=0:0:0` in its three `counts` lines. Five blocks came right with it.

How blocks are paired and compared, and in which order to work: `docs/codegen.md`, "A large function, block by block".

## What the original knew of its callees

The link sees the callees. Four things in the original follow from that:

* `MscHoistIntrinTuple` and `MdmHoistIntrinsicCalls` change nothing, so `call->dst` is kept over the call. Their bodies stand
  in the file for that reason; the body of `Tuple::GetListTail` brings one more block.
* `MakeIntrinsic` and `MakeTmpIntrinsic` never use their first argument, and `fix_function_popstate_early_ivmbarg` never uses
  its third: three `conv ... dead=` lines.
* `RdrHoistMbAssign` does not change `*stack`: the original goes on with the old value after 0x102b54ee. Its body stands in
  the file. c2 only sees it when the functions called in there are `noalias` too.
* `RdrAddCvts` may keep the address it gets. One variable, `right`, serves all three places: the two merges before the
  call (`RdrTopStackMerge`) and the argument loop (`MergeTop`). It is read from the stack again after a call.
* `Tuple::MakeTmpIntrinsic` never reads its sixth argument either: `dead=0,5`.
* `IsReadDeterministic` holds the whole body of `FESYMMAP::GetEntry(symbol, false, false)`. A loop written by hand loses the
  second test of the entry (0x1014b01b).

## What is left

* Only the order of the blocks: every block has the original's instructions, registers and stack slots, and every branch leads to the right
  one. No `layout` line yet, and nothing is proved.

0x1014a711, 0x1014c45e and 102b5256 count as different in our measure, but only a name is written in another way there.

New on 2026-12-27:

* The entry (0x1014a5a0): the declarations stand in the order `object`, `isVoid`, `calleeChecked`. `calleeChecked` gets its 0 in `eax`, and
  every `mov [m], 0` behind it becomes `mov [m], eax`.
* The constructor arm (0x1014b168): the pointer type is read through a local, `reader`; `prio .. last` for one temporary.
* The virtual-call arm (0x1014ba82): `prio .. last` for `tableType` and `objectType` in place of two `spill` lines. A `spill` makes c2 take a
  register from another value by force; placed last, the two find none and go to the stack.
* The size of a copied block (0x1014be56, `mov eax, esi` .. `push eax`): the size is read as a 12-bit `unsigned short` field of the type
  (`ShortSize`, in the test and in the argument). Its conversion to the parameter's `long` is the `mov`. A mask (`bits & 0xfff`), whatever
  its type, gives `push esi`, `movzx` or `movsx`; about 80 spellings were tried.
* `HasPendingCopy` (0x1014c53c, 0x1014c567, 0x102b50f5): `KindOf(t) == KIND_INTRINSIC` in place of `t->kind`. The kind then has a register of its own in
  the block of the test, the flag's piece in `eax` stops inside that block, `NColRangesCover` answers 0 where it answered 1 (measured), and
  `found` takes `esi` from `stack`. No line is needed for it. The helper's own counters move: `@9` to `@13`, `@17` to `@21`, `@21` to `@25`.
* `SkipToMustRunPost` (0x1014c2a0): a leaf of kind 0 goes straight to the next one, it does not reach the test for 6. The source had that wrong
  before, and a comparison of block contents does not show it.
* Where the branches lead: four led to another place than in the original. For 0x1014b625, 0x102b54e3 and 0x1014c4ce c2 copied a short shared tail
  over the jump to it (`FgCodeMotion`: up to 20 bytes); three `codemotion .. off` lines keep the jump, as in the original.
  0x1014c301 was the text: the loop over the post list leaves with `post` known to be 0, and the original does not test it again there,
  but does on the other ways. A copy of `post` with an assertion behind it gives just that; a `_ReadWriteBarrier` kept the test on every way.
  The original's stack slot of `post` then comes by itself.
* The loop at the end of `AppendSrc` (three copies: 0x1014b361, 0x1014be00, 0x1014bf50) tests only at its head, as the one in `LinkListAfter`
  does: `bi@113.0=0:0:0` in its two `counts` lines. A comparison of the blocks does not show this, the size does (22 bytes).
* Stack slots: one `corder` pair (two values with 15 uses each, a tie) and two `slot` lines. The long `corder` line was refused as a whole.
* 18 `reg`, `prio` and `spill` lines had no effect any more and are gone.

## The lines, by kind

`lines.txt`: 88 `counts`, 14 `prio`, 13 `reg`, 4 `conv`, 3 `codemotion`, 2 `slot`, 1 `corder`, 1 `frame`; no `spill`, no `layout`.
Of the counts these are known to be chosen, not measured: `@369`/`@370` (a call that returns nothing: 1%, measured 25.7%) and the small inflow at `@454` and
`@1434`, both explained in this file; and those of `HasPendingCopy`'s loop. The others were taken over from #947 and not measured again here.

Earlier, 2026-12-26 20:12 CST:

* Nearly all guessed counts (99:1) are replaced by measured ones. They did harm in one place above all: the *outer* test of an inlined
  helper. In `if (IsKind(x, 6))` the test inside `IsKind` has one pair and the `if` around the call has its own (`HasDefinition@5` false,
  `@6` true); with 99:1 there, everything behind it counts as 1%.
* One count is still not the measured one: `@369`/`@370`, how often a call returns nothing. We measured 25.7%. At 12.5% and above, 8 blocks
  break (1014a5eb 1014a73a 1014b4fe 1014bcf6 1014bea6 1014c0e8 1014c4df 102b50ca), and at 6% 1014bfe9 and 1014c134; so `lines.txt` has 1%.
  Microsoft's training may well have had fewer such calls than our files.
* With the measured counts, `leaf` of the second operand (`AppendSrc`, 0x1014ac24 to 0x1014ae12) gets its register before `state` and takes
  `edi`. The original places `state` first: `prio F _leaf$1#2 310` (308 to 310 work, 306 and 312 do not).
* A `prio` line with a number is an absolute place in c2's queue. One value more or less in the function moves all of them. The sign of it:
  1014c258 1014c260 1014c271 1014c284 1014c2d9 1014c2e2 102b5454 break together. Then move `_sym$1#5` (425 to 430 now) and `_t$1#5` (above it).
* `HasCopiedArgument` reads the kind before the constant 1 (0x1014b096): `IsKindRead` and `IsDefined` in the source. `reg F _node$1#1 eax`
  mends 0x1014afd6.

Found on the evening of 2026-12-26, by printing every step of the register allocator (who gets a register, who loses it, where a
value is loaded again):

* A `spill` line can do harm. It takes c2's pick away, and c2 then looks for a register by force and takes one from another value,
  even while others are free. `spill F _helper$1` cost `stack` its `edi` at 0x1014aab4; `reg F _helper$1#1 ecx` in front of it
  gives the original's code. `spill F _size$1#2` took away the very `esi` that the original has at 0x1014c066; it is gone.
* A branch that the original never takes needs a real 0, not the 99:1 that a guess usually gets. The one percent went to
  `tail = 0` in `TailBeforeAuxiliaries`; so the value behind it (`after`) was entered from outside, was left out of the block at
  0x1014b32f, and had to be read from the stack again. With 0, the read is gone and 40 more blocks have the original's stack slots.
* The same 1% had hidden a wrong order in the source: c2 turns two tests round when the block behind them has run. `IsAuxiliary` asks
  for `KIND_PAS` first, as `AppendSrc` does, and nothing is turned round (0x1014ab98, 0x1014adab, 0x1014add5, 0x1014b307, 0x1014b60d,
  0x102b5176).
* `size = state->blockSize = node->size` with `state` taken first: the thread's block is then read before `node` (0x1014c066).
* The helper that skips the post list takes `post` by reference (`SkipToMustRunPost`). By value it is a variable of its own,
  which is stored too late (0x1014ae2b, 0x1014ae2f, 0x1014c246).

Next to look at, with what is known:

* A read of a global switch moves in front of a store when the member is read directly; read through the class's operator
  it stays (0x1014b143, 0x1014bd5b, 0x1014c015). Two places are written so. Written so everywhere, c2 drops the profile: each call of
  the operator takes four counters, and the numbers behind it shift. Not tried again since.


1. Registers. The long-lived ones are placed: `call` in `ebx`, `type` in `edi`, `stack` in `esi` first and in `edi` from
   0x1014a9e2 on, the call's kind at 0x1014aadb in `esi`. The constant 1 is one value for the whole function, `t7695`, which c2 places
   piece by piece: `reg F t7695#4 edx` is its fourth pick, not its fourth place, so a line changes which place the next pick
   gets. The numbers of the temporaries move with every edit of the source.
   When no register is free for a short stretch, c2 takes one from the value whose gap is cheapest: a value that is stored
   already costs nothing. So one wrong spill leads to others. `type` lost `edi` at 0x1014c066 only because the two other types
   of the virtual call had taken it before (`spill F _tableType$1`, `spill F _objectType$1`).
   Many differences in instructions follow from registers: a first instruction that both arms share is moved up
   only when both use the same register (0x1014be35), and `cmp byte [m], imm` becomes a load and a compare when `al` is
   free (0x1014c08e).
   A `prio` line counts in another way than a `reg` or `spill` line: `prio F VAR#k N` moves the k-th entry of `VAR` in the order
   in which c2 places the values, `reg F VAR#k` its k-th pick of a register. A pick that a `spill` line takes away counts too.
   The loop over the post list (0x1014c246 to 0x1014c307) came right by order alone: the counter `pass` and `leafKind` first,
   `sym` before `kind`, `leaf` before the tuple pointer `t`.
   Open in the instructions: `leaf = right` in the argument loop is read one block early (0x1014ad29, 0x1014b37f; not the counts,
   not a shared value or a code move that can be switched off).
2. Stack slots: done, see above.
3. The order of the blocks. A `layout` line with the original's order is accepted (675 blocks) and gave 8,301 of 8,341 bytes in
   the main piece and 1,483 of 1,486 in the cold one when it was tried at 458 blocks. It is not in `lines.txt` yet, because
   its numbers change with every other line.
