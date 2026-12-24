// Merge tracked definitions and points-at information for an operand.
// Preserve the flag only through the supported expression opcodes.
#include "tuple.h"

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
extern __declspec(thread) tagBV *tls_5c8[];
tagBV *BvAllocPbv(tagMEMPOOL);
tagBV *SymReachingDefs(tagSYM *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
tagSYM *ItfCheckForMBarg(Tuple *);
tagPAS *AddToPas(tagPAS *, tagSYM *, int);

// Return the mask itself to keep the AND before the definition check.
static __forceinline int HasSymbol(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100d07a0 open 90% frame: a smaller local frame, a duplicated tail test and the intrinsic case still inline
int ProcessOprBeingTrackedAux(Tuple *t, tagBV *bv, DEFINFO *info, int flag, int *out)
{
    int result = 0;
    for (;;) {
        if (t->operandFlags & 0x80)
            return 0;
        if (t->kind == 5)
            t = t->src;
        unsigned char kind = t->kind;
        if (!kind)
            return 0;
        if (kind > 2) {
            if (kind == 3) {
                info->pas = AddToPas(info->pas, t->sym->base, 8);
                if (!flag)
                    *out = 0;
                return 0;
            }
            if (kind == 6)
                return 1;
            return 0;
        }
        if (HasSymbol(t) && t->sym->def) {
            Tuple *def = t->sym->def;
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
        defs->nextFree = tls_5c8[bucket];
        tls_5c8[bucket] = defs;
    }
    return 0;
}
