// build: ltcg
// For each block of a group of tests, the sets of values that reach it; at the end, the values of the two outcomes.
#include <string.h>

struct tagFUNC;
struct tagBLOCK;
class Tuple;
enum TyBaseType { TY_UNSIGNED = 2 };
enum TyFEAlign { FE_ALIGN_NONE = 0 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, FE_ALIGN_NONE); }
    __forceinline TupleType &operator=(const TupleType &other) { bits = other.bits; return *this; }
    __int64 MaxInt() const;
    __int64 MinInt() const;
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned type;
    int field_14;
    Tuple *prev;
    char field_1c[0xc];
    __int64 value;                                  // 0x28: of a constant
    Tuple *src;
    Tuple *dst;
};

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[12];
    Tuple *first;
    Tuple *last;
    char field_24[0x94];
    int number;
    char field_bc[0x14];
    __int64 count;                                  // 0xd0
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
};
struct INTERVAL_LIST {
    __int64 low, high, cost;
    INTERVAL_LIST *next;
};
struct CaseRange {
    __int64 low, high, cost;
};

class btopt {
    tagFUNC *func;
    int field_4;
    __int64 high;                                   // 0x08: the largest value of the type
    __int64 low;                                    // 0x10: the smallest
    tagBLOCK *firstBlock;                           // 0x18: of the group
    tagBLOCK *lastBlock;                            // 0x1c
    char field_20[8];
    tagSYM *sym;                                    // 0x28
    int field_2c;
    TupleType type;                                 // 0x30: of the tested value
    TupleType unsignedType;                         // 0x34
    char field_38[8];
    unsigned __int64 mask;                          // 0x40
    tagBLOCK *inBlock;                              // 0x48: where a value in the set goes
    tagBLOCK *outBlock;                             // 0x4c
    unsigned long opcode;                           // 0x50
    char field_54[8];
    int isUnsigned;                                 // 0x5c
    char field_60[8];
    INTERVAL_LIST *freeIntervals;                   // 0x68
    INTERVAL_LIST *intervals[130];                  // 0x6c: one list for each block, and for the two outcomes
    short field_274;
    CaseRange groups[2][130];                       // 0x278
    unsigned short counts[2];                       // 0x1ad8
    tagBLOCK *current;                              // 0x1adc
    unsigned count;                                 // 0x1ae0
    unsigned target0;                               // 0x1ae4
    unsigned target1;                               // 0x1ae8
    int field_1aec;
    int field_1af0;
    tagARC *branchArc;                              // 0x1af4
    int failed;                                     // 0x1af8
    char field_1afc[0x2da8 - 0x1afc];
    int hasProfile;                                 // 0x2da8

    INTERVAL_LIST *addNewInterval(__int64, __int64, __int64, INTERVAL_LIST *);
    void BtAddInterval(int, __int64, __int64, __int64);
    void BtSplitSatByEQ(int, __int64);
    void BtSplitSatByLT(int, __int64);
    void BtSplitSatByLE(int, __int64);
    void BtSplitSatByJA(int, __int64, __int64);
    tagARC *getArcMatchingFirstIdx(unsigned long, unsigned long);
    int BTComputeSATs();

    __forceinline void SetTargets(unsigned a, unsigned b)
    {
        field_1aec = 0;
        field_1af0 = 0;
        target0 = a;
        target1 = b;
    }
};

unsigned __int64 leftShiftOne(unsigned short);
extern const unsigned char TupCCReverse[];

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

static __forceinline unsigned char KindOf(tagSYM *sym)
{
    unsigned char kind = sym->kind;
    __assume(sym != 0);
    return kind;
}

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

// @ 0x10042900 forced 0,4,5,7,8,9,10,14,11,12,13,15,16,19,27,28,30,31,33,46,49,26,51,52,53,54,55,56,57,59,60,61,62,63,64,65,67,68,69,34,35,36,37,39,41,17,18,1,2,3,44,45,42,43,20,25,21,23,24,40,29,32,38,50,66,47,58/6,22,48; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; cse L60#1 off; cse L60#2 off; cse L62#1 off; cse L62#2 off; copyprop L111#10 off; reg _value$1 edx; reg t1002 ecx; frame align pad
int btopt::BTComputeSATs()
{
    int base = firstBlock->number;
    unsigned outside = lastBlock->number - base + 2;
    failed = 0;
    field_274 = 0;
    unsigned char kind = KindOf(sym);
    unsigned long op;
    if (kind == 3 || kind == 4 || kind == 5 || kind == 6)
        op = 0x4fc;
    else
        op = 0x4fd;
    opcode = op;
    high = type.MaxInt();
    low = -type.MinInt();
    unsigned short size = SizeOf(type);
    unsignedType = TupleType(TY_UNSIGNED, size);
    __int64 bits = leftShiftOne(size * 8);
    bits--;
    mask = bits;
    isUnsigned = (type.bits & 0x1f000) == 0x2000;
    for (int k = 0; k < 130; k++)
        intervals[k] = 0;
    intervals[0] = addNewInterval(low, high, hasProfile ? firstBlock->count : 0x80, 0);
    unsigned inIndex = inBlock->number - base;
    unsigned outIndex = outBlock->number - base;

    tagBLOCK *block = firstBlock;
    if (block != lastBlock->next) {
        int i = 0;                                  // set only when there is a block: the original does so after the test
        do {
            current = block;
            i++;
            count = firstBlock->number - block->number + 0x80;
            int arcs = 0;
            unsigned farthest = 0;
            for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut) {
                arcs++;
                unsigned index = arc->destination->number - base;
                if (farthest < index)
                    farthest = index;
            }
            if (farthest == outIndex)
                farthest = outside;
            else if (farthest == inIndex)
                farthest = outside - 1;

            if (arcs == 1) {
                SetTargets(farthest, 0);
                for (INTERVAL_LIST *p = intervals[i - 1]; p; p = p->next)
                    BtAddInterval(0, p->low, p->high, hasProfile ? p->cost : count);
            } else {
                Tuple *branch = block->last->prev;
                Tuple *compare = branch->prev;
                Tuple *constant = compare->src;
                Tuple *value;
                int swapped;
                if (KindOf(constant->next) == 7) {
                    swapped = 0;
                    value = constant;
                    constant = constant->next;
                } else {
                    value = constant->next;
                    swapped = 1;
                }
                if (value->kind == 2) {
                    __int64 limit = constant->value;            // read first, and no if: keeps limit in edx:ecx
                    unsigned char condition = branch->condition & 0x1f;
                    switch (swapped ? TupCCReverse[condition] : condition) {
                    case 1:
                        SetTargets(farthest, i);
                        if (hasProfile)
                            branchArc = getArcMatchingFirstIdx(farthest, i);
                        BtSplitSatByEQ(i - 1, limit);
                        break;
                    case 2:
                        SetTargets(i, farthest);
                        if (hasProfile)
                            branchArc = getArcMatchingFirstIdx(i, farthest);
                        BtSplitSatByEQ(i - 1, limit);
                        break;
                    case 3:
                        SetTargets(farthest, i);
                        BtSplitSatByLT(i - 1, limit);
                        break;
                    case 4:
                        SetTargets(i, farthest);
                        BtSplitSatByLE(i - 1, limit);
                        break;
                    case 5:
                        SetTargets(farthest, i);
                        BtSplitSatByLE(i - 1, limit);
                        break;
                    default:
                        SetTargets(i, farthest);
                        BtSplitSatByLT(i - 1, limit);
                        break;
                    }
                } else {
                    // value - first <= last
                    __int64 first = compare->prev->src->next->value;
                    __int64 last = first + constant->value;
                    SetTargets(farthest, i);
                    BtSplitSatByJA(i - 1, first, last);
                }
            }

            INTERVAL_LIST *list = intervals[i - 1];
            if (list) {
                INTERVAL_LIST *tail = list;
                INTERVAL_LIST *next;
                while ((next = tail->next) != 0)
                    tail = next;
                tail->next = freeIntervals;
                freeIntervals = list;
            }
            block = block->next;
        } while (block != lastBlock->next);
    }
    if (failed)
        return 0;

    for (int group = 0; group < 2; group++) {
        INTERVAL_LIST *list = intervals[outside - 1 + group];
        if (list) {
            CaseRange *row = groups[group];
            int n = 0;
            INTERVAL_LIST *p = list;
            while (p->next) {
                row[n] = *(CaseRange *)p;
                n++;
                p = p->next;
            }
            row[n] = *(CaseRange *)p;
            counts[group] = n + 1;
            p->next = freeIntervals;
            freeIntervals = list;
        } else {
            counts[group] = 0;
        }
    }
    return 1;
}
