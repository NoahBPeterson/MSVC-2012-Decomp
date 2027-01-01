#include "fesymbol.h"
#include "block.h"
#include "bitvector.h"
#include "accessors.h"
CHECKED_READ(info)
// Puts a branch to the exit label after every call of an inlinee that does not return.
#include "tuple.h"
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *sink; };
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };
struct tagMOD;
struct initil;
#pragma pack(push, 1)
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
