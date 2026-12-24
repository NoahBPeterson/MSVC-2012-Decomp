// build: ltcg
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct SsaUse {
    Tuple **link;
    Tuple *instruction;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
struct ThreadState { char field_a0[0x114cc - 0xa0]; SsaDefUses *defUses; };
// The whole-program link places this at offset 0xa0 of the thread block.
extern __declspec(thread) ThreadState tls_a0;
void SsaRemoveAllUses(Tuple *);

void SsaAddAllUses(Tuple *);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
unsigned long MapOpcode(unsigned long op);
Tuple *PpExtraCompare(Tuple *t, tagSYM **sym, int a, int b, int *changed);
int PpSsaIsIntConst(Tuple *t, __int64 *value);
// The caller keeps the tuple in ecx over this call, so its body stands here (src/peeps/condcode.cpp matches it).
struct TupleCondition { char field_0[0xf]; unsigned char condition : 5; };
__declspec(noinline) unsigned char CCPTupCondcode(Tuple *t)
{
    switch ((unsigned long)t->opcode) {
    case 0xff: case 0x100: case 0x546:
        return ((TupleCondition *)t)->condition;
    case 0x27: case 0x27b: return 2;
    case 0x26: case 0x27a: return 1;
    case 0x2a: case 0x27e: return 11;
    case 0x2e: case 0x282: return 3;
    case 0x31: case 0x285: return 4;
    case 0x28: case 0x27c: return 9;
    case 0x24: case 0x278: return 7;
    case 0x29: case 0x27d: return 8;
    case 0x25: case 0x279: return 10;
    case 0x2f: case 0x283: return 6;
    case 0x30: case 0x284: return 5;
    case 0x2b: case 0x27f: return 12;
    case 0x2c: case 0x280: return 13;
    case 0x2d: case 0x281: return 14;
    case 0x22: case 0x276: return 15;
    case 0x23: case 0x277: return 16;
    case 0x552:
        return (unsigned char)t->field_3c;
    }
    return 0;
}

void CCPChangeCC(Tuple *t, unsigned char cc);

struct CompareInfo {
    char field_0[0x20];
    Tuple *restart;
};

// The barrier keeps the load of the kind apart from its compare.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}
static __forceinline int IsIntegerType(Tuple *t)
{
    int mask = (1 << t->type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }

// The jump table entries for condition codes 1 through 9.
// Codes 1, 2, 4 and 5 stay valid; 7 and unknown codes fall back to PpExtraCompare.
static __forceinline bool CanRewriteZeroCompare(Tuple *t)
{
    unsigned number = (unsigned)t->dst->field_14 >> 2;
    SsaDefUses *all = tls_a0.defUses;
    if (!all[number].count)
        return true;
    if (all[number].count != 1)
        return false;
    Tuple *user = tls_a0.defUses[number].list->instruction;
    switch (CCPTupCondcode(user)) {
    case 1: case 2: case 4: case 5:
        break;
    case 6: CCPChangeCC(user, 12); break;
    case 3: CCPChangeCC(user, 11); break;
    case 8: CCPChangeCC(user, 2); break;
    case 9: CCPChangeCC(user, 1); break;
    default: return false;
    }
    return true;
}

// @ 0x1018b170 forced 0,1,2,3,4,5,21,22,23,24,26,27,7,8,9,10,6,25/11,12,13,14,15,16,17,18,19,20; frame align pad; swap 70; reg t422 ecx
int PpSsaExtraCompare(Tuple *t, Tuple **out)
{
    int converted = 0;
    int changed = 0;
    Tuple *src = t->src;
    if (t->opcode == 0x2a4) {
        if (src->kind != KIND_REG || KindOf(NextOf(src)) != KIND_REG || Tuple::CmpLeafs(src, NextOf(src)))
            return 0;
        if (!IsIntegerType(t->src->next))
            return 0;
        converted = 1;
        Tuple *zero = Tuple::MakeIntConst(NextOf(t->src)->type, 0);
        PpSsaTupReplaceSrc(t, t->src->next, zero);
        t->opcode = MapOpcode(0x32);
    } else if (src->kind == KIND_REG && KindOf(NextOf(src)) == KIND_REG) {
        __int64 value;
        if (PpSsaIsIntConst(NextOf(src), &value) && !value && CanRewriteZeroCompare(t)) {
            SsaRemoveAllUses(t);
            Tuple::ReplaceSrc(t, t->src->next, t->src);
            t->opcode = MapOpcode(0x2a4);
            SsaAddAllUses(t);
            *out = ((CompareInfo *)t->field_2c)->restart;
            return 1;
        }
    }

    {
    tagSYM *sym;
    Tuple *result = PpExtraCompare(t, &sym, 1, 1, &changed);
    // The two reads become one load after the test.
    int done;
    if (!converted)
        done = changed;
    else if (!(done = changed)) {
            t->opcode = MapOpcode(0x2a4);
            PpSsaTupReplaceSrc(t, t->src->next, t->src);
    }
    if (done)
        *out = ((CompareInfo *)result->field_2c)->restart;
    return done;
    }
}
