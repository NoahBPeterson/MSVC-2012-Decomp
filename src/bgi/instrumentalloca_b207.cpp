// Gives a block from _alloca a guard on both sides, and marks the block as writable.
#include "bgi_checks_b207.h"
void InitializeAllocaSymbols(tagFUNC *, Tuple **, Tuple **);
void ColorMemory(tagFUNC *, Tuple *, Tuple *, int, unsigned __int64, Tuple *, MemoryType);

// The size with both guards, or the size as it is when the sum does not fit.
static __forceinline unsigned AddGuards(unsigned size) { return size + (size + 0x20 < size ? 0 : 0x20); }

// @ 0x101c82d0 forced conv ?ColorMemory@@YIXPAUtagFUNC@@PAVTuple@@1H_K1W4MemoryType@@@Z dead=0; reg _t$1#3 ecx
void InstrumentAlloca(tagFUNC *fn, Tuple *t, Tuple **low, Tuple **high)
{
    SetLine(fn, t);
    if (!t->dst)
        return;
    if (!*low)
        InitializeAllocaSymbols(fn, low, high);
    Tuple *size = t->src;
    Tuple *def = size->sym->def;
    int known = IsIntConst(def->src);
    if (KindIn(t->dst->kind, 6) && t->dst->sym->def) {
        Tuple::ChangeSDSUtoSDMU(t);
        t->dst->sym->field_b |= 4;
    }
    Tuple *total, *length;
    if (known) {
        unsigned __int64 value = def->src->value;
        unsigned bytes = (unsigned)value;
        total = Tuple::MakeIntConst(g_103e79ac, AddGuards(bytes));
        length = Tuple::MakeIntConst(g_103e79ac, bytes);
        Tuple::ReplaceSrc(def, def->src, total);
    } else {
        def->opcode = MapOpcode(0x510);
        Tuple::ChangeSDSUtoSDMU(def);
        total = Tuple::MakeTmpVar(size->type);
        Tuple *copy = Tuple::MakeUnary(0x510, total->type, total, def->dst, Tuple::InsertAfter, def);
        BreakSDSU(copy->next);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(copy->next, label);
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103e79a4, def->dst, Tuple::MakeIntConst(g_103e79a4, 0xffffffdf), Tuple::InsertBefore, label);
        Tuple *branch = Tuple::MakeBranch(0x546, 4, label, cmp->dst, cmp, Tuple::InsertBefore, label);
        HandlePogo(branch);
        Tuple::MakeBinary(0x52c, total->type, total, def->dst, Tuple::MakeIntConst(g_103e79a4, 0x20), Tuple::InsertAfter, branch);
        Tuple::ReplaceSrc(t, size, Tuple::MakeTmpUnary(0x50d, size->type, total, Tuple::InsertBefore, t)->dst);
        length = def->dst;
    }
    Tuple *block = Tuple::MakeTmpVar(t->dst->type);
    Tuple *add = Tuple::MakeBinary(0x52c, block->type, block, t->dst, Tuple::MakeIntConst(g_103e79a4, 0x10), Tuple::InsertAfter, t);
    Tuple *address = add->dst;
    Tuple *move = Tuple::MakeUnary(0x510, block->type, t->dst, address, Tuple::InsertAfter, add);
    Tuple::MakeUnary(0x510, (*low)->type, *low, t->dst, Tuple::InsertAfter, t);
    Tuple::MakeBinary(0x52c, (*high)->type, *high, *high, total, Tuple::InsertAfter, t);
    ColorMemory(fn, address, length, 2, 0, move->next, MT_ALLOCA);
}
