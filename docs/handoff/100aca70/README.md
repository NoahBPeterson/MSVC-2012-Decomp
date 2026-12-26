# OptPeeps (0x100aca70): the forced state

The function has 8,555 bytes: 7,013 in the hot piece, 1,542 in the cold one at 0x102aef67. It is not exact, and nothing is
proven. State of `src/optimize/subq_100aca70.cpp` with `lines.txt` forced, built with `/GL` and `/LTCG`:

| blocks with the original's instructions | also its registers and stack slots | bytes |
|---|---|---|
| 373 of 473 | 332 | 8468 of 8,555 |

A block is what stands between two jump targets or jumps of the original. Both flow graphs are walked in step from the
entry, so block order and copied endings do not count.

## The lines

* `counts`: the profile. The numbers come from counting the original's blocks while it compiled 192 of this repository's
  files (those of them that compile alone) with `/O1`, `/O2`, `/Od` and `/O2 /GL`: 476,568 calls. Chosen, not measured:
  one run more for each of 104 edges of the hot piece that never ran, no runs in the cold piece (the measured flow entered
  it 4 times), and the two branches of `MaxIntSize`, whose test has no jump in the original.
* `frame`: the original aligns its stack (`and esp, -8`).
* `prio`: the constant 1 of the kind tests gets its register last, so that it is loaded again each time, as in the original.
* `layout`: the block order, by block number. It fits this text only.

A recursive call at the end becomes a jump under a profile only when the call itself has a count (`@ID=n`). One line,
`switch@L17`, is refused.

Blocks that differ:

```
100aca70 100aca8d 100acaf0 100acb93 100acba7 100acbb6 100accdc 100acd04 100acd2b 100acd38 100acd43 100acd4c
100acd9f 100acee8 100acf31 100ad019 100ad034 100ad03c 100ad0bb 100ad175 100ad272 100ad2ef 100ad2f5 100ad34c
100ad35f 100ad3b6 100ad456 100ad48f 100ad56a 100ad57a 100ad640 100ad692 100ad6a0 100ad6ad 100ad750 100ad763
100ad782 100ad79a 100ad7a2 100ad7b5 100ad973 100ad9ff 100ada2a 100ada57 100ada61 100ada79 100adac6 100adb6f
100adb9a 100adc40 100adc5e 100adcbb 100add12 100add22 100add27 100add30 100add57 100add6a 100addc0 100ade45
100adfb4 100adfd5 100adff4 100ae02f 100ae038 100ae054 100ae095 100ae0a0 100ae0bd 100ae0db 100ae0f6 100ae17d
100ae1a8 100ae1c6 100ae1e2 100ae243 100ae259 100ae2a3 100ae2e0 100ae2e5 100ae2f6 100ae3aa 100ae400 100ae42e
100ae453 100ae45d 102af055 102af084 102af261 102af285 102af294 102af350 102af3d7 102af3e2 102af46a 102af475
102af47b 102af489 102af4f7 102af506
```
