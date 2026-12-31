// Small queries of loop unrolling: renaming secondary induction variables, equal symbols, the linear test.
#include "symbol.h"
#include "tuple.h"

struct tagLOOP;
struct tagSEC {
    int field_0[3];
    int field_c;
    int field_10;
};
enum LUR_ANALYSIS_RESULT {};

int LurLinearTestWithAnalysis(tagLOOP *loop, Tuple *t, __int64 *value, LUR_ANALYSIS_RESULT *result, Tuple **test);

// @ 0x1008a5c0 forced 0,1,3,4,2
int LurCanRenameSecondaryIV(tagSEC *sec)
{
    if (sec->field_c || sec->field_10)
        return 1;
    return 0;
}

// @ 0x1008ab20 forced 0,3,4,1,2
int LurSymsEqual(tagSYM *a, tagSYM *b)
{
    if (a->field_c_int == b->field_c_int && a->offset == b->offset)
        return 1;
    return 0;
}

// @ 0x10088850 exact
int LurLinearTest(tagLOOP *loop, Tuple *t, __int64 *value)
{
    LUR_ANALYSIS_RESULT result;
    Tuple *test;
    return LurLinearTestWithAnalysis(loop, t, value, &result, &test);
}

struct tagLOOPBLOCK { char pad_0[0xac]; tagLOOP *loop; };
struct LoopExit { int field_0; LoopExit *next; };
struct LoopExits { char pad_0[0x24]; LoopExit *exits; };
int LgIsParentLoop(tagLOOP *inner, tagLOOP *outer);

// What a duplicated instruction carries back to the tuple it was copied from.
struct DupTuple {
    char pad_0[0x26];
    unsigned char flags_26;                       // bit 0: a duplicate
    char pad_27[5];
    Tuple *original;
};

// @ 0x101730c0 forced 0,4,1,2,3,5
void LurTieDupToOriginal(Tuple *dup, Tuple *orig)
{
    while (dup) {
        if (dup->flags & TUPLE_IS_INSTR) {
            ((DupTuple *)dup)->flags_26 |= 1;
            ((DupTuple *)dup)->original = orig;
        }
        orig = orig->next;
        dup = dup->next;
    }
}

// @ 0x1004ab30 forced 0,2,3,1
int LurIsInstrInLoop(tagLOOP *loop, Tuple *t)
{
    if (t->kind == 0x17)
        return 0;
    return LgIsParentLoop(((tagLOOPBLOCK *)t->field_2c)->loop, loop);
}

// @ 0x10087150 forced 0,3,4,1,2,6,7,5
int LurMultipleExits(tagLOOP *loop)
{
    int count = 0;
    for (LoopExit *e = ((LoopExits *)loop)->exits; e; e = e->next)
        if (++count > 1)
            return 1;
    return 0;
}
