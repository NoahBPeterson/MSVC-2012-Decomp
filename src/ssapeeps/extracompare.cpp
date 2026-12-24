#include "tuple.h"

struct SsaUse {
    Tuple **link;
    Tuple *instruction;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
extern __declspec(thread) SsaDefUses *tls_114cc;
void SsaRemoveAllUses(Tuple *);

void SsaAddAllUses(Tuple *);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
unsigned long MapOpcode(unsigned long op);
Tuple *PpExtraCompare(Tuple *t, tagSYM **sym, int a, int b, int *changed);
int PpSsaIsIntConst(Tuple *t, __int64 *value);
unsigned char CCPTupCondcode(Tuple *t);
void CCPChangeCC(Tuple *t, unsigned char cc);

struct CompareInfo {
    char field_0[0x20];
    Tuple *restart;
};

// The nine jump table entries for condition codes 1 through 9.
// Codes 1, 2, 4 and 5 stay valid; 7 and unknown codes fall back to PpExtraCompare.
static __forceinline bool CanRewriteZeroCompare(Tuple *t)
{
    SsaDefUses &uses = tls_114cc[(unsigned)t->dst->field_14 >> 2];
    if (!uses.count)
        return true;
    if (uses.count != 1)
        return false;
    Tuple *user = uses.list->instruction;
    switch (CCPTupCondcode(user)) {
    case 1: case 2: case 4: case 5:
        break;
    case 3: CCPChangeCC(user, 11); break;
    case 6: CCPChangeCC(user, 12); break;
    case 8: CCPChangeCC(user, 2); break;
    case 9: CCPChangeCC(user, 1); break;
    default: return false;
    }
    return true;
}

// @ 0x1018b170 open 82% layout: the condition-code switch stays in the hot body and the scratch frame has one extra slot
int PpSsaExtraCompare(Tuple *t, Tuple **out)
{
    int converted = 0;
    int changed = 0;
    Tuple *src = t->src;
    if (t->opcode == 0x2a4) {
        if (src->kind != KIND_REG || src->next->kind != KIND_REG || Tuple::CmpLeafs(src, src->next))
            return 0;
        if (!((1u << t->src->next->type.BaseType()) & 0x1e))
            return 0;
        converted = 1;
        Tuple *zero = Tuple::MakeIntConst(t->src->next->type, 0);
        PpSsaTupReplaceSrc(t, t->src->next, zero);
        t->opcode = MapOpcode(0x32);
    } else if (src->kind == KIND_REG && src->next->kind == KIND_REG) {
        __int64 value;
        if (PpSsaIsIntConst(src->next, &value) && !value && CanRewriteZeroCompare(t)) {
            SsaRemoveAllUses(t);
            Tuple::ReplaceSrc(t, t->src->next, t->src);
            t->opcode = MapOpcode(0x2a4);
            SsaAddAllUses(t);
            *out = ((CompareInfo *)t->field_2c)->restart;
            return 1;
        }
    }

    tagSYM *sym;
    Tuple *result = PpExtraCompare(t, &sym, 1, 1, &changed);
    if (converted && !changed) {
        t->opcode = MapOpcode(0x2a4);
        PpSsaTupReplaceSrc(t, t->src->next, t->src);
    }
    if (changed)
        *out = ((CompareInfo *)result->field_2c)->restart;
    return changed;
}
