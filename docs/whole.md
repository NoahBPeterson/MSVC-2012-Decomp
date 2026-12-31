# The whole program

`python3 tools/whole.py` links all of `c2.dll` from our functions and compares it with the original:

```sh
python3 tools/whole.py --collect 4     # build what is new or changed, 4 processes at a time, then link and compare
python3 tools/whole.py                 # only link and compare (10 seconds)
python3 tools/whole.py --rest          # which data no source defines yet, and which is defined wrongly
python3 tools/whole.py --stamp         # also compare the whole file, with the original's build stamps put in
```

The first run fetches three runtime libraries (about 90 MB from Microsoft, hash-checked) and builds every finished
function: about half an hour with 4 processes, nearly all of it for the forced ones. After that only what changed is built
again. Forced functions need [c2scope](https://github.com/NoahBPeterson/c2scope) next to this repository, or its path in
`C2SCOPE`; without it their code is borrowed. Everything is written to `work/whole/`, which git ignores.

## Where it stands (2026-12-27)

All six sections are the original's, byte for byte, but for 39 bytes that say when the file was built (below). Where the
bytes come from:

| | bytes |
|---|---|
| code compiled from our source: all 10,053 functions of `c2.dll`, and the 6 of `dnutils.lib`, a library of Microsoft's that is on no disc | 2,665,359 |
| code borrowed | 0 |
| data our source defines, with the strings and tables of the functions | 389,792 |
| data borrowed | 0 |
| zeros in initialised data that no source defines yet | 14,384 |
| the version resource, made from `src/c2.rc` | 892 |

*Borrowed* means: read from the `c2.dll` on your own disk while the program is being linked. Since 2026-12-27 nothing is, but for the
zeros. The runtime library's code is not in the table: `link.exe` takes it from Microsoft's public `msvcrt.lib`, `msvcprt.lib` and
`delayimp.lib`, as the original link did, and `_fmode` from `binmode.obj` (c2 opens files without translating line ends).

## The plain link: does our source do the same?

`tools/whole.py` shows that the bytes are right. It says less about the source than one would think: a forced function carries
c2force lines, a function is compared by itself, and references go by address. `tools/plain.py` is the other half. It compiles
every file with the ordinary compiler, forces nothing, links no file by itself, and lets the functions find each other by
name:

```sh
python3 tools/plain.py                              # build and link work/plain/c2.dll (half a minute when nothing changed)
python3 tools/plain.py --try                        # compile with the original and with ours, and compare
python3 tools/plain.py --try a.cpp --options "/O2 /arch:AVX"
```

The result has other bytes, and has to do the same. `--try` puts it into the x64 compiler in place of the original (fetched once, from
the same disc image), compiles with both, and compares the assembly listings, the object files and the messages. When ours crashes it
prints where, with the names of the functions on the stack.

It agrees in everything tried so far (2026-12-27). Files of `src/` were compiled with four ordinary sets of options (212 builds) and
with twelve less ordinary ones (308 builds: `/GS /Zi`, `/RTC1`, `/openmp /Qpar`, `/EHa`, `/fp:strict`, `/favor:ATOM`, `/homeparams`,
`/arch:AVX2`, `/sdl` and others): 520 builds, 22,289 functions when each build's are counted, and no difference. A program of
four files built with `/GL` and `/LTCG` was the same with each of five sets. Only the order of the remarks of `/Qpar-report:2` varies,
and it varies in the original too, which compiles functions on four threads. `tools/try/` holds five programs of other kinds, which
`--try` compiles by default: the standard library, intrinsics, exceptions and `__try`, OpenMP, plain C. With eight sets of options they
make 14,477 functions, the same in both.

What it found that no comparison of bytes had:

* **Three calls with a wrong argument** (`ItfNewPAS`, `LoCmp`, `RdrOpThunkX`). A `conv ... dead=N` line took the argument out of the
  code, so nobody saw that the source passed 0 there. The original's callee did read it.
* **Two functions with the right bytes and the wrong signature**: they were defined under their address as `__fastcall`, while the callers
  use the public name, which is `__cdecl` or a member.

## The link by name: does our source fit together?

`tools/plain.py` still joins functions by their address in the original, and takes the data and the table of start-up functions from
there. `tools/named.py` takes nothing from the original. `link.exe` gets the objects as the compiler made them, and a name means what the
source says:

```sh
python3 tools/named.py                              # build and link work/named/c2.dll, and say what does not fit
python3 tools/named.py --try                        # compile with the original and with ours, and compare
python3 tools/named.py --copies                     # also list the copies of finished functions that are still in use
```

Since 2026-12-27 no name is defined twice and none is missing, and the DLL makes the same code as the original in everything tried: the
65 builds that `--try` makes by default (11,234 functions) and 130 builds of 26 other files of `src/`. In 25 of these 195 builds both
refuse the program, with the same messages.

One thing is changed in the objects before the link. Many files of `src/` carry a copy of what belongs to another file, because the
compiler needs to see it there to make the original's code. The tool leaves the copies out: a function comes from the file with its marker,
a variable exists once, and a function without a marker is private to each file that has it. How many copies there are is the measure of
what is left to do on the way to one set of types and headers.

After the link the tool compares what is where with the original. It finds mistakes that neither the check of a function nor the plain
link can see. The first run that got this far found:

* **28 start-up functions that were not in c2's own table.** c2 clears its variables and then runs that table; the 28 stood in the C
  runtime's list, ran before, and what they had set was lost: the types of the operands, the registers, the opcode tables. A file with such a
  variable has to include `startup_table.h`.
* **A copy that did something else.** One file has `std::_Tree::_Min` only to keep the call from being inlined, and its loop went one node
  too far. A walk over a map ended before it began, and 3 of 1,906 functions of a test program came out different.
* **Variables that are part of another one**: `RecycleData[7]` was written as a counter and an array of their own.
* **A start-up function that reads what a later one sets.**

### On Windows, and with `/LTCG`

```sh
python3 tools/ltcg.py                               # a program of five files, ten sets of options: the same program, the same output?
python3 tools/ltcg.py --options "/O2 /GL" --files a.cpp      # a file by itself
```

With `/GL` the compiler only writes down what it read, and `link.exe /LTCG` has `c2.dll` make the code of all files at once. The 195 builds
above are all of the other kind, and were all run under wine. On 2026-12-30 the same DLL ran on Windows for the first time, and failed with
nearly every program:

* **It wrote behind its memory.** Windows ends a program that does; wine did not notice. Some files define a global object only to make the
  compiler generate a library function, with an empty class in place of the real one: `new std::vector<bool>` asked for 1 byte, and the
  real constructor wrote 16. The original has none of these start-up functions, 221 in all. The tool leaves them out now.
* **It looked in the wrong place of a hash table.** A file had `_Hashval` with a made-up body, to keep the call. The finished function stands
  under the name of another template, because the original's linker had made one function of the two, and the tool kept the copy when its
  code was not the same as the finished function's, which a made-up body never is. It takes the finished function now whenever both are called
  the same way.

Since then the ten builds of the program are the same, byte for byte, and print the same; and so are 872 builds of 109 other files on
Windows, 327 of them with `/LTCG`. **A result under wine is not enough**: run the tools on Windows when you can.

### With a profile

```sh
python3 tools/ltcg.py --profile                     # six sets of options: instrument, run, optimise with what was counted
```

This is how the original `c2.dll` itself was built. `link.exe /LTCG:PGINSTRUMENT` has `c2.dll` add counters to the program, the program
runs and writes down what it counted, and `/LTCG:PGOPTIMIZE` has `c2.dll` make the code again with those counts. The tools for it
(`pgodb110.dll`, `pgomgr.exe`, `pgocvt.exe`, `pgort.lib`, `pgort110.dll`) are not on the update's disc image; the first run fetches two
packages, about 190 MB, from Microsoft's image of Visual Studio 2012 Premium. They are the first release's (11.0.50727) and work with the
update's linker.

On Windows (2026-12-30) all six are the same: the optimised program byte for byte, what both programs print, and the instrumented program
but for what changes from one build by the original to the next. That is stamps of when it was linked, and a table that PGINSTRUMENT
leaves filled with whatever stood in the compiler's memory, mostly addresses. The tool builds twice with the original and leaves out the
words in which those two differ, and rows of words that are all higher by one amount. Under wine one of the six (`/O1 /GL /MD`) fails
for that table: the original has 28 addresses in it, ours has pieces of a type's name. Whether that is the same left-over memory or our
DLL using its memory in another order is not known; on Windows, where the original's own two builds differ there, it does not show.

## What it does not show yet

* **Not every byte comes from source.** The table above is the honest measure. `--rest` lists what is missing.
* **The order and the place of things are the original's.** The tool puts each function and variable where
  `data/functions.csv` and the original have it. The original's order came from the profile and from the whole-program
  link, and no source gives it.
* **References go by address** in the exact link and in the plain one. `check.py` has shown for every function that each call and each
  variable means what it means in the original, and they rely on that. The link by name does not, but it has to leave out copies:
  many files declare the same class each in its own way. One set of types for the whole program is a goal of its own.
* **The plain link still takes its data from the exact one**: a file's own copy of a table is not used. The link by name uses it.
* **It is not a proof.** Code that no test program reaches is not tried. The more different the programs, the better.
* **Forced functions are built with their c2force lines**, as everywhere in this project (`acceptance.md`).

## How the original was linked

Found by trying until every address agreed; `tools/whole.py` has all of it.

* `link.exe` 11.0 with `/DLL /BASE:0x10000000 /VERSION:10.0 /LARGEADDRESSAWARE /RELEASE /DEBUG /OPT:REF,NOICF
  /SUBSYSTEM:CONSOLE /MERGE:.rdata=.text /PDBALTPATH:c2.x86_amd64.pdb`, and the undocumented `/NOOPTIDATA`, which keeps the import
  table in a section of its own (`.idata`, made read-only with `/SECTION:.idata,R`).
* `/DELAYLOAD` for ole32, msobj110, oleaut32, mscoree and pgodb110. `data/imports.csv` lists all imports in the order in which
  the original's code asks for them, which decides their places in the table.
* The odd gaps of `0xCC` between functions are the linker's: with `/DYNAMICBASE` it moves a function on when an address in
  it would cross the border of a 4,096-byte page.
* Code stands in this order: ours as far as the profile saw it run (`0x100421e0`), the runtime libraries, the rest of ours
  (`0x101b5ee0`), the helpers that the compiler calls by itself, the initialisers of global variables, what runs at the end,
  the cold parts of functions.
* `.reloc` is 19,554 bytes longer than its contents: the linker made room for the relocations of data that `/OPT:REF`
  then threw away.
* Two sections of the public `msvcrt.lib` (`natstart.obj`, `cpu_disp.obj`) are aligned less strictly than in the library the original
  was linked with. The code is the same.

39 bytes in the sections are build stamps: the time of the build (three places), the id of the PDB file, and the linker's note
about itself. So are three things in the header: the time, the checksum, and the list of tools ("Rich header"). `--stamp`
copies them, with the page of headers, from the original. Then every byte of the file agrees, up to Microsoft's signature at its end.

## How to help

* **Try the plain link on other programs**, with other options: anything the original compiles. A difference is a mistake in our source,
  and the pull request that corrects it is welcome.
* **Define a table.** `--rest` lists them by size; [`AGENTS.md`](../AGENTS.md#data) says how to write one. A table of names brings its
  strings along.
* **Keep the virtual function tables right.** All of them are now. When a class in our source has placeholders, or its virtual
  functions in another order, `--rest` ends with its table. A function's own check cannot see this. In a file with
  `// build: ltcg`, a table can also come out too long by the pointer to type information that stands in front of the next one:
  the original has none, and `/GR-` on the `build` line leaves it out.