#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    char field_10[0x10];
    unsigned number;
    char field_24[0x64 - 0x24];
};

struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;
void SsaRemoveUse(unsigned id, Tuple **link);
void PpSsaTupRemove(Tuple *instruction);
extern const unsigned long RegAttrib[];

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x1019f400 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,29,39,40,25,26,27,28,30,33,38,22,23,24,34/31,32,35,36,37; reg _next$1 edx; reg t511 ecx; reg t509 edx; reg _u$1 ecx; prio _u$1 first; reg t500#3 ecx; speed off
int PpSsaXOR(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    Tuple *next = src->next;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    if (next->kind != 1 || !next->reg || next->reg->kind != 1)
        return 0;
    unsigned srcNo = src->reg->root->number;
    unsigned dstNo = dst->reg->root->number;
    if (srcNo != next->reg->root->number || srcNo != dstNo)
        return 0;
    if ((RegAttrib[dst->reg->number] & 4) || !dst->prev)
        return 0;

    // Check the entire use list before unlinking any of its operands. The barrier makes each round load the
    // thread-local table again, once.
    unsigned id = (unsigned)dst->field_14 >> 2;
    SsaDefUses *table = tls_114cc;
    unsigned i = 0;
    if (i < table[id].count) {
        SsaUse *use = table[id].list;
        do {
            Tuple *u = use->instruction;
            switch ((unsigned)u->opcode) {
            case 0x5e: case 0x62:
            {
                Tuple **link = use->link;
                __assume(use != 0);      // keeps the load of link before the ->number compare
                if (dstNo != u->dst->reg->root->number || u->src == *link)
                    return 0;
                break;
            }
            case 0x13e: case 0x151: case 0x154: case 0x159:
            case 0x328: case 0x33c: case 0x33e: case 0x342:
                if (u->src->kind == 1 || u->dst->kind != 1)
                    return 0;
                break;
            default:
                return 0;
            }
            _ReadWriteBarrier();
            ++i;
            table = tls_114cc;
            ++use;
        } while (i < table[id].count);
    }

    for (unsigned i = 0; i < table[id].count; ) {
        Tuple **link = table[id].list[i].link;
        SsaRemoveUse(id, link);
        (*link)->prev = 0;
        table = tls_114cc;
        if (table[id].list[i].link == link)
            ++i;
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
