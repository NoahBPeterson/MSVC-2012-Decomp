// OpenMP lowering (omp.obj): single, with its copyprivate list.
#include "lowering_b241.h"

// @ 0x101d8dd0 open 86% regalloc: aligned frame and dead arguments forced; the original has t in edi, first in ebx, nest in esi, spills next and leaf in the second loop and aligns the call of MakeUserAddr (push ecx); 86 of 262 differ, fit found nothing
Tuple *OmpDoSingle(Tuple *t)
{
    Tuple *first = OmpFindNextInstr(t);
    tagBLKNEST *nest = OtlGetBlkNestNode(first);
    Tuple *end = nest->last;
    Tuple::Remove(t, 0);
    int copies = 0;
    Tuple *barrier = 0;
    Tuple *stop = end->next->prev;
    Tuple *p = nest->parent->last;
    for (;;) {
        p = p->prev;
        if (p == stop)
            break;
        if (p->opcode == 0x5ab) {
            barrier = p;
            if (p->prev->kind == KindIntrinsic && IntrinsicOf(p->prev) == 0x606)
                copies = 1;
            break;
        }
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
        if (tls_123f4)
            builder = IMetaGetNewCorsigBuilder(0, 0);
        Tuple *stop = barrier->prev->next;
        Tuple *next;
        for (Tuple *p = skip->next; p != stop; p = next) {
            next = p->next;
            if (p->kind == KindIntrinsic) {
                if (p->intrinNum == 0x606) {
                    Tuple *leaf = p->src;
                    Tuple::UnlinkSrc(p, leaf);
                    Tuple::AppendSrc(copy, leaf);
                    SduMoveTreeBefore(end->next, leaf->sym->def);
                    Tuple::Remove(p, 0);
                    if (tls_123f4)
                        IMetaEncodeCorsig(builder, WvmGetCorsigFromLeafTuple(leaf));
                    count++;
                } else if (p->intrinNum == 0x607) {
                    Tuple::ChangeToCall(p, OpCall, Tuple::MakeUserAddr(each), 0);
                }
            }
        }
        OmpAddIntConstArg(copy, g_103e81dc, count);
        Tuple *done = NewLabel();
        Tuple::InsertAfter(barrier, done);
        Tuple::MakeBranch(OpJump, 0, done, 0, 0, Tuple::InsertBefore, skip);
        if (tls_123f4) {
            tagSYMBOL *symbol = OmpGetCallSymbolInfo(HelperCopyPrivate);
            OmpGetLibHelperMetadata(symbol, HelperCopyPrivate, count, IMetaGetCorsigFromCorsigBuilder(builder, 0));
            copy->helper = symbol;
        }
    }
    return first;
}
