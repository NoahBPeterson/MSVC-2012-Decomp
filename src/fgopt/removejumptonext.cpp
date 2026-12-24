// build: ltcg
// Removing a jump whose target is the next instruction.
#include "tuple.h"

#pragma pack(push, 1)
struct JumpLabel {
    char field_0[0x37];
    Tuple *target;
    char field_3b[4];
    int field_3f;
};
#pragma pack(pop)

struct JumpState {
    char field_0[0x1073c];
    int profile;
};
__declspec(thread) JumpState tls_0;
void __fastcall FgRemoveBranch(Tuple *);
void __fastcall PogoTupCondToUncondBranch(Tuple *, int);

// The linker can discard Remove's unused second argument with the body visible.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
static __forceinline bool IsPlainBranch(Tuple *t)
{
    if (t->condSetterList)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
}
// @ 0x100b33f0 forced 0,1,14,15,2,3,4,6,7,9,13,36,37,10,11,12,8~,16,26,35,27/5,17,18,19,20,21,22,23,24,25,28,29,30,31,32,33,34; frame align pad; copyprop L8#2 off
int __fastcall FgRemoveJumpToNextInstr(Tuple *jump, Tuple **out)
{
    int crossedLabel = 0;
    int cleanup = 0;
    if (jump->flags & 8)
        return 0;

    Tuple *first = jump->next;
    for (Tuple *t = first; t; t = t->next) {
        if (!crossedLabel && (t->opcode == 0x54e || t->opcode == 0x54c))
            cleanup = 1;
        else if (t->flags & TUPLE_IS_INSTR)
            return 0;

        if (t->kind == 0x16 && t->opcode == 0x59f)
            return 0;
        if (t->kind != KIND_LABEL)
            continue;
        if (t != ((JumpLabel *)jump->src->sym)->target) {
            if (((JumpLabel *)t->field_2c)->field_3f)
                crossedLabel = 1;
            continue;
        }

        if (tls_0.profile && !IsPlainBranch(jump))
            PogoTupCondToUncondBranch(jump, 0);
        FgRemoveBranch(jump);
        if (cleanup) {
            // Removal unlinks the current tuple. Save its successor before the call.
            for (Tuple *p = first; p != t; ) {
                Tuple *next = p->next;
                if (p->opcode == 0x54e || p->opcode == 0x54c) {
                    if (out && *out == p)
                        *out = (*out)->next;
                    Tuple::Remove(p, 0);
                }
                p = next;
            }
        }
        return 1;
    }
    return 0;
}
