#include "accessors.h"
CHECKED_READ(info)
// Puts a branch to the exit label after every call of an inlinee that does not return.
#include "tuple.h"
struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *sink; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
    int field_24, field_28;
    tagBV *field_2c, *field_30, *field_34;
    int field_38, field_3c;
    tagBV *field_40, *field_44;
    char field_48[0x70];
    int number;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct tagFUNCINFO {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
tagSYMBOL *GetCandidateEntry(Tuple *);
int InlIsNormalCall(Tuple *);
int PtInlTupCallAssignedInNextTuple(Tuple *);
tagSYMBOL *newlabel();
// @ 0x10181890 forced 0,2,13,3,12,4,5,6,7,8,9,11,14,10/1; reg _entry$1 edx; reg t247 eax
void PtInlReplaceExitGotos(tagFUNC *func)
{
    Tuple *exit = Tuple::FindPrevLabelOrInstr(func->graph->last->last);
    if (exit->kind != 0x1a) {
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(exit, label);
        exit = label;
    }
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (t->kind != 0xe || !InlIsNormalCall(t))
            continue;
        tagSYMBOL *entry = GetCandidateEntry(t);
        if (!(entry->flags & 0x80) &&
            (entry->storage != 4 || !Bit(entry->bits, 15) || !Read_info(entry)->bottomUp.get_ipIsNoReturn()))
            continue;
        Tuple *where = t;
        if (PtInlTupCallAssignedInNextTuple(t))
            where = t->next;
        Tuple::MakeBranch(0x54e, 0, exit, 0, 0, Tuple::InsertAfter, where);
    }
}
