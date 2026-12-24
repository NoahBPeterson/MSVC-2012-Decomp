// Whether the lifetime of a node can be merged by extension (refcounting.obj).
#include "pool.h"
#include <map>

struct tagSYM;
struct tagBV { int field_0; unsigned char field_4; };
enum tagMEMPOOL { LifetimePool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);

struct tagBLOCK { char pad[0xac]; unsigned field_ac; };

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
    unsigned field_14;            // 0x14
    Tuple *prev;                  // 0x18
    int field_1c;
    int line;                     // 0x20
    union { tagSYM *sym; struct { unsigned short field_24; unsigned char lifetimeFlags; }; };
    int field_28;
    tagBLOCK *block;              // 0x2c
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

struct tagSSAUse { Tuple **leaf; Tuple *instr; };
struct tagSSARec {
    unsigned count;               // 0x00
    int field_4;
    tagSSAUse *uses;              // 0x08
};
extern __declspec(thread) tagSSARec *tls_114cc;

int SsaCmpOpLeafs(Tuple *, Tuple *);

static __forceinline int LifetimeKey(Tuple *operand)
{
    unsigned mask = (1u << operand->kind) & 0xe;
    __assume(mask <= 0xe);
    return mask ? operand->sym->lifetime : 0;
}

// @ 0x1017b900 open 94% regalloc: 0x20 frame vs 0x18, with the SSA-use exceptions and the final destination scan still in line
bool RefCountingOpt::MergeLifetimesByExtension(Tuple *node)
{
    Tuple *dst = node->dst;
    Tuple *src = node->src;
    RefLifetimeInfo *dstInfo = lookup(LifetimeKey(dst));
    int sourceKey = LifetimeKey(src);
    RefLifetimeInfo *srcInfo = lookup(sourceKey);
    Tuple *single = DefinedBySingleLifetime(src, srcInfo);
    if (!single || !srcInfo->field_c)
        return false;
    for (LifetimeLink *link = srcInfo->field_c; link; link = link->next) {
        Tuple *instr = link->instr;
        if (Instr1ReachesInstr2(node, instr)) {
            if (instr->opcode != 0x521 || !SsaCmpOpLeafs(instr->src, single))
                return false;
        }
    }
    for (LifetimeLink *dest = dstInfo->field_c; dest; dest = dest->next) {
        if (dest->instr == node || !Instr1ReachesInstr2(node, dest->instr))
            continue;
        for (LifetimeLink *link = srcInfo->field_c; link; link = link->next) {
            Tuple *instr = link->instr;
            if (instr->opcode == 0x521 && Instr1ReachesInstr2(dest->instr, instr))
                return false;
        }
    }
    Tuple *def = single->prev;
    Tuple *producer = def->prev;
    if (producer->opcode == 0x529)
        return false;
    unsigned index = def->field_14 >> 2;
    unsigned count = tls_114cc[index].count;
    for (unsigned i = 0; i < count; ++i) {
        tagSSAUse *use = &tls_114cc[index].uses[i];
        Tuple *instr = use->instr;
        if (instr == node)
            continue;
        if (instr->opcode == 0x522 && instr->src->next == *use->leaf)
            return false;
        if (instr->lifetimeFlags & 2) {
            if (Instr1ReachesInstr2(instr, node) || Instr1ReachesInstr2(node, instr))
                return false;
        } else if (instr->opcode == 0x529)
            return false;
    }
    if (node->block->field_ac != producer->block->field_ac)
        return false;
    if (node->opcode == 0x522) {
        LifetimeLink *link = dstInfo->field_c;
        while (link && link->instr->opcode != 0x521)
            link = link->next;
        if (!link)
            return false;
    }
    node->lifetimeFlags |= 2;
    if (!dstInfo->field_20) {
        tagBV *bv = BvAllocPbv(LifetimePool);
        bv->field_4 = 8;
        dstInfo->field_20 = bv;
    }
    SbvSetBit(dstInfo->field_20, sourceKey);
    return true;
}
