// Walk callback that marks symbols when rebuilding the split symbol table.
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#pragma pack(push, 1)
struct NewSym {
    char pad_0[8];
    unsigned char kind;
    char pad_9[3];
    NewSym *field_c;
};

struct NewSym2 {
    char pad_0[0x3a];
    unsigned char field_3a;
    unsigned char field_3b;
    unsigned char field_3c;
};

struct NewOther {
    char pad_0[0xc];
    unsigned char kind;
};

struct tagSYMWALKDATA {
    NewSym **syms;
    NewOther *other;
    Tuple *tuple;
    int flag;
};
#pragma pack(pop)

// @ 0x101e0270 exact
void __fastcall OtlSplitSymtabCallbackNew(tagSYMWALKDATA *d)
{
    NewSym *sym = *d->syms;
    if (sym->kind == 1)
        return;
    NewSym2 *s2 = (NewSym2 *)sym->field_c;
    s2->field_3a = 1;
    if (d->flag) {
        s2->field_3b = 1;
        return;
    }
    NewOther *o = d->other;
    if (!o)
        return;
    unsigned char kind = o->kind;
    _ReadWriteBarrier(); // Keep the byte load separate from the comparison.
    if (kind != 3)
        return;
    s2->field_3b = 1;
    Tuple *t = d->tuple;
    if (t->opcode == 0x50d) {
        Tuple *use = Tuple::FindUse(t, 0);
        if (use->kind == 0x12 && use->field_48 == 0xbb2)
            return;
    }
    s2->field_3c = 1;
}
