// Emits a .pdata unwind table record for a wrapped region.
struct tagSYMBOL {
    char pad_00[0x28];
    unsigned long field_28; // 0x28
};

struct tagFUNCLOC;

struct tagWRAPRGN {
    tagSYMBOL *sym;       // 0x00
    tagSYMBOL *unwindSym; // 0x04
    char pad_08[0x14];
    tagFUNCLOC *begin;    // 0x1c
    tagFUNCLOC *end;      // 0x20
};

struct initil {
    int pad_00;
    initil *sub;            // 0x04
    char pad_08[0x08];
    unsigned long field_10; // 0x10
};

enum INIT_TYPE { INIT_0 = 0, INIT_12 = 0x12 };

initil *__fastcall new_init(INIT_TYPE type);
initil **__fastcall UWEmitLocBeforeFL(initil **tail, tagFUNCLOC *loc);
initil **__fastcall UWEmitLocAfterFL(initil **tail, tagFUNCLOC *loc);
initil **__fastcall InitCreateSymbolicSubrec(initil **tail, tagSYMBOL *sym, long off, char size, INIT_TYPE type);
initil *__fastcall put_init(initil *rec);

// @ 0x10114f60 open 85% frame: whole body; every instruction matches except a dead push ecx/pop ecx frame slot that also prevents tail-calling put_init
void __fastcall UWEmitPDataRecord(tagWRAPRGN *rgn)
{
    initil *rec = new_init(INIT_0);
    rec->field_10 = rgn->sym->field_28;
    initil **tail = UWEmitLocBeforeFL(&rec->sub, rgn->begin);
    tail = UWEmitLocAfterFL(tail, rgn->end);
    InitCreateSymbolicSubrec(tail, rgn->unwindSym, 0, 4, INIT_12);
    put_init(rec);
}
