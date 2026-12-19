// Emits a symbolic relocation subrecord immediately after a function location entry.
struct initil;
struct tagSYMBOL;

struct tagSEGDSCR {
    int field_00;          // 0x00
    tagSYMBOL *sym;        // 0x04
};

struct tagFUNCLOC {
    char pad_00[0x04];
    long offset;           // 0x04
    char pad_08[0x04];
    int seg;               // 0x0c
    unsigned char flags;   // 0x10
};

enum INIT_TYPE {
    INIT_TYPE_18 = 0x12
};

tagSEGDSCR *__fastcall UWGetSegDesc(int seg);
int __fastcall UWIsSepSeg(tagSEGDSCR *desc);
initil **__fastcall InitCreateSymbolicSubrec(initil **pp, tagSYMBOL *sym, long off, char size, INIT_TYPE type);

struct tagSEGWRAP {
    long *prev;            // 0x00
    tagSEGDSCR desc;       // 0x04
};

// @ 0x10114fb0 open 91% regalloc: whole body; every instruction matches except original keeps pp in ebx and desc in ecx across UWIsSepSeg under LTCG, avoiding one spill slot
initil **__fastcall UWEmitLocAfterFL(initil **pp, tagFUNCLOC *fl)
{
    tagSEGDSCR *desc = UWGetSegDesc(fl->seg);
    tagSYMBOL *sym = desc->sym;
    long off = fl->offset + (fl->flags & 0xf);
    if (fl->seg != 0 && UWIsSepSeg(desc))
        off -= ((tagSEGWRAP **)((char *)desc - 4))[0]->desc.field_00;
    return InitCreateSymbolicSubrec(pp, sym, off, 4, INIT_TYPE_18);
}
