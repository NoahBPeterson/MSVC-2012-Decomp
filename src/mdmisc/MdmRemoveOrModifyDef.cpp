// Remove a definition of a symbol, or turn it into a plain use, when it only copies the symbol onto itself.
#include "internal.h"

void __fastcall Remove(Tuple *t);
unsigned __fastcall MapOpcode(unsigned op);
Tuple *__fastcall MdmCCUsed(Tuple *t);

// field_28/field_2c together are one 64-bit value (tested against zero as two halves)
static inline __int64 DefOffset(Tuple *d) { return *(__int64 *)&d->field_28; }

// @ 0x101414d0 open 81% regalloc: original does not CSE dst->next / src->next loads (so dst gets edi, t ebx, sym spilled to [ebp-4]); loop and branch layout also differ
Tuple *__fastcall MdmRemoveOrModifyDef(Tuple *t, tagSYM *sym)
{
    Tuple *def = (Tuple *)sym->field_3c;
    while (def && def->kind != 7)
        def = def->prev;
    if (!def)
        return 0;

    Tuple *dst = t->dst;
    if (dst->kind != KIND_REG)
        return 0;

    if (t->opcode != 3) {
        if (t->opcode != 0x2b5)
            return 0;
        if (DefOffset(def))
            return 0;
        if (t->src->next->kind != KIND_REG)
            return 0;
        tagSYM *reg = (tagSYM *)dst->reg;
        if (reg != t->src->next->reg)
            return 0;
        if (sym->field_c != reg->field_c)
            return 0;
        int off = sym->field_28;
        if (off > reg->field_28)
            return 0;
        if (sym->field_24 + off < reg->field_24 + reg->field_28)
            return 0;
        if (dst->next && dst->next->kind == KIND_REG) {
            if (((tagSYM *)dst->next->sym)->byte_8 != 1)
                return 0;
        }
        Tuple *nxt = t->next;
        Remove(t);
        return nxt;
    }
    if ((tagSYM *)dst->reg != sym)
        return 0;
    if (DefOffset(def))
        return 0;
    if (MdmCCUsed(t))
        return 0;
    t->opcode = MapOpcode(0x13b);
    Tuple::RemoveSrc(t, t->src);
    return 0;
}
