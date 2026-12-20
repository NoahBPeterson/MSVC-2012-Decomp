// Local global optimization: is turning a dead-extend into a move worth it?
#include "sym.h"

extern __declspec(thread) int tls_index;
struct DeadNode {
    DeadNode *next;
    Tuple *field_4;
    Tuple *field_8;
};
extern __declspec(thread) DeadNode **tls_ed10;

// @ 0x101996f0 open 92% layout: the profile puts the return-0 block inline (jne to xor/pop/ret) and the early return-1 in cold code; ours keeps dst in edi and the result in ebx where the original has ebx and edi
int __fastcall LmdDeadExtendToMoveWorthIt(Tuple *t)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    if (dst->kind == KIND_REG && src->kind != KIND_REG)
        return 0;
    if ((unsigned short)(src->type.bits & 0xfff) < 4 && src->reg->field_c != dst->reg->field_c)
        return 0;
    int result = 0;
    unsigned count = 0;
    for (DeadNode *p = tls_ed10[(unsigned)dst->field_14 >> 2]; p; p = p->next) {
        if (t->opcode != p->field_8->opcode)
            return 1;
        count++;
    }
    if (count <= 1)
        result = 1;
    return result;
}
