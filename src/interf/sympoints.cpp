// Compute the per-access points-at list and its flattened symbol bits.
#include "context.h"
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL : int;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV;

struct tagSYMBOL;
struct tagSYM;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};

struct Access {
    Access *next;
    unsigned index;
    union { unsigned sourceIndex; tagBV *points; };
    tagSYM *base;
    int size;
    unsigned flags;
};

struct SymInfo {
    char field_0[8];
    Access *accesses;
    tagSYM *aliases;
};

struct tagSYM {
    int field_0;
    tagSYMBOL *fe;
    unsigned char kind, flags;
    char field_a[2];
    tagSYM *owner;
    tagSYM *next;
    char field_14[0x14];
    long offset;
    char field_2c[0xc];
    union { SymInfo *info; tagPAS *uses; };
    union { unsigned long bit; tagBV *bits; };
};

struct PasEntry {
    int field_0;
    tagPAS *list;
    char field_8[0x10];
};

tagPAS *AddToPas(tagPAS *, tagSYM *, int);
void SetDerefSymBits(tagSYM *, tagBV *, int, int);
void SbvSetBit(tagBV *, unsigned long);
void FbvSetBit(tagBV *, unsigned long);

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
unsigned char SbvTestBit(tagBV *, unsigned long);
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
tagBV *BvAllocPbv(tagMEMPOOL);
tagBV *FbvInit(tagBV *, tagMEMPOOL, unsigned long);
void FbvOr(tagBV *, tagBV *);
int WpaSymIsUserRestrict(tagSYM *);
int WpaSymCanBeRestrict(tagSYM *);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);

// @ 0x100708f0 forced 0,1,2,3,4,5,6,9,10,11,12,14,16,26,17,18,20,22,23,25,15,27,28,29,30,31,32,33,34,37,38,39,40,42,43,44,45,46,47,50,19~,24,7,8,35,36,13,41,48,49,21; reg item ecx
void ComputeSymPointsAtSets(tagSYM *sym, unsigned first, unsigned size, int clear)
{
    int allRestricted = 1;
    for (Access *a = sym->info->accesses; a; a = a->next) {
        if (tlsContext.pasLists[a->index])
            continue;
        int restricted = (sym->flags & 8) && sym->kind != 12 &&
            (WpaSymIsUserRestrict(sym) ||
             (WpaSymCanBeRestrict(sym) && !SSGetIsWpaNoRestrict(sym->owner->fe)));

        unsigned index = a->index;
        int unknown = 0, mark = 0;
        tagMEMPOOL pool = (tagMEMPOOL)1;
        tlsContext.pasSets[index] = FbvInit(BvAllocPbv(pool), pool, size);
        tagPAS *list = 0;
        tagSBVNEXTPOS pos;
        for (int bit = SbvNextEx(a->points, &pos); bit != -1; bit = SbvNextEx(0, &pos)) {
            if ((a->flags & 1) && !SbvTestBit(tlsContext.tls_ec8c, bit))
                continue;
            if (bit < (int)first) {
                mark = unknown = 1;
                continue;
            }
            for (tagPAS *p = ((PasEntry *&)tlsContext.pasDefinitions)[bit].list; p; p = p->next) {
                tagSYM *item = p->sym;
                if (item->kind == 12) {
                    mark = 1;
                    if (item != tlsContext.tls_ec30 && !item->uses)
                        continue;
                }
                if (item->kind == 14) {
                    restricted = 1;
                    SetDerefSymBits(item, tlsContext.pasSets[index], -1, 0);
                } else if (item == tlsContext.tls_ec30) {
                    unknown = 1;
                } else {
                    list = AddToPas(list, item, 0);
                }
            }
        }
        if (!restricted) {
            allRestricted = 0;
            if (mark) {
                tagSBV *node = SbvGetOrAddNode(tlsContext.tls_ec84, index);
                node->bits |= BIT_masks[index & 63];
            }
            if (unknown)
                list = AddToPas(list, tlsContext.tls_ec30, 0);
        }
        if (!list && !restricted) {
            list = AddToPas(0, tlsContext.tls_ec30, 0);
            SbvSetBit(tlsContext.tls_ec84, index);
        }
        tlsContext.pasLists[index] = list;
        for (tagPAS *p = list; p; p = p->next) {
            if (p->sym->kind == 12)
                FbvOr(tlsContext.pasSets[index], p->sym->bits);
            else
                FbvSetBit(tlsContext.pasSets[index], p->sym->bit);
        }
    }
    if (clear && allRestricted)
        sym->bit = 0;
}
