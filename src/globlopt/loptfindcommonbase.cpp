// Finds the nearest variable that both induction variables are built on.
#include "bitvector.h"

struct tagSYM;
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
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagIV {
    int field_0[3];
    Tuple *base;                    // 0x0c
};
struct tagGOPTLIST;
struct tagSYM {
    int field_0[2];
    unsigned char kind;             // 0x08
    char field_9[0xf];
    Tuple *def;                     // 0x18
    tagIV *iv;                      // 0x1c
    unsigned number;                // 0x20
    int field_24;
    int offset;                     // 0x28
    char field_2c[0xe];
    unsigned char flags3a;          // 0x3a
    char field_3b[0x21];
    void *uses;                     // 0x5c
    tagGOPTLIST *folded;            // 0x60
};
enum tagMEMPOOL { MEMPOOL_0 };
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *set, unsigned long index);
void SbvAnd(tagBV *set, tagBV *other);
unsigned char SbvTestBit(tagBV *set, unsigned long index);
void SbvFree(tagBV *set);

// @ 0x10158230 forced 0,1,2,3,5,6,7,11,8,9,12,13,14,15,17,18,4,10,16; prio _basesOfA$1 last
Tuple *LoptFindCommonBase(Tuple *a, Tuple *b)
{
    tagBV *basesOfA = BvAllocPbv((tagMEMPOOL)9);
    basesOfA->pool = 9;
    for (tagSYM *sym = a->sym; sym; sym = sym->iv ? sym->iv->base->sym : 0)
        SbvSetBit(basesOfA, sym->number);
    tagBV *basesOfB = BvAllocPbv((tagMEMPOOL)9);
    basesOfB->pool = 9;
    for (tagSYM *sym = b->sym; sym; sym = sym->iv ? sym->iv->base->sym : 0)
        SbvSetBit(basesOfB, sym->number);
    SbvAnd(basesOfA, basesOfB);
    do {
        tagSYM *sym = a->sym;
        if (SbvTestBit(basesOfA, sym->number))
            break;
        a = sym->iv ? sym->iv->base : 0;
    } while (a);
    SbvFree(basesOfA);
    SbvFree(basesOfB);
    return a;
}
