// One-word global initialisers from emit.obj: each clears or sets the
// wrapped global it names. The globals have public names; the functions
// carry their addresses.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
struct tagSYMBOL;
struct tagFUNC;
struct DATABUF;
struct comment;
struct initil;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Bss;
extern AccessControlled<const char *, ValidateNoWorkerWrite> BssName;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Code;
extern AccessControlled<comment *, ValidateNoWorkerWrite> Comment_list;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Const;
extern AccessControlled<const char *, ValidateNoWorkerWrite> ConstName;
extern AccessControlled<char *, ValidateNoWorkerWrite> DGroupName;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Data;
extern AccessControlled<const char *, ValidateNoWorkerWrite> DataName;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadBss;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadConst;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadData;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobalSegmentTail;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobalSegments;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> STls;
extern AccessControlled<const char *, ValidateNoWorkerWrite> TextName;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Tls;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> dbg_blockend;
extern AccessControlled<void (__fastcall *)(tagFUNC *), ValidateNoWorkerWrite> dbg_entry;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, DATABUF *), ValidateNoWorkerWrite> obj_entry;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_entryend;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, tagSYMBOL *, DATABUF *), ValidateNoWorkerWrite> obj_fix2faroffsets48;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, unsigned char), ValidateNoWorkerWrite> obj_fixTokenOffset;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *), ValidateNoWorkerWrite> obj_fixfaroffset48;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *), ValidateNoWorkerWrite> obj_fixoffset32nb;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, unsigned short), ValidateNoWorkerWrite> obj_fixup;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, int), ValidateNoWorkerWrite> obj_initfunc;
extern AccessControlled<void (__fastcall *)(const char *, unsigned int), ValidateNoWorkerWrite> obj_mbyte;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_setcurrent;
extern AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> obj_startcode;
extern AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> obj_stopcode;
extern AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> pdb_end;
extern AccessControlled<void (__fastcall *)(comment *), ValidateNoWorkerWrite> pob_comment;
extern AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> pob_end;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, tagSYMBOL *, int, unsigned int), ValidateNoWorkerWrite> pob_funcptrreloc;
extern AccessControlled<long (__fastcall *)(initil *, tagSYMBOL *, tagSYMBOL *, int), ValidateNoWorkerWrite> pob_initrec;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> pob_outputsymbol;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, tagSYMBOL *, int, unsigned int), ValidateNoWorkerWrite> pob_tokenfuncptrreloc;

// @ 0x10256330 exact
void sub_10256330()
{
    Bss.value = 0;
}

// @ 0x10256340 exact
void sub_10256340()
{
    BssName.value = "_BSS";
}

// @ 0x10256350 exact
void sub_10256350()
{
    Code.value = 0;
}

// @ 0x10256360 exact
void sub_10256360()
{
    Comment_list.value = 0;
}

// @ 0x10256370 exact
void sub_10256370()
{
    Const.value = 0;
}

// @ 0x10256380 exact
void sub_10256380()
{
    ConstName.value = "CONST";
}

// @ 0x10256390 exact
void sub_10256390()
{
    DGroupName.value = 0;
}

// @ 0x102563a0 exact
void sub_102563a0()
{
    Data.value = 0;
}

// @ 0x102563b0 exact
void sub_102563b0()
{
    DataName.value = "_DATA";
}

// @ 0x102563c0 exact
void sub_102563c0()
{
    DeadBss.value = 0;
}

// @ 0x102563d0 exact
void sub_102563d0()
{
    DeadConst.value = 0;
}

// @ 0x102563e0 exact
void sub_102563e0()
{
    DeadData.value = 0;
}

// @ 0x102563f0 exact
void sub_102563f0()
{
    GlobalSegmentTail.value = 0;
}

// @ 0x10256400 exact
void sub_10256400()
{
    GlobalSegments.value = 0;
}

// @ 0x10256410 exact
void sub_10256410()
{
    STls.value = 0;
}

// @ 0x10256420 exact
void sub_10256420()
{
    TextName.value = ".text";
}

// @ 0x10256430 exact
void sub_10256430()
{
    Tls.value = 0;
}

// @ 0x10256440 exact
void sub_10256440()
{
    dbg_blockend.value = 0;
}

// @ 0x10256450 exact
void sub_10256450()
{
    dbg_entry.value = 0;
}

// @ 0x10256460 exact
void sub_10256460()
{
    obj_entry.value = 0;
}

// @ 0x10256470 exact
void sub_10256470()
{
    obj_entryend.value = 0;
}

// @ 0x10256480 exact
void sub_10256480()
{
    obj_fix2faroffsets48.value = 0;
}

// @ 0x10256490 exact
void sub_10256490()
{
    obj_fixTokenOffset.value = 0;
}

// @ 0x102564a0 exact
void sub_102564a0()
{
    obj_fixfaroffset48.value = 0;
}

// @ 0x102564b0 exact
void sub_102564b0()
{
    obj_fixoffset32nb.value = 0;
}

// @ 0x102564c0 exact
void sub_102564c0()
{
    obj_fixup.value = 0;
}

// @ 0x102564d0 exact
void sub_102564d0()
{
    obj_initfunc.value = 0;
}

// @ 0x102564e0 exact
void sub_102564e0()
{
    obj_mbyte.value = 0;
}

// @ 0x102564f0 exact
void sub_102564f0()
{
    obj_setcurrent.value = 0;
}

// @ 0x10256500 exact
void sub_10256500()
{
    obj_startcode.value = 0;
}

// @ 0x10256510 exact
void sub_10256510()
{
    obj_stopcode.value = 0;
}

// @ 0x10256520 exact
void sub_10256520()
{
    pdb_end.value = 0;
}

// @ 0x10256530 exact
void sub_10256530()
{
    pob_comment.value = 0;
}

// @ 0x10256540 exact
void sub_10256540()
{
    pob_end.value = 0;
}

// @ 0x10256550 exact
void sub_10256550()
{
    pob_funcptrreloc.value = 0;
}

// @ 0x10256560 exact
void sub_10256560()
{
    pob_initrec.value = 0;
}

// @ 0x10256570 exact
void sub_10256570()
{
    pob_outputsymbol.value = 0;
}

// @ 0x10256580 exact
void sub_10256580()
{
    pob_tokenfuncptrreloc.value = 0;
}
