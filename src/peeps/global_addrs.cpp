// Addressing global data through the image base when several instructions can share it.
#include "peep_types.h"

CHECKED_READ(line)

extern TupleType g_103fa830;                    // the type of an address
extern __declspec(thread) tagSYMTABLE *tls_11534;
extern __declspec(thread) int tls_dcb0;         // the current line
extern __declspec(thread) int tls_dcbc;         // the same, counted from the function's first

enum { USED_IN_ADDRESS = 1, USED_OTHERWISE = 2 };

// @ 0x100e8410 open 89% other: rewritten from the listing, being refined
void PpOptimizeGlobalAddrs(tagFUNC *func)
{
    for (tagSYMCHUNK *chunk = tls_11534->chunks; chunk; chunk = chunk->next)
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++)
            if (sym->kind == 0x10)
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
        tls_dcbc = Read_line(t);
        if (Read_line(t))
            tls_dcb0 = func->firstLine + Read_line(t);
        Tuple *reg = LoMakeTmpVarReg(g_103fa830);
        Tuple::MakeUnary(0x13b, g_103fa830, reg, base, Tuple::InsertBefore, t);
        t->opcode = MapOpcode(0x114);
        Tuple::ReplaceSrc(t, src, Tuple::MakeEa(0x4fe, src->type, src->sym, 0, reg, 0));
    }
}
