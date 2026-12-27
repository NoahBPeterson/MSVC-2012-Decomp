# OptPeeps (0x100aca70): the forced state

The function has 8,555 bytes: 7,013 in the hot piece, 1,542 in the cold one at 0x102aef67. It is not exact, and nothing is
proven. State of `src/optimize/subq_100aca70.cpp` with `lines.txt` forced, built with `/GL` and `/LTCG`:

| blocks with the original's instructions | also its registers and stack slots | bytes |
|---|---|---|
| 473 of 473 | 473 | 8551 of 8,555 |

A block is what stands between two jump targets or jumps of the original. Both flow graphs are walked in step from the
entry, so block order and copied endings do not count. The two block numbers come from two walks, one that ignores
registers and one that uses them to choose between two copies of a block. They can pair a copied ending differently, so
the second number can be the greater one. It does not mean that a block has the registers without the instructions.

## The lines

* `counts`: the profile. The numbers come from counting the original's blocks while it compiled 192 of this repository's
  files (those of them that compile alone) with `/O1`, `/O2`, `/Od` and `/O2 /GL`: 476,568 calls. Chosen, not measured:
  one run more for each of 104 edges of the hot piece that never ran, no runs in the cold piece (the measured flow entered
  it 4 times), 16 runs more through the test of `MaxIntSize` in the shift case (0x100ae2da, never run: with even odds it
  loses its jump), and the two branches of `MaxIntSize` where our code has them without a jump. One measured number was
  lowered by hand: the block at 0x100adc40, which reads the condition's question, has 60 runs less than measured (636 for
  696, taken from the operands that are no question and from the arm where the inner tree is no compare). The allocator
  weighs a block by coarse steps of the hottest count, and with 696 it gives up another register at 0x100adccc. Six numbers of
  `CanSkipConvert` are chosen as well: `c1@93`/`c1@94` are 1 and 0 for the measured 1 and 2, `c1@129`/`c1@130` are 0 and 1
  for 2 and 1, and `c1@45`/`c1@46`, which had no numbers, are 1 and 0. They only decide which side of three rare tests
  (0x100ae0eb, 0x100ae27d, 0x102af562) gets the jump of its own. The two tests of the line with `FoldRelation`
  leave no jump of their own, so nothing was measured for them. `@1473`/`@1474` are 1 and 550, as the jumps around them
  say. `@1481`/`@1482` are 2 and 548; the jumps around them say 4 and 546, but then the second test of `relation` in
  `FoldRelation` counts as mostly taken, and c2 does not share the load in front of 0x100add25 between the two tests. `v@1` and `vflags` are the
  values the two `switch`es with peeled cases saw.
  `bi@N.0=0:0:0` marks a loop that the original tests at its head only (it jumps back to one test).
* `frame`: the original aligns its stack (`and esp, -8`).
* `cse`: the address of the inner type in `CanSkipConvert` is not kept in a register of its own.
* `reg`: 13 lines: a register for one web of a value.
* `prio`: 3 lines: the place of a web in the order of colouring, all of them last: the constant 1, the parameter `parent` and one temporary.
* `tailmerge`: 3 lines: two equal endings are not joined (off) or joined (on).
* `codemotion`: 4 lines: a small join stays where it is (off) or is copied over the jump to it (on).
  The names `t1234` and the numbers `#k` fit this text only. There is no other kind of line.
* `layout`: the block order, by block number. It fits this text only.

A recursive call at the end becomes a jump under a profile only when the call itself has a count (`@ID=n`).

`_FMdiv` and `MakeFloatConst` have bodies here, because the link has to see that they only touch the constant they are
given. Then the constant on the stack is no `/GS` buffer, and the parameters get no protected copies, as in the original.
The body of `_FMdiv` is a stand-in (the real one, src/fmath/real.cpp, writes the result through `_FMput`); that of
`MakeFloatConst` is a short form of the one in src/tuple/leaf_constructors.cpp.

Blocks that differ:

```

```
