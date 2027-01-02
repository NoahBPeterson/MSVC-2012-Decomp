// OpenMP lowering (omp.obj): single, with its copyprivate list.
#include "lowering_b241.h"
#include "context.h"

// @ 0x101d8dd0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?MakeTmpCall@Tuple@@SIPAV1@KVTupleType@@PAV1@EP6IX11@Z1@Z dead=0; conv ?IMetaGetNewCorsigBuilder@@YIPAUtagCORSIGBUILDER@@KH@Z dead=0,1; frame align on; reg _t$1 edi; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; prio _leaf$1 last; reg _scan$1 ecx; reg _before$1 edx; reg t481 ecx; reg t480 eax; spill _next$1; prio _next$1 first; cjoin _builder$15687 _skip$1; corder _first$1 < _each$1; corder _each$1 < _next$1; corder _next$1 < _skip$1
Tuple *OmpDoSingle(Tuple *t)
{
    Tuple *first = OmpFindNextInstr(t);
    tagBLKNEST *nest = OtlGetBlkNestNode(first);
    Tuple *end = nest->last;
    Tuple::Remove(t, 0);
    int copies = 0;
    Tuple *barrier = 0;
    Tuple *stop = end->next->prev;
    Tuple *scan = nest->parent->last;
    do
        scan = scan->prev;
    while (scan != stop && scan->opcode != 0x5ab);
    if (scan != stop) {
        barrier = scan;
        Tuple *before = scan->prev;
        if (before->kind == KindIntrinsic && IntrinsicOf(before) == 0x606)
            copies = 1;
    }
    Tuple *call = Tuple::MakeTmpCall(OpCall, g_103e81dc, Tuple::MakeUserAddr(OmpLibHelper(HelperSingleBegin, 0)), 0,
                                     Tuple::InsertBefore, first);
    OmpAddIntConstArg(call, g_103e81dc, copies);
    Tuple *skip = NewLabel();
    Tuple::InsertAfter(end, skip);
    Tuple *test = Tuple::MakeTmpCompare(OpCompare, g_103e81dc, call->dst, Tuple::MakeIntConst(g_103e81dc, 0),
                                        Tuple::InsertAfter, call);
    Tuple::MakeBranch(OpBranchIf, 1, skip, test->dst, test, Tuple::InsertAfter, test);
    if (!copies) {
        OmpMakeHelperCall(HelperSingleEnd, Tuple::InsertAfter, skip);
    } else {
        OmpLibHelper(HelperCopyPrivate, 0x8000000);
        Tuple *copy = OmpMakeHelperCall(HelperCopyPrivate, Tuple::InsertBefore, skip);
        int count = 0;
        tagSYMBOL *each = OmpLibHelper(HelperCopyPrivateCopy, 0);
        tagCORSIGBUILDER *builder;
        if (tlsContext.managed)
            builder = IMetaGetNewCorsigBuilder(0, 0);
        Tuple *close = barrier->prev->next;
        Tuple *next;
        for (Tuple *p = skip->next; p != close; p = next) {
            next = p->next;
            if (p->kind == KindIntrinsic) {
                if (IntrinsicOf(p) == 0x606) {
                    Tuple *leaf = p->src;
                    Tuple::UnlinkSrc(p, leaf);
                    Tuple::AppendSrc(copy, leaf);
                    SduMoveTreeBefore(end->next, leaf->sym->def);
                    Tuple::Remove(p, 0);
                    if (tlsContext.managed)
                        IMetaEncodeCorsig(builder, WvmGetCorsigFromLeafTuple(leaf));
                    count++;
                } else if (IntrinsicOf(p) == 0x607) {
                    Tuple::ChangeToCall(p, OpCall, Tuple::MakeUserAddr(each), 0);
                }
            }
        }
        OmpAddIntConstArg(copy, g_103e81dc, count);
        Tuple *done = NewLabel();
        Tuple::InsertAfter(barrier, done);
        Tuple::MakeBranch(OpJump, 0, done, 0, 0, Tuple::InsertBefore, skip);
        if (tlsContext.managed) {
            tagSYMBOL *symbol = OmpGetCallSymbolInfo(HelperCopyPrivate);
            OmpGetLibHelperMetadata(symbol, HelperCopyPrivate, count, IMetaGetCorsigFromCorsigBuilder(builder, 0));
            copy->helper = symbol;
        }
    }
    return first;
}
