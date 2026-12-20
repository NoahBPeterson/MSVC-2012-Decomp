// The bits of the locations an operand names: a symbol's own flags, or those of every symbol a PAS list reaches.
#include "fleet/tuple_s003.h"

struct tagPAS {                                     // a node of the list ItfGetPas returns
    tagPAS *next;                                  // 0
    struct tagSYM *sym;                             // 4
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 8; 0xc: a group, its members are on field_38
    char pad_9[3];
    tagSYM *field_c;                                // the first of the symbols at this address, this one included
    tagSYM *field_10;                               // the next of them
    char pad_14[0x24 - 0x14];
    int field_24;                                   // where its range starts
    int field_28;                                   // where its range ends
    char pad_2c[0x38 - 0x2c];
    tagPAS *field_38;
    int field_3c;                                   // its flags
};

unsigned __fastcall NColDdsGetSymBits(tagSYM *);
tagPAS *__fastcall ItfGetPas(unsigned);

// @ 0x1017a6c0 layout
unsigned __fastcall NColDdsGetLeafBits(Tuple *t, int)
{
    if (t->kind == 2)
        return NColDdsGetSymBits((tagSYM *)t->field_24);
    if (t->kind != 6 && t->kind != KIND_PAS)
        return 0;
    unsigned result = 0;
    tagPAS *p = ItfGetPas(t->kind == KIND_PAS ? t->field_24 : t->field_28);
    tagPAS *outer = 0;
    while (p) {
        tagSYM *sym = p->sym;
        if (sym->kind == 0xc) {
            outer = p;
            p = sym->field_38;
            if (!p) {
                p = outer->next;
                continue;
            }
            sym = p->sym;
        }
        unsigned bits = 0;
        for (tagSYM *s = sym->field_c; s; s = s->field_10) {
            if (s == sym || (s->field_28 < sym->field_24 + sym->field_28 &&
                             sym->field_28 < s->field_24 + s->field_28))
                bits |= (unsigned)s->field_3c;
        }
        result |= bits;
        p = p->next;
        if (!p && outer) {
            p = outer->next;
            outer = 0;
        }
    }
    return result;
}
