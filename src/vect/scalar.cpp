// build: ltcg
// Vectoriser: scalar invariance in user variables.
#include "vect.h"

struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;
};

// What Tuple::sym points to for the operand kinds 1 and 2 here.
struct OperandSymbol {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;
};

// Read_FIELD(p) reads a member through a reference whose address is asserted. The assertion is always true and makes no
// code, but it keeps each read a value of its own: the original follows the links and tests the kind again each time.
#define REF_READ(field) \
    template<class T> static __forceinline auto Read_##field(T *p) -> decltype(p->field) \
    { \
        auto &value = p->field; \
        __assume(&value != 0); \
        return value; \
    }
REF_READ(prev)
REF_READ(kind)
REF_READ(iv)

static __forceinline VectInfo *infoOf(Tuple *loop) { return (VectInfo *)loop->field_3c; }
static __forceinline OperandSymbol *symbolOf(Tuple *t) { return (OperandSymbol *)t->sym; }

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md).
static __forceinline int registerMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Is this the link of the induction variable of the loop that the link's owner starts?
static __forceinline bool isInductionLink(Tuple *link)
{
    return link && Read_prev(link) && Read_kind(Read_prev(link)) == 0x1f && link == infoOf(Read_prev(link))->iv;
}

// The body of src/tuple/instrblock.cpp. It is here because the original keeps loop in edx over the call.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// @ 0x10174dc0 forced 0,1,2,3,4,5,6,9,10,11,12,14,16,13,15/7,8; frame align pad
bool __fastcall VECT_ScalarIsInvariantUserVar(Tuple *t, Tuple *loop)
{
    VectInfo *info = infoOf(loop);
    if (t == Read_iv(info))
        return false;
    unsigned char kind = Read_kind(t);
    if (registerMask(Read_kind(t)) && !(registerMask(Read_kind(t)) && symbolOf(t)->definition) &&
        isInductionLink(t->prev) && Read_iv(info) == t->prev)
        return false;
    if (kind != 2 || symbolOf(t)->kind == 3)
        return false;
    Tuple *link = t->prev;
    if (!link)
        return false;
    Tuple *def = link->prev;
    if (def->kind == 0x17)
        return true;
    if (Tuple::FindBlock(def)->loop != loop)
        return true;
    return false;
}
