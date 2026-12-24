// Whether the lifetime of a node can be merged by extension (refcounting.obj).
#include "pool.h"
#include "accessors.h"
#include <map>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagBV { int field_0; unsigned char field_4; };
enum tagMEMPOOL { LifetimePool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);

class Tuple {
public:
    void *field_0;                // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned typeBits;            // 0x10
    unsigned ssaBits;             // 0x14: the number of an SSA leaf's record, times 4
    Tuple *ud_link;               // 0x18: an operand's definition, a definition's instruction
    int field_1c;
    int line;                     // 0x20
    union {
        tagSYM *sym;              // 0x24: of a leaf
        struct {
            unsigned short field_24;
            unsigned char instrFlags;  // 0x26: of an instruction
            unsigned char field_27;
        };
    };
    int field_28;
    struct RegionInfo *region;    // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
};

struct tagSYM {
    int field_0;
    void *symbol;
    unsigned char kind;
    unsigned char field_9, field_a, field_b;
    void *owner;
    int field_10;
    int lifetime;                 // 0x14
};
struct RegionInfo {
    char field_0[0xac];
    int field_ac;                 // 0xac
};
struct LifetimeLink {
    LifetimeLink *next;           // 0x00
    Tuple *instr;                 // 0x04
};
struct RefLifetimeInfo {
    Tuple *operand;               // 0x00
    bool field_4, field_5;
    LifetimeLink *field_8;         // 0x08
    LifetimeLink *field_c;        // 0x0c
    bool field_10;
    void *states;                 // 0x14
    int field_18;                 // 0x18
    bool notMerged, merged;
    tagBV *field_20;              // 0x20
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

CHECKED_READ(instr)

class RefCounting {
protected:
    LifetimeMap lifetimes;
    bool field_8;
    int lifetimeCount;
    __forceinline RefLifetimeInfo *lookup(int key) { return lifetimes[key]; }
};
class RefCountingOpt : public RefCounting {
    bool MergeLifetimesByExtension(Tuple *);
    bool Instr1ReachesInstr2(Tuple *, Tuple *);
    Tuple *DefinedBySingleLifetime(Tuple *, RefLifetimeInfo *);
};

struct tagSSAUse { Tuple **link; Tuple *instr; };
struct tagSSARec {
    unsigned count;               // 0x00
    int field_4;
    tagSSAUse *uses;              // 0x08
};
extern __declspec(thread) tagSSARec *tls_114cc;

int SsaCmpOpLeafs(Tuple *, Tuple *);

// The lifetime number of a symbol operand, 0 for any other operand.
static __forceinline int LifetimeOf(Tuple *t)
{
    int mask = (1 << t->kind) & 0xe;
    if (!mask)
        return 0;
    return t->sym->lifetime;
}

// @ 0x1017b900 forced 0,7,2,8,4,9,10,11,12,34,35,13,14,15,18,19,20,21,22,37,39,48,49,36,29,30,45,46,47,6,16,17,24,25,26,27,28,43,44,42,23,1,3,5,31/38,40,41,52,53,33,50,51,32~; conv ?Instr1ReachesInstr2@RefCountingOpt@@AAE_NPAVTuple@@0@Z dead=0; conv ?DefinedBySingleLifetime@RefCountingOpt@@AAEPAVTuple@@PAV2@PAURefLifetimeInfo@@@Z dead=0; counts entry=1000 bi@53.0=0:0:0 bi@77.0=0:0:0 bi@101.0=0:0:0 fill; speed off; reg def edx; reg release edx; reg version ecx; prio count last; prio dstInfo 32; reg dstInfo#3 eax
bool RefCountingOpt::MergeLifetimesByExtension(Tuple *node)
{
    Tuple *dst = node->dst;
    Tuple *src = node->src;
    RefLifetimeInfo *dstInfo = lookup(LifetimeOf(dst));
    int srcLifetime = LifetimeOf(src);
    RefLifetimeInfo *srcInfo = lookup(srcLifetime);
    Tuple *single = DefinedBySingleLifetime(src, srcInfo);
    if (!single)
        return false;
    LifetimeLink *link = srcInfo->field_c;
    if (!link)
        return false;
    for (; link; link = link->next) {
        Tuple *instr = link->instr;
        if (Instr1ReachesInstr2(node, instr)) {
            if (instr->opcode != 0x521)
                return false;
            if (!SsaCmpOpLeafs(instr->src, single))
                return false;
        }
    }
    for (link = dstInfo->field_c; link; link = link->next) {
        if (node == Read_instr(link))
            continue;
        if (!Instr1ReachesInstr2(node, Read_instr(link)))
            continue;
        for (LifetimeLink *other = srcInfo->field_c; other; other = other->next) {
            Tuple *instr = other->instr;
            if (instr->opcode == 0x521 && Instr1ReachesInstr2(Read_instr(link), instr))
                return false;
        }
    }
    Tuple *def = single->ud_link;
    Tuple *defInstr = def->ud_link;
    if (defInstr->opcode == 0x529)
        return false;
    unsigned i = 0;
    tagSSARec *recs = tls_114cc;
    __assume(recs != 0);
    unsigned version = def->ssaBits >> 2;
    unsigned count = recs[version].count;
    for (; i < count; i++) {
        tagSSAUse *use = &tls_114cc[version].uses[i];
        Tuple *instr = use->instr;
        if (instr == node)
            continue;
        if (instr->opcode == 0x522 && instr->src->next == *use->link)
            return false;
        if (instr->instrFlags & 2) {
            if (Instr1ReachesInstr2(instr, node))
                return false;
            if (Instr1ReachesInstr2(node, instr))
                return false;
        } else if (instr->opcode == 0x529)
            return false;
    }
    if (node->region->field_ac != defInstr->region->field_ac)
        return false;
    if (node->opcode == 0x522) {
        LifetimeLink *release = dstInfo->field_c;
        for (;; release = release->next) {
            if (!release)
                return false;
            if (release->instr->opcode == 0x521)
                break;
        }
    }
    node->instrFlags |= 2;
    if (!dstInfo->field_20) {
        tagBV *bv = BvAllocPbv(LifetimePool);
        bv->field_4 = 8;
        dstInfo->field_20 = bv;
    }
    SbvSetBit(dstInfo->field_20, srcLifetime);
    return true;
}
