// OpenMP lowering (omp.obj): a dynamic, guided or runtime loop schedule. The runtime hands out ranges of the loop until
// none is left.
#include "lowering_b241.h"
#include "context.h"

static __forceinline tagSYM *ScheduleTemp(int size)
{
    return SymMakeUserVar(newname(1, size, 1, PoolZero, 4, 0));
}

// @ 0x101d90c0 forced frame align on; conv ?MakeTmpCall@Tuple@@SIPAV1@KVTupleType@@PAV1@EP6IX11@Z1@Z dead=0
void OmpDynamicSchedule(int flags, unsigned char cond, tagBLKNEST *nest, Tuple *start, Tuple *test, Tuple *step,
                        Tuple *body, Tuple *, Tuple *, tagBLKNEST *inner, tagSYM *index, tagSYM *initial,
                        tagSYM *limit, tagSYM *increment, tagSYM *chunk, __int64 chunkSize, int size, int convert)
{
    int kind = flags & 0xf;
    int schedule = kind;
    int ordered = flags & 0x2000;
    if (ordered)
        schedule |= 0x10;
    if (flags & 0x4000) {
        schedule |= 0x20;
    } else if (kind == 2 || kind == 3) {
        chunkSize = 1;
        schedule |= 0x20;
    }
    if (cond == 4)
        schedule |= 0x40;
    int single = !chunk && chunkSize == 1 && (kind == 2 || kind == 1);

    tlsContext.tls_108c0 = 0;
    tagSYM *upper = ScheduleTemp(size);
    tagSYM *temps = tlsContext.tls_108c0;
    tagSYM *lower = ScheduleTemp(size);
    temps->next = nest->first->locals;
    SetLocals(nest->first, tlsContext.tls_108c0);
    SetLocals(nest->last, tlsContext.tls_108c0);
    Tuple *call = OmpMakeHelperCall(size == 4 ? HelperDynamicInit : HelperDynamicInit64, Tuple::InsertBefore, start);
    if (chunk)
        OmpAddSymArg(call, chunk);
    else
        OmpAddIntConstArg(call, increment->type(), chunkSize);
    OmpAddSymArg(call, increment);
    OmpAddSymArg(call, limit);
    OmpAddSymArg(call, initial);
    OmpAddIntConstArg(call, g_103e81dc, schedule);

    Tuple *loop = NewLabel();
    Tuple::InsertBefore(step, loop);
    Tuple::MoveBefore(body, step);
    tagSYMBOL *advance = OmpLibHelper(size == 4 ? HelperDynamicNext : HelperDynamicNext64, 0x8000000);
    call = Tuple::MakeTmpCall(OpCall, g_103e81dc, Tuple::MakeUserAddr(advance), 0, Tuple::InsertAfter, loop);
    OmpAddSymAddrArg(call, upper);
    OmpAddSymAddrArg(call, lower);
    Tuple *value = Tuple::MakeTmpCompare(OpCompare, g_103e81dc, call->dst, Tuple::MakeIntConst(g_103e81dc, 0),
                                         Tuple::InsertAfter, call);
    Tuple *branch = Tuple::MakeBranch(OpBranchIf, 1, body, value->dst, value, Tuple::InsertAfter, value);

    if (inner) {
        Tuple *skip = NewLabel();
        Tuple::InsertAfter(inner->last, skip);
        value = Tuple::MakeTmpCompare(OpCompare, upper->type(), Tuple::MakeSymSimple(upper),
                                      Tuple::MakeSymSimple(limit), Tuple::InsertBefore, inner->first);
        Tuple::MakeBranch(OpBranchIf, 2, skip, value->dst, value, Tuple::InsertAfter, value);
        if (tlsContext.optimizing && !FWvmSafe.value) {
            Tuple *entry = NewLabel();
            Tuple::InsertAfter(branch, entry);
            call = Tuple::MakeTmpCall(OpCall, g_103e81dc, Tuple::MakeUserAddr(advance), 0, Tuple::InsertBefore, loop);
            OmpAddSymAddrArg(call, upper);
            OmpAddSymAddrArg(call, lower);
            value = Tuple::MakeTmpCompare(OpCompare, g_103e81dc, call->dst, Tuple::MakeIntConst(g_103e81dc, 0),
                                          Tuple::InsertAfter, call);
            value = Tuple::MakeBranch(OpBranchIf, 1, skip, value->dst, value, Tuple::InsertAfter, value);
            Tuple::MakeBranch(OpJump, 0, entry, 0, 0, Tuple::InsertAfter, value);
        }
    }

    Tuple *where = test->prev;
    value = Tuple::MakeSymSimple(lower);
    if (convert)
        RdrAddCvts(&value, index->type(), &where);
    Tuple::MakeUnary(OpAssign, index->type(), Tuple::MakeSymSimple(index), value, Tuple::InsertAfter, where);
    if (!single) {
        if (tlsContext.optimizing && !FWvmSafe.value && !convert)
            Tuple::InsertBefore(test, OmpMakeInnerLoopAssume(cond, index, upper));
        where = test;
        value = Tuple::MakeSymSimple(index);
        if (convert)
            RdrAddCvts(&value, upper->type(), &where);
        value = Tuple::MakeTmpCompare(OpCompare, upper->type(), value, Tuple::MakeSymSimple(upper),
                                      Tuple::InsertAfter, where);
        Tuple::MakeBranch(OpBranchIf, cond, loop, value->dst, value, Tuple::InsertAfter, value);
    } else {
        Tuple::MakeBranch(OpJump, 0, loop, 0, 0, Tuple::InsertBefore, body);
    }
    if (!single || inner) {
        where = single ? inner->first : body;
        where = where->prev;
        value = Tuple::MakeSymSimple(increment);
        if (convert)
            RdrAddCvts(&value, index->type(), &where);
        unsigned long opcode = cond == 4 ? OpAdd : OpSub;
        value = Tuple::MakeTmpBinary(opcode, index->type(), Tuple::MakeSymSimple(index), value,
                                     Tuple::InsertAfter, where);
        Tuple::MakeUnary(OpAssign, index->type(), Tuple::MakeSymSimple(index), value->dst, Tuple::InsertAfter, value);
    }
    if (!single)
        Tuple::MakeBranch(OpJump, 0, test, 0, 0, Tuple::InsertBefore, body);
    if (ordered)
        OmpMakeHelperCall(HelperOrderedEnd, Tuple::InsertAfter, step);
}
