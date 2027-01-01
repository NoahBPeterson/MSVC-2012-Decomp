// More unwind metadata (unwindmd.obj).
#include "func.h"
#include "fleet/tuple_s078.h"

struct initil { int x; };
struct tagFUNCLOC { int field_0; int field_4; int field_8; int field_c; };
struct tagWRAPRGN { char pad[0x3c]; Tuple *ops[4]; unsigned char count; };
struct tagSEGDSCR { tagSEGDSCR *field_0; tagSEGDSCR *field_4; char pad[0x40]; unsigned char flags_47; };
struct Block2 { char pad[0x18]; int field_18; };
struct Src2 { char pad[0x18]; int field_18; };
enum INIT_TYPE { IT_0 = 0, IT_12 = 0x12 };
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *t);
tagSEGDSCR *__fastcall UWGetSegDesc(int seg);
int __fastcall UWIsSepSeg(tagSEGDSCR *s);
initil **__fastcall UWEmitLocBeforeFL(initil **out, tagFUNCLOC *loc);
initil **__fastcall InitCreateSymbolicSubrec(initil **out, tagSEGDSCR *sym, long off, int n, INIT_TYPE type);
char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall UWInsertUnwindOpcode(tagFUNC *func, Tuple *t, tagWRAPRGN *wrap, int a, int b);

// @ 0x102543e0 exact
void __fastcall UWEmitEarlyUnwind(tagFUNC *func, tagWRAPRGN *wrap, int arg)
{
    int i = 0;
    if (wrap->count > 0) {
        do {
            UWInsertUnwindOpcode(func, wrap->ops[i], wrap, arg, 1);
            i++;
        } while (i < wrap->count);
    }
    wrap->count = 0;
}

// @ 0x10254520 forced 0,1,2,3,4,5,6,8,7,9,10,11,12; spill k1
int __fastcall UWIsInitialPopRCXTuple(Tuple *a, Tuple *b)
{
    if ((b->flags & 1) &&
        b->opcode == 0x1d4 &&
        b->dst->kind == 1 &&
        ((Tuple *)b->dst->field_28) &&
        *(unsigned char *)&((Tuple *)b->dst->field_28)->opcode == 1 &&
        *(int *)((char *)((Tuple *)b->dst->field_28) + 0x20) == 2) {
        while (!(a->flags & 1))
            a = a->next;
        if (a == b)
            return 1;
    }
    return 0;
}

struct tagUWLIST { int field_0; unsigned char field_4; unsigned char field_5; char pad[6]; tagUWLIST *field_c; };

// @ 0x10254570 forced frame align pad; order 0 9 < 13 < 10 < 14 < 15
// frame: the original has an empty push ecx/pop ecx frame (no [ebp-4] access).
// Any local we add either disappears or emits a store and a `leave`.
tagUWLIST *__fastcall UWMakeEpilogUnwindOp(tagUWLIST *prev, unsigned char b, unsigned char a)
{
    tagUWLIST *op = (tagUWLIST *)getmem(0, 16);
    op->field_0 = 1;
    op->field_4 = b;
    op->field_5 = (unsigned char)((a << 4) | 6);
    op->field_c = prev;
    return op;
}
