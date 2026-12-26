# OptPeeps (0x100aca70): the forced state

The function has 8,555 bytes: 7,013 in the hot piece, 1,542 in the cold one at 0x102aef67. It is not exact, and nothing is
proven. State of `src/optimize/subq_100aca70.cpp` with `lines.txt` forced, built with `/GL` and `/LTCG`:

| blocks with the original's instructions | also its registers and stack slots | bytes |
|---|---|---|
| 457 of 473 | 456 | 8596 of 8,555 |

A block is what stands between two jump targets or jumps of the original. Both flow graphs are walked in step from the
entry, so block order and copied endings do not count.

## The lines

* `counts`: the profile. The numbers come from counting the original's blocks while it compiled 192 of this repository's
  files (those of them that compile alone) with `/O1`, `/O2`, `/Od` and `/O2 /GL`: 476,568 calls. Chosen, not measured:
  one run more for each of 104 edges of the hot piece that never ran, no runs in the cold piece (the measured flow entered
  it 4 times), 16 runs more through the test of `MaxIntSize` in the shift case (0x100ae2da, never run: with even odds it
  loses its jump), and the two branches of `MaxIntSize` where our code has them without a jump. `v@1` and `vflags` are the
  values the two `switch`es with peeled cases saw.
  `bi@N.0=0:0:0` marks a loop that the original tests at its head only (it jumps back to one test).
* `frame`: the original aligns its stack (`and esp, -8`).
* `cse`: the address of the inner type in `CanSkipConvert` is not kept in a register of its own.
* `prio`, `reg`: 15 lines that put values into the original's registers. The names `t1234` and the numbers `#k` fit this
  text only.
* `layout`: the block order, by block number. It fits this text only.

A recursive call at the end becomes a jump under a profile only when the call itself has a count (`@ID=n`).

`_FMdiv` and `MakeFloatConst` have bodies here, because the link has to see that they only touch the constant they are
given. Then the constant on the stack is no `/GS` buffer, and the parameters get no protected copies, as in the original.
The body of `_FMdiv` is a stand-in (the real one, src/fmath/real.cpp, writes the result through `_FMput`); that of
`MakeFloatConst` is a short form of the one in src/tuple/leaf_constructors.cpp.

Blocks that differ:

```
100acb93 100accdc 100ad272 100ad3b6 100ad9ff 100ada2a 100adc40 100adcbb 100add1f 100add22 100adfb4 100adfd5
100ae0ca 100ae42e 100ae45d 102af384
```
