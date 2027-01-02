// build: ltcg
// Induction-variable combination data. The whole-program link is needed here: it sees that
// FindBlock preserves edx, so the argument can stay there across the call.
#include "tuple.h"

struct tagBLOCK;
struct tagGOPTLIST;
int GoptListCount(tagGOPTLIST *list);
unsigned char __fastcall LoptIsLoopLiveOut(Tuple *t);

// Records reached from a symbol that describe an induction variable's loop and range.
struct IVHolder {
    char field_0[4];
    struct IVRecord *record;
};
struct IVRecord {
    char field_0[0x18];
    Tuple *blockTuple;
    char field_1c[0x14];
    struct IVFlag *flag;
};
struct IVFlag {
    char field_0[0x1c];
    unsigned long bits;
};
struct IVSym {
    char field_0[0x5c];
    IVHolder *holder;
    tagGOPTLIST *uses;
};

class IVCombineData {
public:
    Tuple *tuple;
    IVSym *sym;
    Tuple *field_8;
    tagBLOCK *block;
    unsigned char field_10;
    unsigned char isLiveOut;
    int useCount;
    unsigned char field_18;

    IVCombineData(Tuple *t);
};

// Also defined in tuple/instrblock.cpp; repeated here so the whole-program link can see
// that this call leaves edx alone.
tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    while (t && t->kind != KIND_BLOCK)
        t = t->prev;
    return t ? (tagBLOCK *)t->field_28 : 0;
}

// @ 0x1015f460 exact
// Collect what is known about the induction variable defined by t.
IVCombineData::IVCombineData(Tuple *t)
{
    tuple = t;
    sym = (IVSym *)t->dst->sym;
    Tuple *blockTuple = sym->holder->record->blockTuple;
    field_8 = blockTuple;
    block = Tuple::FindBlock(blockTuple);
    field_10 = (~(sym->holder->record->flag->bits >> 14)) & 1;
    isLiveOut = LoptIsLoopLiveOut(t->dst) != 0;
    useCount = GoptListCount(sym->uses);
    field_18 = 0;
}
