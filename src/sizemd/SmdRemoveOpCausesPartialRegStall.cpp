// build: ltcg
#include "tuple.h"

int __fastcall SzoRemoveOpImp(Tuple *t, int n, TupleType *ty);

// Stand-in with the original's body: it leaves edx alone, which the caller relies on (docs/codegen.md).
__declspec(noinline) int SmdOpcodeIsShift(Tuple *t)
{
    switch (t->opcode) {
    case 0x21a:
    case 0x288:
    case 0x28a:
        return 1;
    }
    return 0;
}

// The low 12 bits of a TupleType: the size in bytes.
struct TypeSize {
    unsigned short size : 12;
    unsigned short rest : 4;
    unsigned short high;
};

// 1 when removing the op would leave a narrower value feeding a wider use (a partial register stall).
// @ 0x10141b80 open 95% regalloc: original keeps t in ebx and the 0xfff mask in edi (and di,[edx+0x10] reuses it, block order differs); the build swaps them and loads the leaf size with movzx / and ax,bx
int SmdRemoveOpCausesPartialRegStall(Tuple *t)
{
    union {
        TypeSize ty; // TupleType has a constructor that clears it; the original does not
        Tuple *leaf;
    } u;
    if (SzoRemoveOpImp(t, 0, (TupleType *)&u))
        return 0;
    unsigned short size = u.ty.size;
    if (size >= 4)
        return 0;
    Tuple *use = Tuple::FindUse(t, &u.leaf);
    if (!use)
        return 0;
    Tuple *leaf = u.leaf;
    if (use->opcode == 0x537 || use->opcode == 0x530 || SmdOpcodeIsShift(use)) {
        if (leaf == use->src->next)
            return 0;
    }
    return size < ((TypeSize *)&leaf->type)->size;
}
