# OptPeeps (0x100aca70): the forced state

The function has 8,555 bytes: 7,013 in the hot piece, 1,542 in the cold one at 0x102aef67. It is not exact, and nothing is
proven. State of `src/optimize/subq_100aca70.cpp` with `lines.txt` forced, built with `/GL` and `/LTCG`:

| blocks with the original's instructions | also its registers and stack slots | bytes |
|---|---|---|
| 423 of 473 | 390 | 8454 of 8,555 |

A block is what stands between two jump targets or jumps of the original. Both flow graphs are walked in step from the
entry, so block order and copied endings do not count.

## The lines

* `counts`: the profile. The numbers come from counting the original's blocks while it compiled 192 of this repository's
  files (those of them that compile alone) with `/O1`, `/O2`, `/Od` and `/O2 /GL`: 476,568 calls. Chosen, not measured:
  one run more for each of 104 edges of the hot piece that never ran, no runs in the cold piece (the measured flow entered
  it 4 times), 16 runs more through the test of `MaxIntSize` in the shift case (0x100ae2da, never run: with even odds it
  loses its jump), and the two branches of `MaxIntSize` where our code has them without a jump. `v@1` and `vflags` are the
  values the two `switch`es with peeled cases saw.
* `frame`: the original aligns its stack (`and esp, -8`).
* `cse`: the address of the inner type in `CanSkipConvert` is not kept in a register of its own.
* `prio`, `reg`: 14 lines that put values into the original's registers. The names `t1234` and the numbers `#k` fit this
  text only.
* `layout`: the block order, by block number. It fits this text only.

A recursive call at the end becomes a jump under a profile only when the call itself has a count (`@ID=n`). In the
original `parent` stays one value with the copy that `/GS` makes of it; ours does so only with the two `__assume(t != 0)`
before a recursive call. What the original has there is not known.

Blocks that differ:

```
100aca70 100aca8d 100acaf0 100acb93 100acba7 100acbb6 100accdc 100ad019 100ad03c 100ad0bb 100ad272 100ad2ef
100ad2f5 100ad3b6 100ad48f 100ad596 100ad5ba 100ad9ff 100ada2a 100ada57 100ada61 100ada79 100adac6 100adc40
100adc5e 100adcbb 100add22 100add27 100add30 100addc0 100ade45 100adfb4 100adfd5 100adff4 100ae054 100ae095
100ae0a0 100ae0f6 100ae1a8 100ae1c6 100ae1e2 100ae3aa 100ae400 100ae42e 100ae45d 102af261 102af285 102af475
102af4f7 102af506
```
