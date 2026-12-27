# What counts as done, and why

## How the original was built

* 194 of the DLL's objects carry product id 0xd8 in its Rich header. Linking with this compiler's `/LTCG` gives 0xd3
  for whole-program C++; 0xd8 is, by the published list of these ids, C++ optimised with a profile (tool build 50929).
* The rarely run blocks of 2,064 functions are in one separate area at the end of `.text` (0x10255e60 and up). The
  functions that own such blocks all lie below 0x101b4560. Above that address there is not one. So the linker put the
  functions that ran while the compiler was being profiled first, and the ones that never ran after them.

Leaving out library templates (1,251 more functions) and imported code, that gives three kinds:

| kind | functions | bytes |
|---|---|---|
| never run while profiled | 2,370 (32%) | 546,226 (24%) |
| run, in one piece | 3,182 (43%) | 386,548 (17%) |
| run, rare blocks moved away ("split") | 1,903 (26%) | 1,303,952 (58%) |

## Measured

1. **C written for the 2005 compiler**, compiled with the 2012 one (`/O1 /Oy- /arch:IA32`) and compared by name. 3,275
   functions could be compared. 53 were byte-exact as they stood and 20 more differed only in the placement of blocks:

   | kind | exact | layout only |
   |---|---|---|
   | never run | 34 | 0 |
   | run, in one piece | 19 | 19 |
   | split | 0 | 1 |

   Most of the rest differ because the source changed in seven years, so this says little about the limit. It says a lot
   about the *kind* of difference: where the code is right, a function that never ran comes out exact.
   An equivalence prover confirmed 16 of the 19 layout functions it was given (it could not decide the other three, and
   refuted none), and proved 32 others equivalent that differ in registers or instruction choice.
2. **Library templates** (`std::vector` and so on), whose source is in the compiler's headers. A first attempt with a
   guessed allocator, on the 903 that compiled: never run 153 exact and 5 layout of 493; run in one piece 85 exact and
   31 layout of 315; split 0 exact and 5 layout of 95. Whole-program linking (`// build: ltcg`) gave more than plain
   compiling. The misses that were looked at came from inlining decisions, arguments the whole-program compiler dropped,
   and details of the guessed allocator.
3. **Sixteen small functions written by hand** from the disassembly, none with a namesake in the 2005 or 2008 compiler:
   6 were exact on the first or second attempt, 5 layout, and 5 still differ.
4. **The compiler version is not the problem.** The first release (17.00.50727) and Update 5 (17.00.61030) lie on both
   sides of the build that made the DLL (50929). They give the same results on the 3,275 functions but for one.

For functions that ran and stayed in one piece, the chance that right code is also byte-exact falls quickly with size:
about 9 in 10 up to 32 bytes, 1 in 2 up to 64, 1 in 8 up to 128 (2 of 17), and none seen above.

## What can be byte-exact without the profile

Put together: at most about **47% of the functions and 26% of the bytes**. That takes every function that never ran as
reachable and scales the others by the figures above. It is a ceiling, estimated from small samples; nobody has shown
that large functions reach it. The split functions, over half of the code, cannot be byte-exact with an ordinary build.

## One function in assembly

A match has to be C or C++. `StackExtendingFilter` (0x10224120, `src/util_watson/stack_filter_b271.cpp`) is the only function
that is written in assembly as a whole. @NoahBPeterson decided so on 2026-12-25, for these reasons:

* **What it does cannot be said in C++.** When the compiler has run out of stack, the function allocates 512 KB, sets `esp` to
  its end (`lea esp, [eax - 16]`), calls the exception filter there and sets `esp` back. C++ has no way to set `esp` to an
  address of one's choice. `_alloca` only moves it down from where it is, touches every page on the way, and needs `ebp`.
* **There is no intrinsic for it.** `c2.dll` knows one that sets a register (`IV_SETREG`), but neither front end for x86
  (`c1.dll`, `c1xx.dll`) contains a name for it.
* **It ends in `jmp ecx`,** with its own arguments still on the stack. In all six C++ forms that were tried, with and without a
  frame pointer, c2 made a call and a return there. The closest had 65% of the original's instructions.
* **As assembly it is byte-exact, and was at the first attempt.** So the original was most likely written that way too, and
  assembly is the faithful source here, not a way round a hard function.

The exception is for this function alone, and `tools/ci/source_check.py` holds it to that: this name, in this file, one `__asm`
block, no `_emit`. Being hard to match is no reason for another one. The bar is an original that does something C++ cannot say,
shown as above, and a maintainer decides. (`IsStdoutConsole` and `IsStderrConsole` have one instruction each, a memory barrier:
AGENTS.md, *Rules*.)

## The rule

**exact** and **forced** count. **layout** is recorded and shown next to them, as not proven.

A layout function counts once it is **proven by forcing**: the same source is compiled with the original's block placement
forced at the point where the compiler decides it, and the result has to be byte-exact. That shows two things the layout
check alone does not: the compiler really can produce the original from this source, and block placement is the only thing
that stood in the way. Such a function is shown as a kind of its own, never as plain `exact`, and the forced choices are
kept with the source so that anybody can repeat it. The tool is
`tools/prove_layout.py` in c2scope (AGENTS.md, *Forcing*), and the marker is `forced` with the block order. The first nine
were proven on 2026-12-17: 9 of the 10 layout functions of that day.

A pull request may still add layout functions: they are the candidates for the proof.

A function whose original keeps rare blocks in the cold area is compared piece by piece: the compiled function's
`.text$zy` section (what c2 makes of blocks after a `/` in a forced `layout` line) against the original's cold piece, with
every jump between the two checked. First seen working on 2026-12-17 (`MscGetDstPasIndex`, which also needs a register
forced, so it stays `open` under the rule below).

`layout` is strict, and a program decides it (`layout()` in `tools/lib/compare.py`). It walks both versions from the
entry together. At every step the two instructions must be the same bytes: same registers, same stack slots, same
constants, same order, and the same thing referred to. At every branch both must go on to the same places. Only this may
differ:

* the order in which blocks stand, and the jumps that order needs;
* which way round a condition is tested (`je` over the block or `jne` to it), and long or short jump forms;
* whether two identical block endings share one copy;
* padding in front of a loop.

Two functions that pass do the same thing on every input, because they run the same instructions in the same order. So
this needs no judgement and no prover.

**Other forced choices count too** (decided 2026-12-17). The profile also steers registers, spills and instruction
order, through the weights the register allocator and the scheduler give to blocks. A function that is byte-exact with
the block order and other c2force lines forced is `forced`, and its marker keeps every line:
`// @ 0x10153c20 forced 0,3,1,5,7,2/4,6; reg * ecx`. Why that is sound: the forced build is the original, byte for byte,
so it behaves as the original does; and each of these lines only picks among choices c2 makes itself among equivalent
code (which free register, which block order, spill or not, which of two independent instructions first, inline or
not, share a value or not), with c2's own checks still in force. So the stock compiler's code for the same source does the
same as the forced build, which is to say the source is right. One kind changes what code does and never counts: `fpreg`
(an x87 value kept on the stack or stored has another precision). `counts` and `conv` count since 2026-12-20 (below). `tools/lib/markers.py` lists the kinds that count, `swap`
among them (which of the two operands of a commutative operation c2 takes first). The evidence that each kind keeps behaviour is
c2scope's tests, which run both versions and compare what they print; it is a test, not a proof.

**The stack padding counts** (decided 2026-12-19). `frame align pad` gives a function the 4 unused bytes with which the
original keeps the stack 8-aligned (`docs/codegen.md`, *The frame*). The whole-program link decides it from the callers,
so no source of the function shows it. It adds stack space that nothing reads or writes; what the function does and what
its callers see stay the same. The other form, `frame align on` (`and esp, -8`), counts too (decided 2026-12-20, below).

**Saving the registers at the entry counts** (decided 2026-12-20). c2 may save a callee-saved register late, after an
early return, instead of at the entry ("shrink-wrapping"). `shrinkwrap off` switches that off for one function. Saving at
the entry is always correct, and c2 does it itself, for one in every function whose stack it keeps 8-aligned; what the
function does and what its callers see stay the same. Such a proof shows that the source is right, not why the original
was built this way: where the original has no padding, the reason is not known. So `frame align pad` is tried first, and
`shrinkwrap off` is for functions it does not make byte-exact. Only this whole line counts; `shrinkwrap REG entry`, which
moves one register, does not.

**What the whole program decided counts** (decided 2026-12-20). The original was built with a recorded profile and
linked as one program. Three things come from that and from nothing in the function's own source, so one file compiled
alone cannot show them:

* `counts`: how often each branch went each way. We do not have the original's profile; a `counts` line is a guessed one
  (found by search, or by `fill` from an instrumented build), and it steers the same choices the real one did: block
  order, the hot and cold parts, which values get registers. Counts change no result of the code, only where it is
  placed and what is kept where.
* `frame align on`: the stack 8-aligned with `and esp, -8`, which the link decides from the call graph, as it does the
  padding of `frame align pad`. Nothing the function reads or writes changes.
* `frame align pad+callee` and `frame align pad-callee` set or clear the linker's mark that a callee relies on
  the caller's stack alignment. With the mark, c2 can pop arguments after each call. Without it, c2 can keep the
  frame size unchanged when the function has no 8-byte data.
* `frame align pad+untrained` (2026-12-24) puts the 4 bytes below the locals instead of above them. c2 does that itself in a
  function with 8-byte locals that the profile never saw run, so it is only for functions with `n` under `trained` in
  `data/functions.csv`.
* `conv`: the calling convention the link gives a callee whose callers it all knows (an argument nobody reads left out,
  float arguments in xmm registers). The callers and the callee change together, as they did in the original; the
  source of both stays the same. With `conv CALLEE align`, the caller keeps the stack 8-aligned at each call to
  `CALLEE`. This can give `push ecx` and `pop ecx` around a call in another call's arguments. With `conv FUNC params`
  (2026-12-24), a function whose callers keep the stack 8-aligned gets its 8-byte parameters behind the others, as c2
  orders them in such a link; the calls to it in the same file change with it.

`recalc` and `recalcload` (whether a spilled value is computed again at each use or kept in a register) and lines on
constants (`reg k0x54d ebx`, `spill k0`) count as the register lines do: they choose between versions of the code that
do the same thing.

Such a marker shows that the source is right given the program around it; it does not show the profile or the call
graph were the original's. The lines go into the marker as they are (`forced 0,2,1; counts L12#1=1/0 L30#2=0/1;
frame align on`).

**From exact to forced, for a callee's real name** (decided 2026-12-27). Some functions leave out an argument that the
callee never reads, which only the whole-program link does. A few of them were `exact` because the callee was declared
under a name with its address and without that parameter. With the callee's public name the plain build passes the
argument, and `conv CALLEE dead=N` leaves it out again. That says more about the original than the invented name did, so
a maintainer may let such a function go from `exact` to `forced` (label `cleanup-approved`); the gate allows it only when
the marker has no other lines, and the proof is run as for every forced function.

**The forced build decides, not the plain one** (decided 2026-12-20). A marker that gives only a block order used to need
a plain build that is `layout`. The order can also change an instruction: c2 leaves out a second `xor eax, eax` when its
block is reached by falling through from the `test eax, eax` / `je` that showed `eax` to be zero, and keeps it when the
original's order puts a jump there. `WGFindLoop` (0x10199320) is 2 bytes short as compiled and byte-exact with
`layout:0,3,1,2,4,5`. So a block order is judged as the other lines are: the build with the marker's lines forced has to be
byte-exact. The plain build no longer shows when such a function breaks, so the pull-request check also proves again
every forced function of a source file that the pull request changes, and all of them when it changes a header.

What is judgement here and not measurement: that the share of exact functions does not depend on who wrote the source;
that block placement is most of what the profile changed for small functions and inlining most of it for large ones.
