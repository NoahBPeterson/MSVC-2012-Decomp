// build: ltcg
// Marking the symbols that inline assembly touches: the operands of __asm instructions, and the parameters of a
// naked function's asm block.
//
// The whole-program link has to see SymSetAddrTaken's body here. The original keeps two volatile registers across
// its call, which the compiler only does when it has looked into the callee; with a bare declaration it saves other
// registers instead. c2.dll was linked that way, the body coming from sym.obj.
#include "tuple.h"

// The symbol as this code reads it. The offsets are those of src/include/internal.h, which has no members for the
// flag bytes; they are the bytes 1 to 3 of field_8.
struct tagSYM {
    int field_0;
    int field_4;
    union {
        int field_8;
        struct {
            unsigned char byte_8;
            unsigned char flags;          // 9: bit 1 is set on a symbol whose address is taken
            unsigned char field_a;        // a: bit 4 is set on the chain of a read operand of kind 2
            unsigned char field_b;
        };
    };
    tagSYM *field_c;                  // heads a chain of symbols, linked through field_10
    tagSYM *field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    tagSYM *field_24;
    int field_28;
    tagSYM *field_2c;
    int field_30;
    int field_34;
    void *field_38;
    tagSYM *field_3c;
};

// Mark the symbol, and every symbol on its chain, as having its address taken. The original was laid out under the
// recorded profile and is one byte longer (24 against 23); the instructions are the same.
// @ 0x1015d690 forced 0,4,1,2,3
void __fastcall SymSetAddrTaken(tagSYM *sym)
{
    if (sym->flags & 2)
        return;
    for (tagSYM *s = sym->field_c; s; s = s->field_10)
        s->flags |= 2;
}

// What this reads of tagFUNC: +8 points at the pointer to the function's record, whose +0x1c holds its first tuple.
struct FuncRec {
    char pad_0[0x1c];
    Tuple *field_1c;
};
struct FuncSlot {
    char pad_0[8];
    FuncRec **field_8;
};

// Find the tuple of kind 0x17, the asm-block record of a naked function, and mark every parameter it names as
// ProcessAsmAliasing marks a symbol: address-taken, and bit 4 of byte 0xa and bit 2 of byte 9 on its chain.
// LAYOUT: the original keeps the test of the first loop at its top; this build rotates it to the bottom. The
// instructions are the same.
// @ 0x101cc5c0 forced 0,2,1,3,4,5,6,7,8,9,10,11,12,13
void __fastcall FlagNakedAsmParams(tagFUNC *func)
{
    Tuple *t = ((FuncSlot *)func)->field_8[0]->field_1c;
    while (t->kind != 0x17)
        t = t->next;
    for (Tuple *n = (Tuple *)t->field_2c; n; n = n->next) {
        tagSYM *sym = (tagSYM *)n->field_24;
        if (sym) {
            if (sym->field_c->field_10 == 0)
                sym->flags |= 2;
            else
                SymSetAddrTaken(sym);
            for (tagSYM *x = sym->field_c; x; x = x->field_10) {
                x->field_a |= 0x10;
                x->flags |= 4;
            }
        }
    }
}

// Over every instruction's read operands, then its written ones. A read operand of kind 2 sets bit 4 of byte 0xa
// on the chain of its symbol and is done with. Kinds 3 and 5 (the symbol in field_24, in field_2c) mark their
// symbol address-taken, here when its chain is one symbol long and through SymSetAddrTaken otherwise, and set bit 2
// of byte 9 on the chain. The written operands do the same for kinds 2 and 6, without that last chain.
// @ 0x101ccd50 exact
void __fastcall ProcessAsmAliasing(Tuple *t)
{
    for (Tuple *u = t; u; u = u->next) {
        if (!(u->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *s = u->src; s; s = s->next) {
            tagSYM *sym;
            switch (s->kind) {
            case 2:
                // `continue`, not `break`: this case ends at the loop's own advance, as the original does.
                for (tagSYM *x = ((tagSYM *)s->field_24)->field_c; x; x = x->field_10)
                    x->field_a |= 0x10;
                continue;
            case 3:
                sym = (tagSYM *)s->field_24;
                break;
            case 5:
                sym = (tagSYM *)s->field_2c;
                break;
            default:
                continue;
            }
            if (!sym)
                continue;
            if (sym->field_c->field_10 == 0)
                sym->flags |= 2;
            else
                SymSetAddrTaken(sym);
            for (tagSYM *x = sym->field_c; x; x = x->field_10)
                x->flags |= 4;
        }
        for (Tuple *d = u->dst; d; d = d->next) {
            tagSYM *sym;
            switch (d->kind) {
            case 2:
                sym = (tagSYM *)d->field_24;
                break;
            case 6:
                sym = (tagSYM *)d->field_2c;
                break;
            default:
                continue;
            }
            if (!sym)
                continue;
            if (sym->field_c->field_10 == 0)
                sym->flags |= 2;
            else
                SymSetAddrTaken(sym);
        }
    }
}
