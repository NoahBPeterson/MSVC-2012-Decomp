// Makes the compare and the jump for one region of a split, in a block of their own in front of the current one.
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
    static Tuple *MakeBlock();
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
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

    void setPogoInfo(Tuple *, __int64, __int64, int);
    void BtCreateCmpJccBlk(SPLIT_REGION *, unsigned long, unsigned char, __int64, __int64);
};


extern TupleType g_103e7914;                        // a 4-byte unsigned integer
extern TupleType g_103e7918;                        // an 8-byte one
extern const unsigned char TupCCInverse[];
Tuple *BtGetBlkLabel(tagBLOCK *);
tagBLOCK *FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);
int PosOfHighBit(unsigned __int64);

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

// @ 0x10043a10 forced 0,1,3,19,23,2,4,5,7,8,9,11,12,13,15,17,18,6,10,14,20/16,21,22; reg t231 ecx
void btopt::BtCreateCmpJccBlk(SPLIT_REGION *region, unsigned long op, unsigned char condition, __int64 low, __int64 high)
{
    int inverted;
    unsigned char jump;
    Tuple *label;
    if (current != target) {
        inverted = 0;
        label = BtGetBlkLabel(target);
        jump = condition;
    } else {
        inverted = 1;
        label = BtGetBlkLabel(fallthrough);
        jump = TupCCInverse[condition];
    }
    Tuple *block = Tuple::MakeBlock();
    Tuple::InsertBefore(current->first, block);
    tagBLOCK *made = FgInsertBlock(func, current, block, current->first);
    Tuple *value = Tuple::MakeSym(opcode, type, sym);
    switch (op) {
    case 0x52d: {
        // low to high
        Tuple *t = Tuple::MakeTmpBinary(0x52d, type, value, Tuple::MakeIntConst(type, low), Tuple::InsertAfter, block);
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, unsignedType, t->dst, Tuple::MakeIntConst(unsignedType, high - low),
                                           Tuple::InsertAfter, t);
        Tuple *branch = Tuple::MakeBranch(0x546, jump, label, cmp->dst, cmp, Tuple::InsertAfter, cmp);
        if (hasProfile)
            setPogoInfo(branch, region->count, otherCount, inverted);
        break;
    }
    case 0x53d: {
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type, value, Tuple::MakeIntConst(type, low), Tuple::InsertAfter, block);
        Tuple *branch = Tuple::MakeBranch(0x546, jump, label, cmp->dst, cmp, Tuple::InsertAfter, cmp);
        if (hasProfile)
            setPogoInfo(branch, region->count, otherCount, inverted);
        break;
    }
    default: {
        // The set bits of low, counted from high.
        Tuple *where = block;
        if (high != 0) {
            Tuple *tmp = Tuple::MakeTmpVar(type);
            where = Tuple::MakeBinary(0x52d, type, tmp, value, Tuple::MakeIntConst(type, -high), Tuple::InsertAfter, block);
            value = where->dst;
        }
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, unsignedType, value,
                                           Tuple::MakeIntConst(unsignedType, PosOfHighBit(low)), Tuple::InsertAfter, where);
        unsigned char above = 4;
        where = Tuple::MakeBranch(0x546, above, BtGetBlkLabel(fallthrough), cmp->dst, cmp, Tuple::InsertAfter, cmp);
        Tuple *bound = where;
        TupleType maskType = (unsigned)low == low && SizeOf(unsignedType) <= 4 ? g_103e7914 : g_103e7918;
        if (maskType.bits != unsignedType.bits) {
            Tuple *tmp = Tuple::MakeTmpVar(maskType);
            where = Tuple::MakeUnary(0x514, maskType, tmp, value, Tuple::InsertAfter, bound);
            value = tmp;
        }
        Tuple *test = Tuple::MakeTmpCompare(0x53e, maskType, Tuple::MakeIntConst(maskType, low), value,
                                            Tuple::InsertAfter, where);
        Tuple *branch = Tuple::MakeBranch(0x546, jump, label, test->dst, test, Tuple::InsertAfter, test);
        if (hasProfile) {
            setPogoInfo(bound, otherCount - otherCount / 2, otherCount / 2 + region->count, 0);
            setPogoInfo(branch, region->count, otherCount / 2, inverted);
        }
        break;
    }
    }
    current = made;
}
