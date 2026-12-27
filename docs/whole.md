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

## Where it stands (2026-12-26)

All six sections are the original's, byte for byte, but for 39 bytes that say when the file was built (below). Where the
bytes come from:

| | bytes |
|---|---|
| code compiled from our source: 10,052 functions | 2,653,743 |
| code borrowed: `RdrFunction`, the one function that is not finished | 9,827 |
| code and constants borrowed: `dnutils.lib`, a library of Microsoft's that is on no disc (6 functions) | 1,789 |
| data our source defines | 157,233 |
| data borrowed: tables, strings, constants | 143,666 |
| zeros in initialised data that no source defines yet | 103,285 |
| the version resource, borrowed | 892 |

*Borrowed* means: read from the `c2.dll` on your own disk while the program is being linked. Nothing of it is in this
repository. The runtime library's code is not in the table: `link.exe` takes it from Microsoft's public `msvcrt.lib`,
`msvcprt.lib` and `delayimp.lib`, as the original link did.

The result also works. Put in place of the original in the x64 compiler, it was given two test programs with five sets of
options (`/O1`, `/O2`, `/Od /Zi`, `/Ox /Zi /EHsc`, `/O2 /fp:fast /arch:AVX`): 1,195 functions, and all ten assembly
listings were the same as the original's. With no `c2.dll` there the compiler stops, so it was ours that ran.

## What it does not show yet

* **Not every byte comes from source.** The table above is the honest measure. `--rest` lists what is missing.
* **The order and the place of things are the original's.** The tool puts each function and variable where
  `data/functions.csv` and the original have it. The original's order came from the profile and from the whole-program
  link, and no source gives it.
* **References go by address.** `check.py` has shown for every function that each call and each variable means what it means in
  the original; the link relies on that and connects them by address. It does not yet compile and link the files of `src/`
  as they are: many declare the same class each in its own way. One set of types for the whole program is a
  goal of its own.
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

* **Finish `RdrFunction`** (`docs/handoff/1014a5a0/README.md`).
* **Define a table.** `--rest` lists them by size. Write it in the file of the functions that use it, with its public name and a real
  type: an array of structures with named fields and enumerators, not a list of numbers. The next run compares its contents
  and counts it. A table of names brings its strings along.
* **Correct a virtual function table.** `--rest` ends with the ones that name another function than the original, mostly because the class in our
  source has placeholders, or virtual functions in another order. A function's own check cannot see this.
