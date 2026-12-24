// build: ltcg
// misc.obj: undoing a shrink-wrapped register restore at the end of a block.
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A symbol, only as far as this reads it.
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;      // 0x18
};

// A block: its last tuple and the bit set MdmAddToGenSet fills.
struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;            // 0x20
    unsigned long gen;      // 0x24
    char field_28[0xb8];
};

struct RegisterInfo {       // 0x64 bytes for each register
    char field_0[0x2c];
    int bit;                // 0x2c
    char field_30[0x34];
};

struct ThreadState {
    char field_0[0x113ec];
    RegisterInfo *registers;    // 0x113ec
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;          // 0x8
};
__declspec(thread) ThreadBlock tls_0;

void MdmAddToGenSet(Tuple *t, tagBLOCK *set);

static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op <= 0x5bb)
        return true;
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
static __forceinline RegisterInfo *Registers() { ThreadState *state = &tls_0.state; __assume(state != 0); return state->registers; }
static __forceinline Tuple *DefinitionOf(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline unsigned IsRegister(Tuple *t) { unsigned mask = (1u << t->kind) & 6; if (!mask) return 0; return mask; }
static __forceinline unsigned IsMarker(Tuple *t) { unsigned mask = (1u << t->kind) & 0xa0000; if (!mask) return 0; return mask; }

// @ 0x100b57d0 forced 0,3,4,5,15,16,7,10,11,8,9,2,12,13,19,20,23,24,25,21,6,22,1,14/17,18,26,27,28,29,30; frame align pad; counts entry=1000 bi@1.0=0:0:0 fill; speed off; prio _where$1 last; reg t355 edi; reg _t$1 esi; reg _p$1 ebx; reg _target$1 edx; reg t342 ebx; reg s418 eax
Tuple *MscSWRestoreAtEndOfBlock(unsigned long reg, tagBLOCK *block)
{
    Tuple *last = block->last;
    Tuple *t = Tuple::FindPrevLabelOrInstrBB(last);
    if (!t)
        return last->prev;
    Tuple *where = t;
    if (t->kind == 0x11 && (t->field_3c || t->opcode == 0x54d || !IsBranchOpcode(t->opcode))) {
        Tuple *target = t->src->next;
        if (!IsRegister(target) || !DefinitionOf(target->sym))
            return 0;
        tagBLOCK set;
        Tuple *p = DefinitionOf(target->sym);
        set.gen = 0;
        Tuple *before = p->prev;
        for (;;) {
            if (p->kind == KIND_BLOCK)
                break;
            if (p->flags & TUPLE_IS_INSTR)
                MdmAddToGenSet(p, &set);
            p = p->next;
        }
        where = before;
        _ReadWriteBarrier();
        if (set.gen & (1u << (Registers()[reg].bit + (reg > 16 ? 16 : 0))))
            return t->prev;
    }
    if (where->kind == 0xf || IsMarker(where))
        where = where->prev;
    return where;
}

// The body of tuple.obj's function: its caller relies on edx, which it leaves alone.
Tuple *Tuple::FindPrevLabelOrInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == 0x18)
            break;
        if (t->kind == KIND_LABEL)
            return t;
    }
    return 0;
}
