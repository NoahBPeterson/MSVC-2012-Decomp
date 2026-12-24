// build: ltcg
// Turns one switch-like group of tests into its cheapest code: a mask test, an arithmetic series or a tree of compares.
#include <stdlib.h>
#include <intrin.h>

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;
class Tuple;
typedef void (*Insertion)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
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
    TupleType type;
    char field_14[0x1c];
    Tuple *src;
    Tuple *dst;

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void MoveAfter(Tuple *where, Tuple *t);
    static Tuple *MakeBlock();
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *label, Tuple *flags, Tuple *compare,
                             Insertion, Tuple *where);
};

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    char field_10[8];
    __int64 count;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[12];
    Tuple *first;
    char field_20[0x98];
    int number;
};
struct SPLIT_REGION {
    __int64 low;
    __int64 high;
    __int64 count;
    unsigned short isLeaf;
    int field_1c;
};

class btopt {
    tagFUNC *func;
    char field_4[0x14];
    tagBLOCK *firstBlock;                           // 0x18: of the group
    tagBLOCK *lastBlock;                            // 0x1c
    unsigned short blockCount;                      // 0x20
    Tuple *where;                                   // 0x24: the new code goes behind it
    tagSYM *sym;                                    // 0x28
    int field_2c;
    TupleType type;                                 // 0x30: of the tested value
    TupleType unsignedType;                         // 0x34
    char field_38[0x10];
    tagBLOCK *inBlock;                              // 0x48: where a value in the set goes
    tagBLOCK *outBlock;                             // 0x4c
    unsigned long opcode;                           // 0x50
    int field_54;
    Tuple *lastDef;                                 // 0x58
    char field_5c[0x1ad8 - 0x5c];
    unsigned short counts[2];                       // 0x1ad8
    char field_1adc[0x24];
    union {
        SPLIT_REGION regions[131];                  // 0x1b00
        struct { __int64 mask, match, offset; } sunflower;
        struct { __int64 base, span, step; } series;
    };
    short last;                                     // 0x2b60: the last region
    char field_2b62[0x2d70 - 0x2b62];
    tagBLOCK *current;                              // 0x2d70
    tagBLOCK *target;                               // 0x2d74
    tagBLOCK *fallthrough;                          // 0x2d78
    int field_2d7c;
    __int64 inCount;                                // 0x2d80
    __int64 outCount;                               // 0x2d88
    __int64 targetCount;                            // 0x2d90
    __int64 otherCount;                             // 0x2d98
    tagBLOCK *profiled;                             // 0x2da0
    int field_2da4;
    int hasProfile;                                 // 0x2da8

    short BtSunflowerCheck();
    short BtCheckArithmeticSeries();
    short BtEstimateSplitCodeCost();
    void BtCodeGenBasedOnMatch(short);
    void BtCreateBlk(long);
    void initPogoInfo(int);
    void setPogoInfo(Tuple *, __int64, __int64, int);
    void BtCodeGen();
};

struct ThreadState {
    char field_0[0xde48];
    unsigned char changed;
};
// The start of the thread's block; the state stands 8 bytes in.
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

int __cdecl orderComp(const void *, const void *);
Tuple *BtGetBlkLabel(tagBLOCK *);
tagBLOCK *FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);

// Defined in btopt.cpp; it stands here because the link lets BtCodeGen rely on the registers it leaves alone.
__declspec(noinline) void btopt::initPogoInfo(int which)
{
    if (which == 0) {
        targetCount = inCount;
        otherCount = outCount;
    } else {
        targetCount = outCount;
        otherCount = inCount;
    }
}

// @ 0x10043d60 forced 0,1,3,4,5,6,7,8,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,60,61,9,10,33,34,35,36,37,38,39,55,56,57,58,64,2,31,32,49,50,51,59,48,29,40,41,42,43,44,45,46,47,30,52,62,63,54,53/66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,65,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,111,112,113,114,115,116,105,106,107,108,109,110,117,118,119,120; lines docs/forced/10043d60.txt
void btopt::BtCodeGen()
{
    tagBLOCK *cur = lastBlock->next;
    int firstEmpty = counts[0] == 0;
    int secondEmpty = counts[1] == 0;
    tagBLOCK *range = 0;
    short flower, arith, split;
    unsigned char cc;

    if (hasProfile) {
        profiled = firstBlock;
        unsigned short low = (unsigned short)firstBlock->number;
        unsigned short high = (unsigned short)lastBlock->number;
        inCount = 0;
        for (tagARC *arc = inBlock->incoming; arc; arc = arc->nextIn) {
            int number = arc->source->number;
            if (number >= low && number <= high)
                inCount += arc->count;
        }
        if (inCount < 0)
            inCount = 0;
        outCount = 0;
        for (tagARC *arc = outBlock->incoming; arc; arc = arc->nextIn) {
            int number = arc->source->number;
            if (number >= low && number <= high)
                outCount += arc->count;
        }
        if (outCount < 0)
            outCount = 0;
    }
    if (inBlock != cur) {
        range = lastBlock->outgoing->destination;
        cur = lastBlock;
        blockCount--;
    }
    if (!firstEmpty && !secondEmpty) {
        flower = BtSunflowerCheck();
        if (flower < 0) {
            arith = BtCheckArithmeticSeries();
            if (arith < 0) {
                split = BtEstimateSplitCodeCost();
                if (split < 0)
                    return;
            }
        }
    }
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    state->changed = 1;
    cc = 1;
    if (lastDef) {
        Tuple::MoveAfter(where, lastDef);
        where = lastDef;
    }
    tagBLOCK *dest;
    if (secondEmpty) {
        dest = inBlock;
    } else if (firstEmpty) {
        dest = outBlock;
    } else {
        if (range) {
            if (range == inBlock)
                inBlock = cur;
            else if (range == outBlock)
                outBlock = cur;
        }
        if (flower >= 0) {
            unsigned char condition;
            Tuple *value = Tuple::MakeSym(opcode, type, sym);
            Tuple *bound = 0;
            tagBLOCK *in, *out;
            if (flower > 1) {
                Tuple *block = Tuple::MakeBlock();
                Tuple::InsertBefore(cur->first, block);
                in = FgInsertBlock(func, cur, block, cur->first);
                Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type, value, Tuple::MakeIntConst(type, sunflower.match), Tuple::InsertAfter, block);
                tagBLOCK *other;
                if (cur == inBlock) {
                    condition = flower == 2 ? 1 : 2;
                    other = outBlock;
                } else {
                    condition = flower == 3 ? 1 : 2;
                    other = inBlock;
                }
                bound = Tuple::MakeBranch(0x546, condition, BtGetBlkLabel(other), cmp->dst, cmp, Tuple::InsertAfter, cmp);
                cur = in;
                out = flower == 2 ? outBlock : inBlock;
            } else {
                in = inBlock;
                out = outBlock;
            }
            Tuple *block = Tuple::MakeBlock();
            Tuple::InsertBefore(cur->first, block);
            current = FgInsertBlock(func, cur, block, cur->first);
            Tuple *t = Tuple::MakeTmpBinary(0x52c, unsignedType, value, Tuple::MakeIntConst(type, -sunflower.offset),
                                            Tuple::InsertAfter, block);
            t = Tuple::MakeTmpBinary(0x531, unsignedType, t->dst, Tuple::MakeIntConst(unsignedType, sunflower.mask),
                                     Tuple::InsertAfter, t);
            Tuple *cmp = Tuple::MakeTmpCompare(0x53d, unsignedType, t->dst, Tuple::MakeIntConst(type, 0), Tuple::InsertAfter, t);
            tagBLOCK *other;
            if (cur == in) {
                condition = flower == 1 ? 1 : 2;
                other = out;
            } else {
                condition = flower == 0 ? 1 : 2;
                other = in;
            }
            Tuple *branch = Tuple::MakeBranch(0x546, condition, BtGetBlkLabel(other), cmp->dst, cmp, Tuple::InsertAfter, cmp);
            if (hasProfile) {
                initPogoInfo(flower % 2);
                if (bound) {
                    setPogoInfo(branch, otherCount - otherCount / 3, targetCount + otherCount / 3, 0);
                    setPogoInfo(bound, targetCount, otherCount / 3, (bound->condition & 0x1f) == 1);
                } else {
                    setPogoInfo(branch, targetCount, otherCount, condition == 2);
                }
            }
        } else if (arith >= 0) {
            Tuple *block = Tuple::MakeBlock();
            Tuple::InsertBefore(cur->first, block);
            current = FgInsertBlock(func, cur, block, cur->first);
            Tuple *value = Tuple::MakeSym(opcode, type, sym);
            Tuple *tmp = Tuple::MakeTmpVar(type);
            target = arith == 0 ? inBlock : outBlock;
            fallthrough = arith == 0 ? outBlock : inBlock;
            Tuple *t = Tuple::MakeBinary(0x52d, type, tmp, value, Tuple::MakeIntConst(type, series.base),
                                         Tuple::InsertAfter, block);
            Tuple *cmp = Tuple::MakeTmpCompare(0x53d, unsignedType, t->dst, Tuple::MakeIntConst(unsignedType, series.span), Tuple::InsertAfter, t);
            _ReadWriteBarrier();  // keeps the load of the next compare first, as in the original
            Tuple *bound = Tuple::MakeBranch(0x546, 4, BtGetBlkLabel(fallthrough), cmp->dst, cmp, Tuple::InsertAfter, cmp);
            t = Tuple::MakeTmpBinary(0x531, type, tmp, Tuple::MakeIntConst(type, series.step - 1),
                                     Tuple::InsertAfter, bound);
            cmp = Tuple::MakeTmpCompare(0x53d, type, t->dst, Tuple::MakeIntConst(type, 0), Tuple::InsertAfter, t);
            tagBLOCK *other = target;
            if (cur == other) {
                other = fallthrough;
                cc = 2;
            }
            Tuple *branch = Tuple::MakeBranch(0x546, cc, BtGetBlkLabel(other), cmp->dst, cmp, Tuple::InsertAfter, cmp);
            if (hasProfile) {
                initPogoInfo(arith);
                setPogoInfo(bound, otherCount - otherCount / 2, targetCount + otherCount / 2, 0);
                setPogoInfo(branch, targetCount, otherCount / 2, cc == 2);
            }
        } else {
            last = -1;
            BtCodeGenBasedOnMatch(split);
            qsort(regions, last + 1, sizeof(SPLIT_REGION), orderComp);
            if (hasProfile) {
                initPogoInfo(split);
                __int64 sum = 0;
                for (short i = last; i >= 0; i--)
                    sum += regions[i].count;
                if (sum < targetCount) {
                    __int64 missing = targetCount - sum;
                    short n = last + 1;
                    __int64 share = missing / n;
                    short rest = (short)(missing % n);
                    for (short i = last; i >= 0; i--) {
                        regions[i].count += share;
                        if (i == rest)
                            share++;
                    }
                } else if (sum > targetCount) {
                    __int64 surplus = sum - targetCount;
                    for (short i = last; i >= 0; i--) {
                        __int64 share = (i + surplus) / (i + 1);
                        if (regions[i].count < share)
                            share = regions[i].count;
                        surplus -= share;
                        regions[i].count -= share;
                    }
                }
            }
            target = split == 0 ? inBlock : outBlock;
            fallthrough = split == 0 ? outBlock : inBlock;
            current = inBlock->number < outBlock->number ? inBlock : outBlock;
            for (short i = last; i >= 0; i--)
                BtCreateBlk(i);
        }
        dest = current;
    }
    Tuple::MakeBranch(0x547, 0, BtGetBlkLabel(dest), 0, 0, Tuple::InsertAfter, where);
}
