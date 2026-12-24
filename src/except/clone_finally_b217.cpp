// SehCloneFinally (except.obj): a second copy of a __finally's body for the way out of the try that is not an exception.
#include "accessors.h"
#include "seh_b217.h"

CHECKED_READ(intrinsic)
CHECKED_READ(dst)
CHECKED_READ(next)
CHECKED_READ(sym)
CHECKED_READ(finallyStart)

// The thread's compiler state, seen from offset 8 as the original reaches it.
struct ThreadState8 {
    char pad_0[0x10734];
    int pogoMode;                       // tls_1073c
};
extern __declspec(thread) ThreadState8 tls_8;

void PogoValTupCopy(Tuple *from, Tuple *to);

static __forceinline int ProfileMode()
{
    ThreadState8 *state = &tls_8;
    __assume(state != 0);
    return state->pogoMode;
}

// Kinds 1 and 2: a register. The mask is kept as a value, as in the original.
static __forceinline int IsRegister(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10225950 forced frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
Tuple *SehCloneFinally(Tuple *t)
{
    tagSEHINFO *info = t->info;
    Tuple *before = t->prev;
    before->next = 0;
    Tuple *copy = Tuple::CopyUniqueList(Read_next(Read_finallyStart(info)), 0);
    if (ProfileMode())
        PogoValTupCopy(info->finallyStart->next, copy);
    before->next = t;

    int depth = 0;
    Tuple *next;
    for (Tuple *instr = copy; instr; instr = next) {
        next = instr->next;
        switch (instr->opcode) {
        case 0x571:
            if (depth)
                depth++;
            break;
        case 0x56f:
            depth++;
            break;
        case 0x56e:
            if (depth)
                depth--;
            break;
        case 0x553:
            // AbnormalTermination() of this __finally is 0 in the copy.
            if (!depth && Read_intrinsic(instr) == 0xd7) {
                if (Read_dst(instr)) {
                    Tuple *move = Tuple::MakeUnary(0x510, instr->type, Tuple::Copy(instr->dst, (tagMEMPOOL)0),
                                                   Tuple::MakeIntConst(instr->type, 0), Tuple::InsertBefore, instr);
                    if (IsRegister(move->dst) && move->dst->sym->def)
                        Read_sym(Read_dst(move))->def = move;
                }
                Tuple::Remove(instr, 0);
            }
            break;
        }
    }
    Tuple *last = copy;
    do {
        next = last->next;
        if (next)
            last = next;
    } while (next);
    Tuple *mark = Tuple::MakePragma(0x5a8);
    last->next = mark;
    mark->prev = last;
    Tuple::InsertListAfter(t, copy, 0);
    mark = Tuple::MakePragma(0x5a7);
    Tuple::InsertBefore(copy, mark);
    return mark;
}
