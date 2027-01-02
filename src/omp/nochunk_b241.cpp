// OpenMP lowering (omp.obj): a static loop schedule without a chunk size. Each thread gets one range of the loop.
#include "lowering_b241.h"
#include "context.h"

static __forceinline tagSYM *ScheduleTemp(int size)
{
    return SymMakeUserVar(newname(1, size, 1, PoolZero, 4, 0));
}

// @ 0x101da4d0 forced frame align on; reg s715 eax; reg s716 ecx; reg s717 eax
void OmpStaticScheduleNoChunkSize(unsigned char cond, tagBLKNEST *nest, Tuple *start, Tuple *test, Tuple *step,
                                  Tuple *body, tagBLKNEST *inner, Tuple *end, tagSYM *index, tagSYM *initial,
                                  tagSYM *limit, tagSYM *increment, int size, int convert)
{
    tlsContext.tls_108c0 = 0;
    tagSYM *lower = ScheduleTemp(size);
    tagSYM *upper = ScheduleTemp(size);
    tagSYM *outer = nest->first->locals;
    *(tagSYM **)&(*(tagSYM **)&tlsContext.tls_108c0->type)->type = outer;
    SetLocals(nest->first, tlsContext.tls_108c0);
    SetLocals(nest->last, tlsContext.tls_108c0);
    OMPHELPER_ENUM helper = (OMPHELPER_ENUM)(HelperStaticNoChunk + (size != 4));
    OmpLibHelper(helper, 0x8000000);
    Tuple *call = OmpMakeHelperCall(helper, Tuple::InsertBefore, start);
    OmpAddSymAddrArg(call, upper);
    OmpAddSymAddrArg(call, lower);
    OmpAddIntConstArg(call, g_103e81dc, cond == 4 ? 1i64 : 0i64);
    OmpAddSymArg(call, increment);
    OmpAddSymArg(call, limit);
    OmpAddSymArg(call, initial);

    Tuple *where = step->prev;
    Tuple *value = Tuple::MakeSymSimple(lower);
    if (convert)
        RdrAddCvts(&value, index->type, &where);
    Tuple *assign = Tuple::MakeUnary(OpAssign, index->type, Tuple::MakeSymSimple(index), value,
                                     Tuple::InsertAfter, where);
    Tuple::MakeBranch(OpJump, 0, test, 0, 0, Tuple::InsertBefore, step);

    where = step;
    value = Tuple::MakeSymSimple(increment);
    if (convert)
        RdrAddCvts(&value, index->type, &where);
    unsigned long opcode = cond == 4 ? OpAdd : OpSub;
    value = Tuple::MakeTmpBinary(opcode, index->type, Tuple::MakeSymSimple(index), value,
                                 Tuple::InsertAfter, where);
    Tuple::MakeUnary(OpAssign, index->type, Tuple::MakeSymSimple(index), value->dst, Tuple::InsertAfter, value);

    where = test;
    value = Tuple::MakeSymSimple(index);
    if (convert)
        RdrAddCvts(&value, upper->type, &where);
    value = Tuple::MakeTmpCompare(OpCompare, upper->type, value, Tuple::MakeSymSimple(upper),
                                  Tuple::InsertAfter, where);
    Tuple::MakeBranch(OpBranchIf, cond, body, value->dst, value, Tuple::InsertAfter, value);
    Tuple::MakeBranch(OpJump, 0, step, 0, 0, Tuple::InsertBefore, body);

    if (inner) {
        Tuple *skip = NewLabel();
        Tuple::InsertAfter(inner->last, skip);
        value = Tuple::MakeTmpCompare(OpCompare, upper->type, Tuple::MakeSymSimple(upper),
                                      Tuple::MakeSymSimple(limit), Tuple::InsertBefore, inner->first);
        Tuple::MakeBranch(OpBranchIf, 2, skip, value->dst, value, Tuple::InsertAfter, value);
        if (tlsContext.optimizing && !FWvmSafe.value) {
            value = Tuple::MakeTmpCompare(OpCompare, lower->type, Tuple::MakeSymSimple(lower),
                                          Tuple::MakeSymSimple(upper), Tuple::InsertBefore, assign);
            Tuple::MakeBranch(OpBranchIf, cond, skip, value->dst, value, Tuple::InsertAfter, value);
        }
    }
    OmpMakeHelperCall(HelperStaticEnd, Tuple::InsertBefore, end);
}
