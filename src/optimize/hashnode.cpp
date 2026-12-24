// build: /O2
// The 16-bit hash of an operand or expression tree: the low word of the weight by which OptLeftWeightTree orders the
// operands of a commutative operator.
#include "tuple.h"
#include "symtab.h"

// The back-end symbol behind a register or variable operand, as the hash reads it.
struct OptHashSym {
    int field_0;
    int field_4;
    unsigned char kind;        // +0x08: 3 for a temporary
    char field_9[0x0f];
    Tuple *definition;         // +0x18: the one tuple that defines it, when there is only one
    int field_1c;
    unsigned key;              // +0x20: the back end's own number for the symbol
};

// A 64-bit integer constant keeps its value at +0x28.
struct OptConst64 {
    char field_0[0x28];
    unsigned __int64 value;
};

// A front-end symbol (operand kind 4) with a 16-bit hash of its own at +0x60.
struct OptHashSymbol {
    char field_0[0x60];
    unsigned short hash;
};

// Folds a 32-bit value into 16 bits. Applied to an int it shifts arithmetically.
#define OPT_FOLD(x) (((x) >> 16) ^ ((x) & 0xffff))

// Operand kinds 1 and 2: a register or a variable.
static __forceinline int KindMask(const Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

#define OPT_IS_REG_OR_VAR(t) KindMask(t, 6)

// @ 0x100ac8c0 open 95% regalloc: the original keeps the operand kind in cl, ours in ebx (one more push); the profile put the call for a symbol's definition in the cold area before allocation, so the kind's range no longer spans a call (forced block order does not move it: c2force refuses reg cl, interferes). The original also computes the kind test twice where ours reuses it; block order and the frame's padding are the profile's
unsigned __fastcall OptHashNode(Tuple *t)
{
    int h = 0;
    switch (t->kind) {
    case 1:
    case 2:
    case 3:
        if (OPT_IS_REG_OR_VAR(t) && ((OptHashSym *)t->sym)->definition) {
            // A value with a single definition hashes as the tree that computes it.
            h = OptHashNode(((OptHashSym *)t->sym)->definition);
        } else if (OPT_IS_REG_OR_VAR(t) && ((OptHashSym *)t->sym)->kind == 3) {
            h = ((OptHashSym *)t->sym)->key << 6;
        } else {
            h = OPT_FOLD(((OptHashSym *)t->sym)->key);
            if (t->kind != 3)
                h = OPT_FOLD(h << 5);           // a 16-bit rotate by 5
        }
        break;
    case 4: {
        tagSYMBOL *s = (tagSYMBOL *)t->sym;
        if (s->field_34 == 4 && (s->flags_3b & 0x8000))
            h = ((OptHashSymbol *)s)->hash;
        else
            h = 0;
        break;
    }
    case 5:
    case 6: {
        // A memory operand [base + d].
        int d = t->field_38;
        h = (unsigned short)t->opcode - 0x4f6 + OPT_FOLD(d);
        if (t->src)
            h += OptHashNode(t->src) << 8;
        break;
    }
    case 7: {
        // The member is read straight into the shift, which keeps the original's call to the shift helper.
        int x = (int)(((OptConst64 *)t)->value >> 32) ^ (int)((OptConst64 *)t)->value;
        h = OPT_FOLD(x);
        break;
    }
    case 8:
        h = OPT_FOLD(t->field_24);
        break;
    case 9:
    case 10:
    case 11:
        h = 0;
        break;
    case 12: case 13: case 14: case 15: case 16:
    case 17: case 18: case 19: case 20: case 21:
    case 31: {
        // An instruction: its operands' hashes, each shifted by its position (mod 8), and the opcode.
        int i = 0;
        for (Tuple *s = t->src; s; s = s->next) {
            h += (unsigned short)(unsigned)s->prev << i;   // the low word of the operand's weight
            i = (i + 1) & 7;
        }
        h += (unsigned short)(t->opcode - 0x4f6);
        break;
    }
    default:
        __assume(0);
    }
    return (unsigned short)h;
}
