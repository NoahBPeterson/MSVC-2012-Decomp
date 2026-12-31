// Whether an operand is defined by a single-use load of the store's destination with no side effects.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9[0x17];
    unsigned number;
};
#include "accessors.h"
CHECKED_READ(kind)
extern const unsigned long RegAttrib[];
// Whether an operand is a register or memory leaf, not a reserved register.
static __forceinline int IsTracked(Tuple *p)
{
    unsigned char k = Read_kind(p);
    if (!(1 << k & 0x66))
        return 0;
    if (k == 1 && p->reg && p->reg->kind == k && (RegAttrib[p->reg->number] & 4))
        return 0;
    return 1;
}
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    void *list;
};
namespace PpSsaFoldMemOpEqNS {
bool IsLoad(Tuple *);
// @ 0x10185a00 forced 0,1,2,3,4,5,6,10,11,7,8,9
bool MatchPatternHelper(Tuple *, Tuple *store, Tuple *&load, Tuple *operand)
{
    if (!IsTracked(operand))
        return false;
    Tuple *def = operand->def;
    if (!def)
        return false;
    Tuple *candidate = def->def;
    load = candidate;
    if (!IsLoad(candidate) || Tuple::CmpLeafs(candidate->src, store->dst))
        return false;
    if (tlsContext.uses[def->ssaBits >> 2].count != 1)
        return false;
    return Tuple::QuerySideEffectHelper(load, 1) ? false : true;
}
}
