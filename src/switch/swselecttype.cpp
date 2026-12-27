// build: ltcg
// Picks the cheapest kind of code for a run of cases: compares, a jump table, or a table of bytes.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagFUNC { char field_0[0x5c]; unsigned flags; };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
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
    Tuple *field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
};
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 low;
    __int64 high;
    Tuple *label;
    int field_1c;
    __int64 field_20;
    __int64 field_28;
    __int64 field_30;
    __int64 field_38;
};
#include "accessors.h"
CHECKED_READ(size)
// Per goal: the most cases for a linear search, field 1, the density, field 3.
extern const unsigned Switch_Parameters[][4];
// The switch limits for the current optimization goal.
static __forceinline const unsigned (&Limits())[4]
{
    return Switch_Parameters[tlsContext.favorSpeed == 0];
}
__declspec(noinline) int InDPStubProcessing()
{
    return ((tagFUNC *&)tlsContext.funcSymbol) && ((tagFUNC *)tlsContext.funcSymbol)->flags & 0x8000000;
}
unsigned long SwMdJumpTableSize(long, unsigned long, unsigned);
unsigned long SwMdLinearSearchSize(casenode_st *, int);
// @ 0x10165a40 forced 0,2,3,18,4,5,6,7,15,17,8,9,10,11,16,1/12,13,14; conv ?SwMdJumpTableSize@@YIKJKI@Z dead=0
int SwSelectType(casenode_st *node, unsigned __int64 range, unsigned long cases, long count, unsigned targets, Tuple *t)
{
    if (InDPStubProcessing())
        return 1;
    if (cases < Limits()[0])
        return 0;
    if (t->type.Size() <= 8) {
        if (tlsContext.favorSpeed) {
            if (range < 0xff || cases * 4 >= range)
                return 1;
        } else if ((unsigned long)range == range) {
            unsigned long table = SwMdJumpTableSize(count, (unsigned long)range, targets);
            if (SwMdLinearSearchSize(node, count) > table)
                return 1;
        }
    }
    return 2;
}
