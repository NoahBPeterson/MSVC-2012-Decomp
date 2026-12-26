# RdrFunction (0x1014a5a0): state of the work

Source: `src/reader/subq_1014a5a0.cpp`. It began as chaosen3's text (#932). `lines.txt` beside this file holds the c2force
lines of the best build so far: a guessed profile and the 8-aligned frame.

| 2026-12-26 15:20 | |
|---|---|
| size of the original | 9,827 bytes: 8,341 hot, 1,486 cold; 413 branches |
| blocks with the original's instructions, registers and stack slots left out | 400 of 594 |
| the same with the original's registers | 222 |
| the same with the original's stack slots | 181 |
| blocks that differ in more than registers, moves and constants 0 and 1 | 64 |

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
* Editing the source renumbers the counters: pair the blocks again, twice, before judging the edit.

## What is left

1. The constant 1 stays in `esi` through most of the original; ours loads it each time. Probably `reg k0x1 esi`.
2. The store to the call's `+0x3c` (0x1014aadb, b91d, bca7) is later, or in the arms, in the original.
3. `State()->func->symtab` is evaluated in each arm (0x1014be35, be56, 102b5037); ours evaluates it before the branch.
4. `kind` tests at 0x1014af3c, af47, c08e: the original loads the byte into a register and loads it again for the next test.
5. 0x1014b01b: the original tests the found map entry again after the loop, and ours does not.
6. 0x1014b48b/b499/bd9a: `field_43_0 = 0` is in the other arm.
7. Order of the tests for 6 and 7: 0x1014c3e3, c3f8, 102b512d; for 10 and 11: 102b5176.
8. After that registers, stack slots, and the order of the blocks (about 24 are on the wrong side of the hot/cold split).
