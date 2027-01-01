// Hoisting the conversion of a loop's induction variable (lur.obj).
#include "symbol.h"
extern TupleType g_103e7fc4;        // the type of an address

struct SsaRegister {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9[0x20 - 9];
    unsigned long number;           // 0x20
};


struct tagLOOP;
enum SR_Action { SR_None = 0 };


extern const unsigned long RegAttrib[];     // bit 2: a register the compiler does not follow

unsigned long MapOpcode(unsigned long opcode);
bool LurIVMayOverflow(tagLOOP *loop, Tuple *iv);
int LurIsIvInstr(Tuple *t, SR_Action action);
Tuple *LurTryStrengthReduceVar(tagLOOP *loop, Tuple *iv, TupleType type, SR_Action action);
void LurInsertTreeForSrc(Tuple *t, Tuple *src);
void SduRemoveTree(Tuple *t);

static __forceinline int KindIn(Tuple *t, int set)
{
    int mask = 1 << t->kind;
    mask &= set;
    __assume(mask >= 0);
    return mask;
}

static __forceinline int IsInteger(const TupleType &type)
{
    int mask = 1 << type.Base();
    mask &= 0x1e;
    __assume(mask >= 0);
    return mask;
}

// t converts a 4-byte integer, an induction variable of the loop, to 8 bytes. When the variable cannot overflow, a wide
// one is made in its place, and the conversion goes.
// @ 0x1004a320 forced 0,2,6,7,8,9,10,11,12,13,14,15,16,21,22,3,4/1,5,17,18,19,20; frame align pad; reg _src$1 edx; reg _loop$1 edi; reg _sym$1 ecx; cse L3#4 off; cse L3#5 off; order 10 11 < 12
void LurTryHoistConvert(tagLOOP *loop, Tuple *t)
{
    Tuple *src = t->src;
    if (!KindIn(src, 6) && !KindIn(src, 0x60))
        return;
    if (src->kind == 1 && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->number] & 4))
        return;
    if (!src->udLink || !IsInteger(src->type) || !IsInteger(t->dst->type) || t->type.Size() != 8 ||
        src->type.Size() != 4)
        return;
    if (LurIVMayOverflow(loop, src))
        return;
    Tuple *iv = t->src->udLink->udLink;
    if (!LurIsIvInstr(iv, SR_None))
        return;
    Tuple *wide = LurTryStrengthReduceVar(loop, iv, g_103e7fc4, SR_None);
    if (!wide)
        return;
    if (KindIn(t->dst, 6) && t->dst->sym->definition) {
        Tuple *leaf;
        Tuple *user = Tuple::FindUse(t, &leaf);
        Tuple *by = Tuple::ReplaceSrc(user, leaf, wide);
        by->udLink = wide;
        by->field_14_u32 &= ~3;
        SduRemoveTree(t);
        LurInsertTreeForSrc(user, by);
    } else {
        Tuple *old = t->src;
        t->opcode_u32 = MapOpcode(0x510);
        if (KindIn(old, 6)) {
            // volatile: the original reads the definition again for the call.
            tagSYM *sym = old->sym;
            if (*(Tuple *volatile *)&sym->definition)
                SduRemoveTree(sym->definition);
        }
        Tuple::ReplaceSrc(t, old, wide);
        t->src->udLink = wide;
        t->src->field_14_u32 &= ~3;
        LurInsertTreeForSrc(t, t->src);
    }
}
