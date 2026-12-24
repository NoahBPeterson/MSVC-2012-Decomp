#include <stddef.h>

struct Symbol {
    char pad[8];
    unsigned char kind;             // 8
    char pad2[3];
    int id;                         // 0xc
};

class Tuple {
public:
    void *vtable;                   // 0
    Tuple *next;                    // 4
    unsigned opcode;                // 8
    unsigned char kind;    // 0xc
    unsigned char flags;            // 0xd
    char pad[2];
    unsigned type;                  // 0x10
    char pad2[0x10];
    Symbol *sym;                    // 0x24
    Symbol *reg;                    // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

// @ 0x10081c60 forced 0,1,18,2,3,4,5,6,7,8,9,17,19,20,21,22,23,24,26,10,14,25,11,12,13/15,16; shrinkwrap off; reg _b$1 ebx; reg _a$1 edx; reg _as$1 edi; reg _bs$1 esi; prio _reg$1 last
int __fastcall PpSsaIsTailMergeCand(Tuple *a, Tuple *b)
{
    Tuple *as;
    Tuple *bs;

    if (a->opcode != b->opcode)
        return 0;

    // Every source of b is compared with the first source of a.
    as = a->src;
    for (bs = b->src; bs; bs = bs->next) {
        if (!as)
            return 0;
        if (as->kind == 1) {
            Symbol *reg = as->reg;
            if (reg && reg->kind == 1 &&
                bs->kind == 1 && bs->reg && bs->reg->kind == 1 &&
                bs->reg->id == reg->id)
                continue;
        }
        if (as->kind == 7 && bs->kind == 7 &&
            as->reg == bs->reg && as->field_2c == bs->field_2c)
            continue;
        if (as->kind == 2 && bs->kind == 2 && as->sym->id == bs->sym->id)
            continue;
        return 0;
    }

    if (!a->next || !b->next)
        return 0;
    if ((a->next->flags & 1) && (b->next->flags & 1) && a->next->opcode != b->next->opcode)
        return 0;
    return 1;
}
