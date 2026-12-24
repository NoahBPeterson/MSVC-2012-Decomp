// build: /GS /Oy
// Rebuild a floating-point constant load as an integer move, folding a matching use.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(dst)

union tagYMMVALTYPE {
    unsigned words[8];
    double lanes[4];
};
struct tagSYM {
    char pad_0[0x18];
    Tuple *definition;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *end;
};
struct BlockList {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char pad_0[8];
    BlockList *blocks;
};

struct PerThread {
    char pad_8[0xdd20];
    int field_dd28;
};
struct ThreadBlock {
    char pad_0[8];
    PerThread state;
};
extern __declspec(thread) ThreadBlock tls_0;
extern TupleType g_103e7938;
int __fastcall MscIsFloatOrVectorConstant(Tuple *src, tagYMMVALTYPE *value);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

// The small getter keeps the second kind check after the per-thread gate.
static __forceinline unsigned char Kind(Tuple *t)
{
    return t->kind;
}

// Whether `kind` is in the mask `kinds`; the mask is a parameter by value, so the result is an `and`, not a test.
static __forceinline int IsOneOf(unsigned char kind, int kinds)
{
    kinds &= 1 << kind;
    return kinds;
}

// @ 0x1016ad10 forced 0,1,2,20,21,3,19,4,5,6,7,8,9,11,13,14,15,16,18,12,17/10; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align on; reg _at$1#1 eax; reg s283#1 eax; copyprop L24#3 off
void __fastcall GrgAvoidFpConstantLoads(tagFUNC *fn)
{
    Tuple *end = fn->blocks->last->end;
    Tuple *next;
    for (Tuple *t = fn->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        Tuple *use = 0;
        tagYMMVALTYPE value;
        if (t->opcode != 0x159 || !MscIsFloatOrVectorConstant(t->src, &value))
            continue;

        Tuple *target;
        if (Kind(Read_dst(t)) == KIND_REG) {
            PerThread *tls = &tls_0.state;
            if (!tls->field_dd28 || !IsOneOf(Kind(Read_dst(t)), 6) || !Read_dst(t)->sym->definition)
                continue;
            use = Tuple::FindUse(t, &target);
            if (!use || use->opcode != 0x159 || Kind(Read_dst(use)) == KIND_REG)
                continue;
        }
        Tuple *constant = Tuple::MakeIntConst(g_103e7938, value.words[0]);
        // `target` is the out parameter of FindUse too, so the value is held in `at` as well.
        Tuple *at;
        if (use)
            target = at = use;
        else
            target = at = t;
        Tuple *move = Tuple::MakeUnary(0x13b, g_103e7938, Read_dst(at), constant,
                                       Tuple::InsertBefore, at);
        if (Kind(Read_dst(move)) == 2)
            Read_dst(move)->sym = SymMakeEquiv(Read_dst(move)->sym, g_103e7938, 0, 0);
        Read_dst(move)->type = g_103e7938;
        move->line = target->line;
        Tuple::Remove(t, 0);
        if (use)
            Tuple::Remove(use, 0);
        next = move->next;
    }
}
