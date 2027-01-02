// OpenMP lowering (omp.obj): copyin. The threads other than the master copy the listed variables from it.
#include "lowering_b241.h"
#include "context.h"

static __forceinline unsigned short IntrinOf(Tuple *t)
{
    unsigned short number = t->intrinNum;
    __assume(t != 0);
    return number;
}

// @ 0x101d7cf0 forced frame align pad; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?MakeTmpCall@Tuple@@SIPAV1@KVTupleType@@PAV1@EP6IX11@Z1@Z dead=0; reg _sym$1#1 edx; spill _stop$1#2; order 0 4 < 7; order 4 3 < 1
Tuple *OmpDoCopyIn(Tuple *t, Tuple *parallel)
{
    int count = 0;
    tagSYM *temps;
    tagBLKNEST *nest = OtlGetBlkNestNode(OmpFindNextInstr(parallel));
    Tuple *first = OmpFindNextInstr(t);
    Tuple *end = OtlGetBlkNestNode(first)->last;
    Tuple::Remove(t, 0);
    Tuple *call = Tuple::MakeTmpCall(OpCall, g_103e81dc, Tuple::MakeUserAddr(OmpLibHelper(HelperCopyInTest, 0)), 0,
                                     Tuple::InsertBefore, first);
    Tuple *skip = NewLabel();
    Tuple::InsertAfter(end, skip);
    Tuple *test = Tuple::MakeTmpCompare(OpCompare, g_103e81dc, call->dst, Tuple::MakeIntConst(g_103e81dc, 0),
                                        Tuple::InsertAfter, call);
    Tuple::MakeBranch(OpBranchIf, 1, skip, test->dst, test, Tuple::InsertAfter, test);
    OmpMakeHelperCall(HelperFlush, Tuple::InsertAfter, skip);
    tlsContext.tls_108c0 = 0;
    Tuple *stop = end->next;
    Tuple *next;
    for (Tuple *p = first; p != stop; p = next) {
        next = p->next;
        if (p->kind == KindIntrinsic && IntrinOf(p) == 0x605) {
            Tuple *use = 0;
            count++;
            Tuple *def = p->src->sym->def;
            def->opcode = MapOpcode(OpAssign);
            tagSYMBOL *sym = newname(iltype(def->src->type), 8, 1, PoolZero, 4, 0);
            Tuple *var = Tuple::MakeUserVar(sym);
            Tuple::ReplaceDst(def, def->dst, var);
            SduMoveTreeBefore(parallel, def);
            if (tlsContext.managed) {
                tagCORSIG *signature = WvmGetCorsigFromLeafTuple(def->src);
                sym->flags |= 0x2000000;
                sym->signature = signature;
            }
            if (count == 1)
                temps = tlsContext.tls_108c0;
            Tuple *user = Tuple::FindUse(p, &use);
            Tuple::ReplaceSrc(user, use, var);
            Tuple::Remove(p, 0);
        }
    }
    *(tagSYM **)&temps->type = nest->parent->first->locals;
    nest->parent->first->locals = tlsContext.tls_108c0;
    nest->parent->last->locals = tlsContext.tls_108c0;
    return first;
}
