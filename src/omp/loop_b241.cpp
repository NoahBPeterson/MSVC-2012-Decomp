// OpenMP lowering (omp.obj): for. Reads the loop's description off the construct and lets the schedule do the rest.
#include "lowering_b241.h"

void OmpStaticScheduleNoChunkSize(unsigned char, tagBLKNEST *, Tuple *, Tuple *, Tuple *, Tuple *, tagBLKNEST *, Tuple *,
                                  tagSYM *, tagSYM *, tagSYM *, tagSYM *, int, int);
void OmpStaticScheduleChunkSizeOne(unsigned char, tagBLKNEST *, Tuple *, Tuple *, Tuple *, Tuple *, tagBLKNEST *,
                                   Tuple *, tagSYM *, tagSYM *, tagSYM *, tagSYM *, int, int);
void OmpStaticSchedule(unsigned char, tagBLKNEST *, Tuple *, Tuple *, Tuple *, Tuple *, tagBLKNEST *, Tuple *,
                       tagSYM *, tagSYM *, tagSYM *, tagSYM *, tagSYM *, __int64, int, int);
void OmpDynamicSchedule(int, unsigned char, tagBLKNEST *, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                        tagBLKNEST *, tagSYM *, tagSYM *, tagSYM *, tagSYM *, tagSYM *, __int64, int, int);
// The state of the thread, reached through a pointer to its offset 8.
struct ThreadState {
    char field_0[0xdcb4];
    int line;
};
extern __declspec(thread) ThreadState tls_8;

// The leaf of a list after this one.
static __forceinline Tuple *Next(Tuple *leaf)
{
    __assume(leaf != 0);
    return leaf->next;
}
static __forceinline tagSYM *VariableOf(Tuple *leaf)
{
    return leaf->sym->def->src->sym;
}

// @ 0x101d81b0 open 90%
Tuple *OmpDoLoop(Tuple *t)
{
    Tuple *leaf = t->src;
    tagSYM *chunk = 0;
    __int64 chunkSize = 0;
    unsigned flags = leaf->sym->def->src->field_28;
    int hasChunk = (flags >> 14) & 1;
    if (hasChunk) {
        Tuple *def = leaf->next->sym->def->src;
        if (def->kind == 2)
            chunk = def->sym;
        else
            chunkSize = def->value;
    }
    unsigned char cond, skipCond;
    int inclusive;
    switch (flags & 0x30) {
    case 0:
        skipCond = 6;
        cond = 4;
        inclusive = 1;
        break;
    case 0x10:
        cond = 4;
        skipCond = 4;
        inclusive = 0;
        break;
    case 0x20:
        skipCond = 5;
        cond = 3;
        inclusive = 1;
        break;
    default:
        skipCond = 3;
        cond = 3;
        inclusive = 0;
        break;
    }
    leaf = leaf->next;
    tagSYM *index = VariableOf(leaf->next);
    leaf = leaf->next;
    tagSYM *increment = VariableOf(leaf->next);
    leaf = leaf->next;
    tagSYM *limit = VariableOf(leaf->next);
    tagSYM *initial = VariableOf(leaf->next->next);
    int size = (unsigned short)increment->typeBits & 0xfff;
    int convert = ((unsigned short)index->typeBits & 0xfff) != size;

    Tuple *marker = t;
    do {
        marker = marker->next;
    } while (marker->opcode != 0x598);
    tagBLKNEST *loopNest = OtlGetBlkNestNode(marker);
    Tuple *last = loopNest->last;
    tagBLKNEST *nest = loopNest->parent;
    Tuple *start = nest->first;
    Tuple *nestLast = nest->last;
    Tuple *skip = NewLabel();
    Tuple::InsertAfter(nestLast, skip);
    Tuple *value = Tuple::MakeTmpCompare(OpCompare, initial->type(), Tuple::MakeSymSimple(initial),
                                         Tuple::MakeSymSimple(limit), Tuple::InsertBefore, start);
    Tuple::MakeBranch(OpBranchIf, skipCond, skip, value->dst, value, Tuple::InsertAfter, value);
    if (inclusive) {
        unsigned long opcode = cond == 4 ? OpSub : OpAdd;
        value = Tuple::MakeTmpBinary(opcode, limit->type(), Tuple::MakeSymSimple(limit),
                                     Tuple::MakeIntConst(limit->type(), 1), Tuple::InsertBefore, start);
        Tuple::MakeUnary(OpAssign, limit->type(), Tuple::MakeSymSimple(limit), value->dst, Tuple::InsertAfter, value);
    }

    Tuple *body = marker->prev;
    Tuple::MoveAfter(last, body);
    Tuple *step = OmpFindNextInstr(marker);
    Tuple::MoveBefore(marker, step);
    Tuple *test = NewLabel();
    Tuple::InsertBefore(marker, test);
    tagBLKNEST *inner;
    Tuple *end;
    if (flags & 0x800) {
        Tuple *pragma = OmpFindNextInstr(body);
        Tuple *first = OmpFindNextInstr(pragma);
        inner = OtlGetBlkNestNode(first);
        pragma->field_28 = 1;
        Tuple::MoveAfter(first, pragma);
        pragma = Tuple::MakePragma(0x5ae);
        pragma->field_28 = 0;
        Tuple::InsertBefore(inner->last, pragma);
        end = inner->last->next;
    } else {
        end = body->next;
        inner = 0;
    }
    ThreadState *state = &tls_8;
    __assume(state != 0);
    state->line = t->line;
    start = t->next;
    SduRemoveNoEffect(t, 1);
    if ((flags & 0xf) == 1 && !(flags & 0x2000)) {
        if (!hasChunk)
            OmpStaticScheduleNoChunkSize(cond, nest, start, test, step, body, inner, end, index, initial, limit,
                                         increment, size, convert);
        else if (chunkSize == 1)
            OmpStaticScheduleChunkSizeOne(cond, nest, start, test, step, body, inner, end, index, initial, limit,
                                          increment, size, convert);
        else
            OmpStaticSchedule(cond, nest, start, test, step, body, inner, end, index, initial, limit, increment, chunk,
                              chunkSize, size, convert);
    } else {
        OmpDynamicSchedule(flags, cond, nest, start, test, step, body, end, 0, inner, index, initial, limit, increment,
                           chunk, chunkSize, size, convert);
    }
    return marker->next;
}
