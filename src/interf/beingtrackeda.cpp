// Merge tracked definitions and points-at information for an operand.
// Preserve the flag only through the supported expression opcodes.
#include "tuple.h"
#include "context.h"

struct tagBV {
    tagBV *nextFree;
    signed char pool;
};

struct tagSYM {
    unsigned field_0;
    tagSYMBOL *fe;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[8];
    Tuple *def;
};

struct tagINTR_INFO {
    unsigned __int64 flags;
    char pad_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];

struct tagPAS;
struct DEFINFO {
    int field_0;
    tagPAS *pas;
    tagBV *defs;
};
enum tagMEMPOOL { DefPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
tagBV *SymReachingDefs(tagSYM *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
tagSYM *ItfCheckForMBarg(Tuple *);
tagPAS *AddToPas(tagPAS *, tagSYM *, int);

// The assertion after the read keeps the load apart from the test.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline Tuple *DefOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->def;
}

// Return the mask itself to keep the AND before the definition check.
static __forceinline int HasSymbol(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100d07a0 forced 0,1,4,6,7,11,12,13,17,18,19,20,2,3,8,9,10,21,22,23,26,36,27,28,29,31,24,25,34,35,38,14,32,30,15,16,33,5,37/39,40; frame align pad; counts entry=1000 bi@1.0=0:0:0 bi@89.0=0:0:0 fill; speed off; tailmerge L33,L38#1 off
int ProcessOprBeingTrackedAux(Tuple *t, tagBV *bv, DEFINFO *info, int flag, int *out)
{
    int result = 0;
    for (;;) {
        if (t->operandFlags & 0x80)
            return 0;
        if (KindOf(t) == 5)
            t = t->src;
        switch (t->kind) {
        case 1:
        case 2:
            break;
        case 3:
            info->pas = AddToPas(info->pas, t->sym->base, 8);
            if (!flag)
                *out = 0;
            return 0;
        case 6:
            return 1;
        default:
            return 0;
        }
        if (HasSymbol(t) && DefOf(t->sym)) {
            Tuple *def = DefOf(t->sym);
            if (def->opcode == 0x53d)
                return 0;
            if (def->kind == 0xe)
                return 1;
            if (def->kind == 0x12) {
                unsigned __int64 attrs = Intrin_attrs[def->intrinNum].flags;
                if (attrs & 0x10000) {
                    t = def->src;
                    flag = 0;
                    continue;
                }
                if (attrs & 0x20000) {
                    t = def->src->next;
                    flag = 0;
                    continue;
                }
                if (def->intrinNum == 0xdf) {
                    tagSYM *arg = ItfCheckForMBarg(def);
                    if (arg) {
                        info->pas = AddToPas(info->pas, arg, 8);
                        return 0;
                    }
                }
                return 1;
            }
            if (def->opcode != 0x52c && def->opcode != 0x514)
                flag = 0;
            for (Tuple *src = def->src; src; src = src->next)
                if (ProcessOprBeingTrackedAux(src, bv, info, flag, out))
                    result = 1;
            return result;
        }
        break;
    }
    tagSYM *sym = t->sym;
    if (!(sym->flags & 8))
        return 1;
    tagBV *defs = SymReachingDefs(sym, bv);
    if (!info->defs) {
        tagBV *set = BvAllocPbv(DefPool);
        set->pool = DefPool;
        info->defs = set;
    }
    SbvOr(info->defs, defs);
    if (defs) {
        SbvFreeList(defs);
        int bucket = defs->pool;
        defs->nextFree = tlsContext.freeVectors[bucket];
        tlsContext.freeVectors[bucket] = defs;
    }
    return 0;
}
