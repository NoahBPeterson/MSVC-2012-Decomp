// Global data-flow: find SDSU chains that must be broken into separate definitions and uses.
#include "tuple.h"
#include "func.h"

int __fastcall GdfSDSUInterfInstr(Tuple *t);

struct InstrHead {
    char pad_0[0x1c];
    Tuple *first;
};
struct FuncInner {
    InstrHead *list;
};

#pragma pack(push, 1)
struct SdsuSym {
    char field_0[0x18];
    void *field_18;
    char field_1c[0x1e];
    unsigned short flags_3a;
};
#pragma pack(pop)

// @ 0x1016c1c0 forced 0,11,1,2,4,5,6,7,8,10,12,9,3
void __fastcall GdfSDSUInterf(tagFUNC *func)
{
    for (Tuple *t = ((FuncInner *)func->flowGraph)->list->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->kind == 0x15 && t->opcode == 0x555)
            continue;
        Tuple *d = t->dst;
        if (!d)
            continue;
        if (!((1u << d->kind) & 6))
            continue;
        SdsuSym *sym = (SdsuSym *)d->sym;
        if (!sym->field_18)
            continue;
        if (!(sym->flags_3a & 0x200))
            continue;
        if (GdfSDSUInterfInstr(t))
            Tuple::ChangeSDSUtoSDMU(t);
    }
}
