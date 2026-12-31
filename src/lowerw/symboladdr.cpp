// build: ltcg
// Lowering of a symbol's address (lowerw.obj).
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;



struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char storage;
    unsigned char flags;
    char field_a[2];
    tagSYM *base, *nextEquiv;
    char field_14[0x14];
    int offset;
};

extern TupleType g_103fa10c, g_103fa118;

void WvmLoIntConst(Tuple *);
Tuple *WvmMakeInstr(unsigned long, TupleType);
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);
unsigned char WvmSymRequiresIndir(tagSYM *);

// The real one's body, here for the link: it leaves edx alone, where the caller keeps t.
__declspec(noinline) void SymSetAddrTaken(tagSYM *sym)
{
    if (sym->flags & 2)
        return;
    for (tagSYM *s = sym->base; s; s = s->nextEquiv)
        s->flags |= 2;
}

// @ 0x101b15e0 forced 0,7,8,9,10,12,15,1,2,4,3/5,6,11,13,14
void WvmLoSymbolAddr(Tuple *t)
{
    tagSYM *sym = t->sym;
    switch (t->opcode - 0x4fc) {            // the original subtracts it
    case 0:
        if (t->kind == 3)
            Tuple::MakeSym(0x4fc, t->type, sym);
        if (sym->storage != 5)
            WvmMakeUnary(0x697, g_103fa10c, Tuple::MakeSym(0x4fc, sym->base->type, sym->base));
        else
            WvmMakeUnary(0x69d, g_103fa10c, Tuple::MakeSym(0x4fc, sym->base->type, sym->base));
        if (sym->offset) {
            WvmMakeUnary(0x5f2, g_103fa10c, Tuple::MakeIntConst(g_103fa10c, sym->offset));
            WvmMakeInstr(0x60e, g_103fa10c);
        }
        break;
    default:
        if (!sym->base->nextEquiv)
            sym->flags |= 2;
        else
            SymSetAddrTaken(sym);
        WvmMakeUnary(0x696, g_103fa118, t);
        if (sym->offset && WvmSymRequiresIndir(sym)) {
            WvmLoIntConst(Tuple::MakeIntConst(g_103fa10c, sym->offset));
            WvmMakeInstr(0x60e, g_103fa10c);
        }
        break;
    }
}

