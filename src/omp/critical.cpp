// build: /GS
// OpenMP lowering (omp.obj): a critical section becomes a call to the library's lock helper, fenced on both
// sides, and a matching unlock call after the end of the block. In a file of its own so that OmpMakeHelperCall
// stays a call.
#include "tuple.h"

struct tagSYMBOL;
struct tagSYM {
    TupleType type;
    char field_4[0x14];
    Tuple *def;                 // +0x18, the tuple that computes it
};

struct tagBLKNEST {
    char field_0[0x10];
    Tuple *first, *last;
};
enum OMPHELPER_ENUM { EnterCritical = 4, LeaveCritical = 0x10 };
tagSYMBOL *OmpLibHelper(OMPHELPER_ENUM, unsigned long);
Tuple *OmpMakeHelperCall(OMPHELPER_ENUM, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
void OmpAddSymArg(Tuple *, tagSYM *);
Tuple *OmpFindNextInstr(Tuple *t);
tagBLKNEST *OtlGetBlkNestNode(Tuple *t);
extern TupleType g_103e81e0;

// @ 0x101d7f10 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; reg t233 eax; reg t231 ecx
Tuple *OmpDoCritical(Tuple *t)
{
    Tuple *next = OmpFindNextInstr(t);
    Tuple *end = OtlGetBlkNestNode(next)->last;
    tagSYM *lock = t->src->sym->def->src->sym;
    Tuple *call = Tuple::ChangeToCall(t, 0x545, Tuple::MakeUserAddr(OmpLibHelper(EnterCritical, 0)), 0);
    Tuple::MakeIntrinsic(0ul, g_103e81e0, 0, 0, 0, 0, 0, 0x218, Tuple::InsertBefore, call);
    Tuple::MakeIntrinsic(0ul, g_103e81e0, 0, 0, 0, 0, 0, 0x5f9, Tuple::InsertAfter, call);
    OmpAddSymArg(OmpMakeHelperCall(LeaveCritical, Tuple::InsertAfter, end), lock);
    return next;
}
