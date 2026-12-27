# MSVC-2012-Decomp

[Progress](https://noahbpeterson.github.io/MSVC-2012-Decomp/) | [How to contribute](AGENTS.md) | [Forcing the compiler's choices](AGENTS.md#forcing-c2force)

Rebuilding the back end of Visual C++ 2012 as readable C++ that compiles to the same machine code.

The target is `c2.dll` 17.00.61030, the x64 version (`VC/bin/x86_amd64/c2.dll`): the program that turns what the C++
front end understood into x64 instructions. It picks the registers, orders the instructions, shares the expressions and
places the blocks. If you are matching a program that was built with this compiler and a function will not come out
right, the reason is in here.

**State:** all 10,053 functions are done, the last one, `RdrFunction`, on 26 December 2026. They link into a
`c2.dll` that is the original's, byte for byte, but for its build stamps and signature, and that compiles programs. A second
`c2.dll`, made from the same source by the ordinary compiler with nothing forced, compiles every program tried so far as the original
does. 275 bytes of data and one library function are still taken from the original: [`docs/whole.md`](docs/whole.md) has the numbers and says what is left.

**Nothing from Microsoft is in this repository**: no binaries, no headers, no listings. `tools/setup.py` fetches the
compiler and the DLL from Microsoft's own download server and checks them. `data/functions.csv` holds names, addresses
and sizes from the symbol file Microsoft publishes for this DLL.

## Start

You need Python 3.10 or newer and git. On macOS and Linux (or WSL) also wine and `msiextract` (the package is called
`msitools`); on Windows nothing else: the compiler runs natively and Windows' own installer unpacks it.

```sh
python3 -m venv .venv && . .venv/bin/activate && pip install -r requirements.txt
python3 tools/setup.py                 # about 100 MB from Microsoft, hash-checked; nothing is installed
python3 tools/check.py src/tuple/list.cpp --quiet      # builds a few functions and compares them
python3 tools/task.py                  # what to work on
python3 tools/task.py 0x10160c40       # one function: where it belongs, what is known, its disassembly
```

On Windows (PowerShell or cmd), the same with `py` and the other activate script:

```bat
py -m venv .venv && .venv\Scripts\activate && pip install -r requirements.txt
py tools\setup.py
py tools\check.py src\tuple\list.cpp --quiet
```

Write the function, put a marker above it, and compare:

```cpp
// @ 0x10160c40 open
unsigned char GoptIsOnList(tagGOPTLIST *list, Tuple *t) { ... }
```

```sh
python3 tools/check.py 0x10160c40      # EXACT, LAYOUT, or the first difference and both listings side by side
```

[`AGENTS.md`](AGENTS.md) has the whole loop and the rules, for people and for AI agents.

## What counts

* **exact**: every byte is the original's, and every call, global and thread-local variable is the right one.
* **layout, not proven** (does not count yet): the same instructions with the same operands and the same branches, but
  the blocks stand in another order. Microsoft built this DLL with a recorded profile, which decided that order for the functions the profile ran.
  Nobody outside has the profile.
* **forced** (counts, shown apart): such a function, proven. With the original's block placement forced inside the
  compiler, and nothing else changed, the build comes out byte for byte. The tool is c2scope's `c2force`;
  [`AGENTS.md`](AGENTS.md) says how to use it.
  [`docs/acceptance.md`](docs/acceptance.md) gives the exact rule and the numbers.

## Licence

The source and tools here are under the GNU General Public License, version 2 ([`LICENSE`](LICENSE)). Visual C++ is
Microsoft's; nothing of it is included, and this project has no connection with Microsoft.

Most of the tools and documents here were written by Claude (an AI model) under a person's direction.
