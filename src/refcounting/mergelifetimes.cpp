// build: /Ob1 /EHs-c-
// Merges every lifetime with those it flows into, then marks which lifetimes ended up merged.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *inlineList;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    unsigned char get_isRefPtr();
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *end;
};
struct FlowGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};
struct tagSYMLINK {
    int field_0;
    int field_4;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9, field_a, field_b;
    tagSYMLINK *owner;
    int field_10;
    int lifetime;
    Tuple *def;
    char field_1c[0x15];
    unsigned char flags_31;
};
struct BottomUpInformation {
};
struct tagFUNCINFO {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;
    char field_21[0x13];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x11];
    unsigned callconv : 7;
    unsigned field_50 : 25;
    char field_54[4];
    tagFUNCINFO *info;
};
#pragma pack(pop)
#include "pool.h"
#include <map>
struct tagBV { int field_0; unsigned char field_4; };
enum tagMEMPOOL { LifetimePool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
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
    void MergeLifetime(Tuple *, RefLifetimeInfo *, int);
    bool LifetimeIsMerged(int, tagBV *);
    void MergeLifetimes(tagFUNC *);
};
// @ 0x1004e700 forced 0,1,2,4,6,7,8,9,10,11,12,13,14,15,16,17,18,19,5,3
void RefCountingOpt::MergeLifetimes(tagFUNC *func)
{
    for (int i = 1; i < lifetimeCount + 1; i++) {
        RefLifetimeInfo *info = lookup(i);
        if (info->field_5)
            continue;
        if (info->field_4) {
            info->notMerged = true;
            continue;
        }
        if (info->field_10)
            info->notMerged = true;
        for (LifetimeLink *l = info->field_8; l; l = l->next)
            MergeLifetime(l->instr, info, i);
        for (LifetimeLink *l = info->field_c; l; l = l->next)
            MergeLifetime(l->instr, info, i);
    }
    tagBV *visited = BvAllocPbv(LifetimePool);
    visited->field_4 = 8;
    for (int i = 1; i < lifetimeCount + 1; i++) {
        if (!lookup(i)->field_5) {
            SbvFreeList(visited);
            LifetimeIsMerged(i, visited);
        }
    }
}
