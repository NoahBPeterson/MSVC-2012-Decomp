// Pads the instruction stream where the exception state changes, and numbers the leaves since each try end.
#include "tuple.h"
struct tagFUNC;
struct tagSYMTAB;
struct RegionList {
    struct tagREGION *region;
    RegionList *next;
};
struct tagREGION {
    int field_0;
    int kind;
    int field_8;
    RegionList *children;
    tagREGION *parent;
    char field_14[0x10];
    int handlerKind;
    char field_28[0x20];
    tagFUNC *funclet;
    char field_4c[0x10];
    Tuple *start;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    int field_8;
    tagSYMBOL *segment;
    char field_10[0x2f];
    int field_3f;
    char field_43[4];
    unsigned short labelFlags;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xc];
    tagSYMTAB *symtab;
    char field_1c[0x10];
    tagREGION *region;
    RegionList *regions;
    char field_34[0x14];
    int field_48;
    char field_4c[0x98];
    unsigned flags;
};
extern TupleType g_103fa83c;
extern TupleType g_103fa840;
void RgnRemoveOpleave(tagFUNC *, int);
void RgnBuildStateTable(tagFUNC *);
void RgnMdPadStateChange(Tuple *);
void RgnMdFixUnwindLabels(tagFUNC *);
void RgnMdPadEhOpen(Tuple *, tagREGION *);
void RgnMdPadEhClose(Tuple *, tagREGION *);
void RgnWalkRegionBoundaries(tagFUNC *, void (*)(Tuple *, tagREGION *), void (*)(Tuple *, tagREGION *), int, int, int);
// @ 0x10118bf0 forced 0,5,1,4,2,3,6,7,8,9,29,11,12,13,16,18,21,22,23,24,25,26,27,28,14,15,17,19,20,10; frame align on; reg _t$1 edx; conv ?RgnRemoveOpleave@@YIXPAUtagFUNC@@H@Z dead=1
void RgnMdPadEh(tagFUNC *func)
{
    unsigned short count = 0;
    Tuple *t;
    for (t = func->graph->first->marker; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode == 0x59f)
            count++;
        t->rangeNumber = count;
    }
    RgnRemoveOpleave(func, 0);
    unsigned flags = func->flags;
    int seh;
    if ((flags & 0xa00000) || (seh = flags >> 19 & 1) != 0 && func->region->kind == 8) {
        int left = 0;
        RgnBuildStateTable(func);
        Tuple *prev = Tuple::FindNextInstr(func->graph->first->marker);
        for (t = prev->next; t; t = t->next) {
            if (!(t->flags & 1)) {
                if (t->opcode == 0x597)
                    left = 1;
                continue;
            }
            if (t->field_2c != prev->field_2c)
                RgnMdPadStateChange(t);
            else if (left && prev->field_2c != -1) {
                RgnMdPadStateChange(t);
                left = 0;
            }
            prev = t;
        }
        if (prev->field_2c != -1 && prev->opcode != 0xfb && prev->opcode != 0x54e && prev->opcode != 0xfa) {
            Tuple *nop = Tuple::MakeUnaryNoDst(0xfb, g_103fa840, Tuple::MakeIntConst(g_103fa83c, 3), Tuple::InsertAfter, prev);
            nop->set_region(prev->region);
            nop->field_2c = prev->field_2c;
        }
    } else if (flags & 0x4000000)
        RgnWalkRegionBoundaries(func, RgnMdPadEhOpen, RgnMdPadEhClose, seh, seh, 1);
    RgnMdFixUnwindLabels(func);
}
