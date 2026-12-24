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

// @ 0x1019f400 open 85% layout: the validation and unlink loops remain in line, with three extra frame slots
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

    // Check the entire use list before unlinking any of its operands.
    unsigned id = (unsigned)dst->field_14 >> 2;
    SsaUse *use = tls_114cc[id].list;
    for (unsigned i = 0; i < tls_114cc[id].count; ++i, ++use) {
        Tuple *u = use->instruction;
        switch (u->opcode) {
        case 0x5e: case 0x62:
            if (u->dst->reg->root->number != dstNo || u->src == *use->link)
                return 0;
            break;
        case 0x13e: case 0x151: case 0x154: case 0x159:
        case 0x328: case 0x33c: case 0x33e: case 0x342:
            if (u->src->kind == 1 || u->dst->kind != 1)
                return 0;
            break;
        default:
            return 0;
        }
    }

    for (unsigned i = 0; i < tls_114cc[id].count; ) {
        Tuple **link = tls_114cc[id].list[i].link;
        SsaRemoveUse(id, link);
        (*link)->prev = 0;
        if (tls_114cc[id].list[i].link == link)
            ++i;
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
