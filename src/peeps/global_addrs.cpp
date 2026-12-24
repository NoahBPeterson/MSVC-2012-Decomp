// build: ltcg
// Addressing global data through the image base when several instructions can share it.
#include "peep_types.h"

CHECKED_READ(line)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern TupleType g_103fa830;                    // the type of an address
struct ThreadState {
    char field_a0[0xdcb0 - 0xa0];
    int fileLine;                   // 0xdcb0
    char field_dcb4[8];
    int line;                       // 0xdcbc: counted from the function's first
    char field_dcc0[0x11534 - 0xdcc0];
    tagSYMTABLE *syms;              // 0x11534
};
extern __declspec(thread) ThreadState tls_a0;

enum { USED_IN_ADDRESS = 1, USED_OTHERWISE = 2 };

// The original was linked knowing what these two leave alone: registers, and the image base's symbol.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

__declspec(noinline) int PpDstUsedInAddr(Tuple *t)
{
    tagSYM *sym = t->dst->sym;
    for (Tuple *p = t->next; p->flags & 1; p = p->next) {
        Tuple *use = Tuple::FindSrcSym(p, sym);
        if (use) {
            if (!(use->operandFlags & 0x80))
                break;
            return 1;
        }
    }
    return 0;
}

// @ 0x100e8410 forced 0,7,1,2,3,4,6,5,8,9,14,10,11,13,15,16,24,26,33,34,35,27,28,29,12,17,18,21,19,20,22,23,30,31,32,41,43,44,45,42,25,36,37,40,38,39; counts entry=1000 bi@1.0=0:0:0 bi@5.0=0:0:0 fill; speed off
void PpOptimizeGlobalAddrs(tagFUNC *func)
{
    for (tagSYMCHUNK *chunk = tls_a0.syms->chunks; chunk; chunk = chunk->next)
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++)
            if (sym->kind != 0x10)
                sym->uses = 0;

    int haveBase = 0;
    unsigned count = 0;
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & 1) || t->opcode != 0x13b)
            continue;
        Tuple *src = t->src;
        if (src->kind != KIND_SYM)
            continue;
        tagSYM *sym = src->sym;
        if (sym->symbol == ImageBaseSsr && ImageBaseSsr) {
            if (!haveBase) {
                haveBase = 1;
                count++;
            }
        } else if (PpDstUsedInAddr(t)) {
            if (!(sym->uses & USED_IN_ADDRESS)) {
                sym->uses |= USED_IN_ADDRESS;
                if (!(sym->uses & USED_OTHERWISE))
                    count++;
            }
        } else {
            if (!(sym->uses & USED_OTHERWISE)) {
                sym->uses |= USED_OTHERWISE;
                if (sym->uses & USED_IN_ADDRESS)
                    count--;
            }
        }
    }
    if (count < 2)
        return;

    Tuple *base = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(ImageBaseSsr));
    Tuple *next;
    for (Tuple *t = func->blocks->first->first; t; t = next) {
        next = t->next;
        if (!(t->flags & 1) || t->opcode != 0x13b)
            continue;
        Tuple *src = t->src;
        if (src->kind != KIND_SYM)
            continue;
        tagSYM *sym = src->sym;
        if (sym->symbol == ImageBaseSsr && ImageBaseSsr)
            continue;
        if (sym->uses & USED_OTHERWISE)
            continue;
        if (!PpDstUsedInAddr(t))
            continue;
        // The accessors and the barrier: the original reads the line again after this.
        tls_a0.line = Read_line(t);
        _ReadWriteBarrier();
        if (Read_line(t))
            tls_a0.fileLine = Read_line(t) + func->firstLine;
        Tuple *reg = LoMakeTmpVarReg(g_103fa830);
        Tuple::MakeUnary(0x13b, g_103fa830, reg, base, Tuple::InsertBefore, t);
        t->opcode = MapOpcode(0x114);
        Tuple::ReplaceSrc(t, src, Tuple::MakeEa(0x4fe, src->type, src->sym, 0, reg, 0));
    }
}
