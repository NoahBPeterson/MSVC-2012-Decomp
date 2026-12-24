// build: /Ob1 /EHs-c-
#include "tuple.h"
#include "pool.h"
#include <map>

struct tagBV { int field_0; unsigned char field_4; };
enum tagMEMPOOL { LifetimePool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[11];
    int lifetime;                  // 0x14
};
struct LifetimeLink {
    LifetimeLink *next;
    Tuple *instr;
};
struct RefLifetimeInfo {
    Tuple *operand;
    bool field_4, field_5;
    LifetimeLink *field_8;
    LifetimeLink *field_c;
    bool field_10;
    void *states;
    bool notMerged, merged;
    tagBV *field_1c;
    char field_20[8];
    int field_28, field_2c;
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);
class RefCounting {
protected:
    LifetimeMap lifetimes;
    bool field_8;
    int lifetimeCount;
    __forceinline RefLifetimeInfo *lookup(int key) { return lifetimes[key]; }
};
class RefCountingOpt : public RefCounting {
    bool IsTrackableLifetimeInSsa(Tuple *);
    bool MergeLifetimesByExtension(Tuple *);
    bool Instr1ReachesInstr2(Tuple *, Tuple *);
    bool Instr1PostDominatesInstr2(Tuple *, Tuple *);
    bool FollowedByUse(Tuple *, RefLifetimeInfo *, Tuple *);
    Tuple *DefinedBySingleLifetime(Tuple *, RefLifetimeInfo *);
    void MergeLifetime(Tuple *, RefLifetimeInfo *, int);
};
int SsaCmpOpLeafs(Tuple *, Tuple *);

static __forceinline __int64 ValueOf(Tuple *t) { return *(__int64 *)&t->field_28; }
static __forceinline int LifetimeOf(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xe;
    __assume(mask <= 0xe);
    int r = mask ? t->sym->lifetime : 0;
    __assume(r != -1);
    return r;
}
static __forceinline void AddMergedLifetime(RefLifetimeInfo *info, int lifetime)
{
    if (!info->field_1c) {
        tagBV *bv = BvAllocPbv(LifetimePool);
        bv->field_4 = 8;
        info->field_1c = bv;
    }
    SbvSetBit(info->field_1c, lifetime);
}



__forceinline bool RefCountingOpt::FollowedByUse(Tuple *death, RefLifetimeInfo *info, Tuple *birth)
{
    for (LifetimeLink *l = info->field_c; l; l = l->next) {
        Tuple *use = l->instr;
        Tuple *leaf = use->opcode == 0x522 ? use->src->next : use->src;
        if (SsaCmpOpLeafs(leaf, birth) && Instr1PostDominatesInstr2(use, death))
            return true;
    }
    return false;
}

// Merges the lifetime that t copies from into the given one, when the source dies with its births: every death of
// the lifetime that t reaches has to be followed by a use or death of the source.
// @ 0x1004d800 open 96% type: the opcode switch (0x521 empty, 0x510/0x520/0x522 shared, default notMerged), the dst/src trackability tests, the lifetime map lookup, DefinedBySingleLifetime and the bv bit are placed right, but the original's two nested link scans (0x521 use reached by t, then 0x522/leaf/post-dominate) keep their own register state and locals ([ebp+0xf], [ebp+0xb], [ebp+8]) that this spelling reconstructs differently
void RefCountingOpt::MergeLifetime(Tuple *t, RefLifetimeInfo *info, int lifetime)
{
    int op = t->opcode;
    if (op == 0x521)
        return;
    if (op != 0x510 && op != 0x520 && op != 0x522) {
        info->notMerged = true;
        return;
    }
    if (!IsTrackableLifetimeInSsa(t->dst)) {
        info->notMerged = true;
        return;
    }
    Tuple *src = t->src;
    if (src->kind == 7 && ValueOf(src) == 0) {
        AddMergedLifetime(info, lifetime);
        return;
    }
    if (t->opcode == 0x510 || !IsTrackableLifetimeInSsa(src)) {
        info->notMerged = true;
        return;
    }
    int srcLifetime = LifetimeOf(src);
    if (srcLifetime == lifetime) {
        if (t->opcode == 0x520) {
            info->notMerged = true;
            return;
        }
        AddMergedLifetime(info, lifetime);
        return;
    }
    RefLifetimeInfo *srcInfo = lookup(srcLifetime);
    if (srcInfo->field_4) {
        info->notMerged = true;
        return;
    }
    Tuple *birth = DefinedBySingleLifetime(src, srcInfo);
    if (!birth) {
        info->notMerged = true;
        return;
    }
    bool merge;
    if (info->field_10) {
        merge = MergeLifetimesByExtension(t);
    } else {
        bool reached = false;
        merge = true;
        for (LifetimeLink *l = info->field_c; l; l = l->next) {
            Tuple *death = l->instr;
            if (death->opcode != 0x521 || !Instr1ReachesInstr2(t, death))
                continue;
            reached = true;
            if (!FollowedByUse(death, srcInfo, birth)) {
                merge = MergeLifetimesByExtension(t);
                break;
            }
        }
        if (!reached) {
            info->notMerged = true;
            return;
        }
    }
    if (!merge) {
        info->notMerged = true;
        return;
    }
    AddMergedLifetime(info, srcLifetime);
}
