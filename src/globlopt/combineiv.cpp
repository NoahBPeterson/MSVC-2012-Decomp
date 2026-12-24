// Combining two induction variables whose difference is a constant.
#include "tuple.h"

struct tagLOOP;
struct tagFUNC;
struct tagSYM;
Tuple *__fastcall LoptDiffToConst(Tuple *a, Tuple *b, unsigned char c1, unsigned char c2);
unsigned char __fastcall LoptCombineInterf(Tuple *a, Tuple *b, Tuple *c);
void __fastcall LoptReplaceInductionVariable(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *diff, int *count);
void __fastcall LoptAddScratch(Tuple *t);
Tuple *__fastcall LoptGetCandidate();

struct IVTuple {
    char pad[0x25];
    unsigned char flag25;
    char pad2[0xa];
    Tuple *field_30;
    Tuple *field_34;
};
struct IVCombineData {
    IVTuple *tuple;
    tagSYM *sym;
    Tuple *field_8;
    void *block;
    unsigned char field_10;
    unsigned char isLiveOut;
    int useCount;
    unsigned char field_18;
};

// @ 0x10159d70 forced 0,3,4,5,6,9,2,7,8,10,1; frame align pad; counts entry=1000 bi@49.0=0:0:0 fill; speed off; reg t241 edx
bool __fastcall LoptCombineInductionVariablesConstantDiff(tagLOOP *loop, tagFUNC *func,
    IVCombineData &a, IVCombineData &b, bool flag)
{
    Tuple *diff = LoptDiffToConst(b.tuple->field_30, a.tuple->field_30,
                                  b.tuple->flag25 == 0x10, a.tuple->flag25 == 0x10);
    if (!diff || b.isLiveOut || b.field_10)
        return false;
    IVTuple *replaced = b.tuple;
    if (LoptCombineInterf(replaced->field_34, a.field_8, b.field_8))
        return false;
    LoptReplaceInductionVariable(loop, (Tuple *)replaced, (Tuple *)a.tuple,
                                 diff, &a.useCount);
    b.field_18 = 1;
    if (flag) {
        LoptAddScratch((Tuple *)a.tuple);
        while (Tuple *candidate = LoptGetCandidate())
            LoptAddScratch(candidate);
    }
    return true;
}
