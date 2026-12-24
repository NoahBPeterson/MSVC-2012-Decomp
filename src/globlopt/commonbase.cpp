// Building a common base expression for two uses of the same induction variable.
#include "tuple.h"

struct tagBV;
void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned long __fastcall LoptTranslateOpcode(unsigned long opcode);
Tuple *__fastcall LoptMakeIVorRC(TupleType type, unsigned long opcode, Tuple *a, Tuple *b);
unsigned char __fastcall HshDependsOn(Tuple *, Tuple *);

// The expression a hash table entry stands for.
struct HashExpr {
    void *field_0;
    unsigned long opcode;
    TupleType type;
    Tuple *src;
};
struct tagSYM {
    char pad_0[0xc];
    void *base;                 // +0xc: the symbol an address constant is relative to
    char pad_10[0xc];
    HashExpr *expr;             // +0x1c
    unsigned long key;          // +0x20
    char pad_24[4];
    int offset;                 // +0x28
    char pad_2c[0xe];
    unsigned short field_3a_0 : 1;
    unsigned short isInductionVariable : 1;
};

// What is allocated per thread for the loop optimiser starts at offset 8.
struct LoptThread {
    char pad_0[0xdd8c];
    tagBV *inductionVariables;  // 0xdd94 - 8
};
extern __declspec(thread) LoptThread tls_8;

enum { KIND_ADDRESS = 3 };

// The kind, with the assertion behind the read: the original loads it into a register before the comparison.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Read again at every use, as the original does.
static __forceinline Tuple *NextOf(Tuple *t) { return *(Tuple *volatile *)&t->next; }
static __forceinline tagSYM *SymOf(Tuple *t) { return *(tagSYM *volatile *)&t->sym; }

// @ 0x10158100 forced 0,1,12,2,3,4,5,6,11,7,8,9,10; prio src first; reg src ebx; frame align pad; reg step edi; reg t316 ecx
Tuple *__fastcall LoptBuildNewCommonBase(Tuple *base, Tuple *t, Tuple *extra)
{
    if (Tuple::CmpLeafs(base, t)) {
        HashExpr *expr = t->sym->expr;
        base = LoptBuildNewCommonBase(base, expr->src, extra);
        if (Tuple::CmpLeafs(extra, expr->src->next)) {
            unsigned long opcode = expr->opcode;
            TupleType type = expr->type;
            Tuple *src = expr->src;
            Tuple *step;
            if (NextOf(src)) {
                tagSYM *extraSym, *nextSym;
                if (extra->kind == KIND_ADDRESS && KindOf(NextOf(src)) == KIND_ADDRESS
                    && (extraSym = SymOf(extra), nextSym = NextOf(src)->sym, SymOf(extra)->base == nextSym->base)) {
                    step = Tuple::MakeIntConst(type, NextOf(src)->sym->offset - extraSym->offset);
                } else if (!HshDependsOn(src->next, extra)) {
                    step = expr->src->next;
                } else {
                    step = Tuple::MakeHshSym(0x52d, type, expr->src->next, extra);
                    step->sym->isInductionVariable = 1;
                    LoptThread *state = &tls_8;
                    __assume(state != 0);
                    SbvSetBit(state->inductionVariables, step->sym->key);
                }
            } else step = 0;
            unsigned long translated = LoptTranslateOpcode(opcode);
            base = LoptMakeIVorRC(type, translated, base, step);
        }
    }
    return base;
}
