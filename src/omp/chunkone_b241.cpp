// OpenMP lowering (omp.obj): a static loop schedule with chunks of one iteration. The runtime gives a thread its first
// iteration, the distance to the next one and their number.
#include "lowering_b241.h"

struct ThreadState {
    char field_0[0xdca0];
    TupleType addressType;
};
extern __declspec(thread) ThreadState tls_0;

static __forceinline tagSYM *ScheduleTemp(int size)
{
    return SymMakeUserVar(newname(1, size, 1, PoolZero, 4, 0));
}

// @ 0x101da080 forced frame align on; reg s638 eax
void OmpStaticScheduleChunkSizeOne(unsigned char cond, tagBLKNEST *nest, Tuple *start, Tuple *test, Tuple *step,
                                   Tuple *body, tagBLKNEST *inner, Tuple *end, tagSYM *index, tagSYM *initial,
                                   tagSYM *limit, tagSYM *increment, int size, int convert)
{
    tls_108c0 = 0;
    tagSYM *count = ScheduleTemp(size);
    tagSYM *temps = tls_108c0;
    tagSYM *lower = ScheduleTemp(size);
    tagSYM *stride = ScheduleTemp(size);
    temps->next = nest->first->locals;
    SetLocals(nest->first, tls_108c0);
    SetLocals(nest->last, tls_108c0);
    OMPHELPER_ENUM helper = (OMPHELPER_ENUM)(HelperStaticChunkOne + (size != 4));
    OmpLibHelper(helper, 0x8000000);
    Tuple *call = OmpMakeHelperCall(helper, Tuple::InsertBefore, start);
    OmpAddIntConstArg(call, tls_0.addressType, 0);
    OmpAddSymAddrArg(call, stride);
    OmpAddSymAddrArg(call, lower);
    OmpAddIntConstArg(call, tls_0.addressType, 0);
    OmpAddSymAddrArg(call, count);
    OmpAddIntConstArg(call, count->type(), 1);
    OmpAddSymArg(call, increment);
    OmpAddSymArg(call, limit);
    OmpAddSymArg(call, initial);

    Tuple *loop = NewLabel();
    Tuple::InsertBefore(step, loop);
    Tuple::MoveBefore(body, step);
    Tuple::MakeBranch(OpJump, 0, test, 0, 0, Tuple::InsertBefore, loop);
    Tuple *value = Tuple::MakeTmpBinary(OpSub, count->type(), Tuple::MakeSymSimple(count),
                                        Tuple::MakeIntConst(count->type(), 1), Tuple::InsertAfter, loop);
    Tuple::MakeUnary(OpAssign, count->type(), Tuple::MakeSymSimple(count), value->dst, Tuple::InsertAfter, value);

    Tuple *where = test;
    value = Tuple::MakeSymSimple(lower);
    if (convert)
        RdrAddCvts(&value, index->type(), &where);
    Tuple::MakeUnary(OpAssign, index->type(), Tuple::MakeSymSimple(index), value, Tuple::InsertAfter, where);
    value = Tuple::MakeTmpCompare(OpCompare, count->type(), Tuple::MakeSymSimple(count),
                                  Tuple::MakeIntConst(count->type(), 0), Tuple::InsertAfter, test);
    Tuple::MakeBranch(OpBranchIf, 1, body, value->dst, value, Tuple::InsertAfter, value);

    if (inner) {
        Tuple::MoveAfter(inner->last, body);
        Tuple::MoveBefore(inner->first, step);
        Tuple *skip = NewLabel();
        Tuple::InsertAfter(inner->last, skip);
        value = Tuple::MakeTmpCompare(OpCompare, lower->type(), Tuple::MakeSymSimple(lower),
                                      Tuple::MakeSymSimple(limit), Tuple::InsertBefore, inner->first);
        Tuple::MakeBranch(OpBranchIf, 2, skip, value->dst, value, Tuple::InsertAfter, value);
        Tuple::MakeBranch(OpJump, 0, body, 0, 0, Tuple::InsertBefore, inner->last);
        where = inner->first->prev;
        value = Tuple::MakeSymSimple(increment);
        if (convert)
            RdrAddCvts(&value, index->type(), &where);
        unsigned long opcode = cond == 4 ? OpAdd : OpSub;
        value = Tuple::MakeTmpBinary(opcode, index->type(), Tuple::MakeSymSimple(index), value,
                                     Tuple::InsertAfter, where);
        Tuple::MakeUnary(OpAssign, index->type(), Tuple::MakeSymSimple(index), value->dst, Tuple::InsertAfter, value);
    }
    value = Tuple::MakeTmpBinary(OpAdd, lower->type(), Tuple::MakeSymSimple(lower), Tuple::MakeSymSimple(stride),
                                 Tuple::InsertBefore, body);
    Tuple::MakeUnary(OpAssign, lower->type(), Tuple::MakeSymSimple(lower), value->dst, Tuple::InsertAfter, value);
    Tuple::MakeBranch(OpJump, 0, loop, 0, 0, Tuple::InsertBefore, body);
    OmpMakeHelperCall(HelperStaticEnd, Tuple::InsertBefore, end);
}
