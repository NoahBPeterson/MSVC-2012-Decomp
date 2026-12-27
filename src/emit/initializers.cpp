// One-word global initialisers from emit.obj: each clears or sets the
// wrapped global it names. The globals have public names; the functions
// carry their addresses.
#include "startup.h"

struct tagSYMBOL;
struct tagFUNC;
struct DATABUF;
struct comment;
struct initil;

// @ 0x10256330 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Bss;

// @ 0x10256340 exact
AccessControlled<const char *, ValidateNoWorkerWrite> BssName("_BSS");

// @ 0x10256350 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Code;

// @ 0x10256360 exact
AccessControlled<comment *, ValidateNoWorkerWrite> Comment_list;

// @ 0x10256370 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Const;

// @ 0x10256380 exact
AccessControlled<const char *, ValidateNoWorkerWrite> ConstName("CONST");

// @ 0x10256390 exact
AccessControlled<char *, ValidateNoWorkerWrite> DGroupName;

// @ 0x102563a0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Data;

// @ 0x102563b0 exact
AccessControlled<const char *, ValidateNoWorkerWrite> DataName("_DATA");

// @ 0x102563c0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadBss;

// @ 0x102563d0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadConst;

// @ 0x102563e0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadData;

// @ 0x102563f0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobalSegmentTail;

// @ 0x10256400 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobalSegments;

// @ 0x10256410 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> STls;

// @ 0x10256420 exact
AccessControlled<const char *, ValidateNoWorkerWrite> TextName(".text");

// @ 0x10256430 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Tls;

// @ 0x10256440 exact
AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> dbg_blockend;

// @ 0x10256450 exact
AccessControlled<void (__fastcall *)(tagFUNC *), ValidateNoWorkerWrite> dbg_entry;

// @ 0x10256460 exact
AccessControlled<void (__fastcall *)(tagSYMBOL *, DATABUF *), ValidateNoWorkerWrite> obj_entry;

// @ 0x10256470 exact
AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_entryend;

// @ 0x10256480 exact
AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, tagSYMBOL *, DATABUF *), ValidateNoWorkerWrite> obj_fix2faroffsets48;

// @ 0x10256490 exact
AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, unsigned char), ValidateNoWorkerWrite> obj_fixTokenOffset;

// @ 0x102564a0 exact
AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *), ValidateNoWorkerWrite> obj_fixfaroffset48;

// @ 0x102564b0 exact
AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *), ValidateNoWorkerWrite> obj_fixoffset32nb;

// @ 0x102564c0 exact
AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, unsigned short), ValidateNoWorkerWrite> obj_fixup;

// @ 0x102564d0 exact
AccessControlled<void (__fastcall *)(tagSYMBOL *, int), ValidateNoWorkerWrite> obj_initfunc;

// @ 0x102564e0 exact
AccessControlled<void (__fastcall *)(const char *, unsigned int), ValidateNoWorkerWrite> obj_mbyte;

// @ 0x102564f0 exact
AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_setcurrent;

// @ 0x10256500 exact
AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> obj_startcode;

// @ 0x10256510 exact
AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> obj_stopcode;

// @ 0x10256520 exact
AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> pdb_end;

// @ 0x10256530 exact
AccessControlled<void (__fastcall *)(comment *), ValidateNoWorkerWrite> pob_comment;

// @ 0x10256540 exact
AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> pob_end;

// @ 0x10256550 exact
AccessControlled<void (__fastcall *)(tagSYMBOL *, tagSYMBOL *, int, unsigned int), ValidateNoWorkerWrite> pob_funcptrreloc;

// @ 0x10256560 exact
AccessControlled<long (__fastcall *)(initil *, tagSYMBOL *, tagSYMBOL *, int), ValidateNoWorkerWrite> pob_initrec;

// @ 0x10256570 exact
AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> pob_outputsymbol;

// @ 0x10256580 exact
AccessControlled<void (__fastcall *)(tagSYMBOL *, tagSYMBOL *, int, unsigned int), ValidateNoWorkerWrite> pob_tokenfuncptrreloc;
