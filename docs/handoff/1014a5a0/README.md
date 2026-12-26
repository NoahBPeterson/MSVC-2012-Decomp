# RdrFunction (0x1014a5a0): state of the work

Source: `src/reader/subq_1014a5a0.cpp`. It began as chaosen3's text (#932). `lines.txt` beside this file holds the c2force
lines of the best build so far: a guessed profile, the 8-aligned frame and the registers found up to now.

| 2026-12-26 16:20 | |
|---|---|
| size of the original | 9,827 bytes: 8,341 hot, 1,486 cold; 413 branches |
| blocks with the original's instructions, registers and stack slots left out | 490 of 599 |
| the same with the original's registers | 430 |
| the same with the original's stack slots | 306 |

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
* When both tests of `a == 6 || a == 7` are rare, they come out in the reverse of the source's order.
* Where the original falls through forwards into a branch's other arm, that arm was the likelier one in Microsoft's training,
  whatever our own count says. Ten of 349 branches contradicted our count: the tuple pools were mostly empty there, and
  mostly filled in our run. Only with an empty pool on the way straight on does c2 know the pointer to be 0, and make the
  size with `lea edx, [ebx + 50h]`.
* Editing the source renumbers the counters: pair the blocks again, twice, before judging the edit.

* Where the inflow of a test is 0, c2 does not weigh it. Two arms that never ran in our count got a small one (`@454`,
  `@1434`): the training must have come there, because the order of the tests for 6 and 7 behind them is the reversed one.

## What the original knew of its callees

The link sees the callees. Four things in the original follow from that:

* `MscHoistIntrinTuple` and `MdmHoistIntrinsicCalls` change nothing, so `call->dst` is kept over the call. Their bodies stand
  in the file for that reason; the body of `Tuple::GetListTail` brings one more block.
* `MakeIntrinsic` and `MakeTmpIntrinsic` never use their first argument, and `fix_function_popstate_early_ivmbarg` never uses
  its third: three `conv ... dead=` lines.
* `Tuple::MakeTmpIntrinsic` never reads its sixth argument either: `dead=0,5`.
* `IsReadDeterministic` holds the whole body of `FESYMMAP::GetEntry(symbol, false, false)`. A loop written by hand loses the
  second test of the entry (0x1014b01b).

## What is left

1. Registers. The long-lived ones are placed: `call` in `ebx`, `type` in `edi`, `stack` in `esi` first and in `edi` from
   0x1014a9e2 on, the call's kind at 0x1014aadb in `esi`. The constant 1 is one value for the whole function, `t7693`, which c2
   places piece by piece: `reg F t7693#4 esi` is its fourth pick, not its fourth place, so a line changes which place the next
   pick gets. It comes before `state` in c2's order (`prio F t7693 292`: a place, not a weight), which leaves `state` on the
   stack as in the original. None of its pieces may be spilled: then c2 loads the 1 from memory instead of making it anew.
   `recalcload F t7693@42e off` keeps `edx` = 1 through the two loops from 0x1014a914 on. Many differences in instructions follow from registers: a first instruction that both arms share is moved up
   only when both use the same register (0x1014be35), and `cmp byte [m], imm` becomes a load and a compare when `al` is
   free (0x1014c08e).
2. Stack slots.
3. The order of the blocks. A `layout` line with the original's order is accepted (675 blocks) and gave 8,301 of 8,341 bytes in
   the main piece and 1,483 of 1,486 in the cold one when it was tried at 458 blocks. It is not in `lines.txt` yet, because
   its numbers change with every other line.
