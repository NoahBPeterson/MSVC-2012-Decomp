// build: ltcg
// omp.obj: OmpDoOrdered, with Tuple::Remove's body in the file: Remove never reads its second argument, so the
// whole-program link leaves edx alone at the call (pass 10, rule R).
#include "tuple.h"

struct tagBLKNEST {
    char pad[0x14];
    Tuple *field_14;
};
enum OMPHELPER_ENUM { OMPH_MIN = 0 };
typedef void(__fastcall *OmpInsertFn)(Tuple *, Tuple *);
Tuple *__fastcall OmpMakeHelperCall(OMPHELPER_ENUM helper, OmpInsertFn where, Tuple *t);
Tuple *__fastcall OmpFindNextInstr(Tuple *t);
tagBLKNEST *__fastcall OtlGetBlkNestNode(Tuple *t);

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x101d7cc0 forced frame align pad
Tuple *__fastcall OmpDoBarrier(Tuple *t)
{
    Tuple *call = OmpMakeHelperCall(OMPH_MIN, Tuple::InsertBefore, t);
    Tuple::Remove(t, 0);
    return call->next;
}

// @ 0x101d86d0 exact
Tuple *__fastcall OmpDoOrdered(Tuple *t)
{
    Tuple *next = OmpFindNextInstr(t);
    tagBLKNEST *nest = OtlGetBlkNestNode(next);
    Tuple *marker = (Tuple *)nest->field_14;
    Tuple::Remove(t, 0);
    Tuple *enter = OmpMakeHelperCall((OMPHELPER_ENUM)0x13, Tuple::InsertBefore, next);
    OmpMakeHelperCall((OMPHELPER_ENUM)0x14, Tuple::InsertAfter, marker);
    return next;
}
