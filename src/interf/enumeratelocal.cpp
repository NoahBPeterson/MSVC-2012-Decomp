// Giving every local symbol in the scope list its interference number.
#include "internal.h"
#include "context.h"

struct SymEntry {                       // 0x64 bytes
    char pad_0[8];
    unsigned char kind_8;
    unsigned char flags_9;
    unsigned char byte_a;
    char pad_b[0x31];
    int field_3c;
    char pad_40[0x24];
};
struct SymListNode {
    SymListNode *next;
    char *end;                          // one past the last symbol
    char pad_8[4];
    SymEntry syms[1];                   // at 0xc
};
struct tagBESYMTAB {
    char pad_0[0x10];
    SymListNode *head;                  // at 0x10
};

void __fastcall ItfSetSymNum(tagSYM *, unsigned);
void __fastcall SbvSetBit(tagBV *, unsigned long);

// @ 0x101ac4a0 forced 0,16,17,18,1,15,2,3,6,13,14,4,5,12,7,9,10,11,8; reg num edi; reg node ebx; reg s esi; slot bv1 -4; slot bv2 -8
unsigned __fastcall EnumerateLocalSyms(tagBV *bv1, tagBV *bv2)
{
    SymListNode *node = tlsContext.symtab->head;
    unsigned num = 1;
    while (node) {
        for (SymEntry *s = node->syms; (char *)s < node->end; ++s) {
            unsigned char k = s->kind_8;
            if (k == 0x10)
                continue;
            if (k == 4) {
                if (s->flags_9 & 2)
                    SbvSetBit(bv1, (unsigned long)num);
            } else if (k == 5) {
                if (s->flags_9 & 2)
                    SbvSetBit(bv1, (unsigned long)num);
                else
                    s->byte_a |= 4;
                SbvSetBit(bv2, (unsigned long)num);
            } else {
                s->field_3c = 0;
                continue;
            }
            ItfSetSymNum((tagSYM *)s, num++);
        }
        node = node->next;
    }
    return num;
}
