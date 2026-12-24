#include <stddef.h>

class Tuple {
public:
    void *vtable;                   // 0
    Tuple *next;                    // 4
    unsigned opcode;                // 8
    volatile unsigned char kind;    // 0xc
    unsigned char flags;            // 0xd
    char pad[2];
    unsigned type;                  // 0x10
    char pad2[0x10];
    void *field_24;                 // 0x24
    void *reg;                      // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

// @ 0x10081c60 open 74% regalloc: a/b and as/bs swapped, no frame/spill for ar, layout differs (profiled cold blocks)
int __fastcall PpSsaIsTailMergeCand(Tuple *a, Tuple *b)
{
    Tuple *as;
    Tuple *bs;
    void *ar;

    if (a->opcode != b->opcode)
        return 0;

    as = a->src;
    bs = b->src;

    while (bs) {
        if (!as)
            return 0;

        if (as->kind == 1) {
            ar = as->reg;
            if (ar && *(unsigned char *)((char *)ar + 8) == 1 && bs->kind == 1) {
                void *br = bs->reg;
                if (br && *(unsigned char *)((char *)br + 8) == 1 &&
                    *(unsigned *)((char *)ar + 0xc) == *(unsigned *)((char *)br + 0xc)) {
                    bs = bs->next;
                    continue;
                }
            }
        }
        if (as->kind == 7) {
            if (bs->kind == 7 && as->reg == bs->reg && as->field_2c == bs->field_2c) {
                bs = bs->next;
                continue;
            }
            return 0;
        }
        if (as->kind == 2) {
            if (bs->kind == 2 &&
                *(unsigned *)((char *)as->field_24 + 0xc) == *(unsigned *)((char *)bs->field_24 + 0xc)) {
                bs = bs->next;
                continue;
            }
            return 0;
        }
        return 0;
    }

    {
        Tuple *an = a->next;
        Tuple *bn = b->next;
        if (!an || !bn)
            return 0;
        return an->opcode == bn->opcode;
    }
}
