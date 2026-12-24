// Counting what a loop is made of, for the choice of how often to unroll it (lur.obj).

struct tagSYM;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned type;                                   // 0x10
    int field_14;
    Tuple *prev;                                     // 0x18
    int field_1c;
    int field_20;
    tagSYM *sym;                                     // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                      // 0x30
    Tuple *dst;                                      // 0x34
};

enum { TUPLE_IS_INSTR = 1 };                         // Tuple::flags
enum { KIND_INDIR = 6 };                             // Tuple::kind
enum { OP_MUL = 0x52e, OP_DIV = 0x534, OP_REM = 0x535, OP_53D = 0x53d };
enum { TYPE_BASE_MASK = 0x1f000, TYPE_FLOAT = 0x5000 };

struct tagBLOCK {
    tagBLOCK *next;                                  // 0
    char field_4[0x18];
    Tuple *first;                                    // 0x1c
    Tuple *last;                                     // 0x20
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *header;                                // 0x14
    tagBLOCK *latch;                                 // 0x18
};

int LurAdmissibleTuple(tagLOOP *loop, Tuple *t);
int LurCheapDivision(tagLOOP *loop, Tuple *t);
int LurIsDoubleIndirLoad(tagLOOP *loop, Tuple *leaf);

// Is the leaf a constant? (The assertion keeps the read of the kind apart from the shift.)
static __forceinline int isConstant(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

// Is the leaf a register, a symbol or memory?
static __forceinline int isValue(Tuple *t)
{
    int mask = (1 << t->kind) & 0x7e;
    if (!mask)
        return 0;
    return mask;
}

// Returns 0 when the loop has a tuple that must not be copied. The link knows that LurAdmissibleTuple does not read
// its first argument.
// @ 0x10087f90 forced 0,1,18,19,20,23,24,25,26,27,28,29,31,32,33,34,35,2,3,4,7,12,13,16,17,21,22,5,6,8,9,10,36,37,39,40,41,30,38,14,15,11; conv ?LurAdmissibleTuple@@YIHPAUtagLOOP@@PAVTuple@@@Z dead=0
int LurCountTuples(tagLOOP *loop, int *tupleCount, int *blockCount, int *loadCount, int *storeCount,
                   int *sourceCount, int *destinationCount, int *floatCount, int *multiplyCount,
                   int *divisionCount, int *float53dCount, int *doubleIndirCount, int *alwaysZero)
{
    int tuples = 0;
    int divisions = 0;
    int blocks = 0;
    int stores = 0;
    int loads = 0;
    int doubleIndirs = 0;
    int float53ds = 0;
    int multiplies = 0;
    int floats = 0;
    int destinations = 0;
    int sources = 0;

    for (tagBLOCK *block = loop->header; block != loop->latch->next; block = block->next) {
        ++blocks;
        for (Tuple *t = block->first->next; t != block->last; t = t->next, ++tuples) {
            if (!LurAdmissibleTuple(loop, t))
                return 0;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            if ((t->type & TYPE_BASE_MASK) == TYPE_FLOAT) {
                ++floats;
                if (t->opcode == OP_53D)
                    ++float53ds;
            } else if (t->opcode == OP_MUL) {
                if (!isConstant(t->src) && !isConstant(t->src->next))
                    ++multiplies;
            }
            if (t->opcode == OP_DIV || t->opcode == OP_REM) {
                if (!LurCheapDivision(loop, t))
                    ++divisions;
            }
            for (Tuple *s = t->src; s; s = s->next) {
                if (isValue(s))
                    ++sources;
                if (s->kind == KIND_INDIR) {
                    ++loads;
                    if (LurIsDoubleIndirLoad(loop, s->src))
                        ++doubleIndirs;
                }
            }
            for (Tuple *d = t->dst; d; d = d->next) {
                if ((1 << d->kind) & 0x7e)
                    ++destinations;
                if (d->kind == KIND_INDIR)
                    ++stores;
            }
        }
    }

    *tupleCount = tuples;
    *blockCount = blocks;
    *loadCount = loads;
    *storeCount = stores;
    *sourceCount = sources;
    *destinationCount = destinations;
    *floatCount = floats;
    *multiplyCount = multiplies;
    *divisionCount = divisions;
    *float53dCount = float53ds;
    *doubleIndirCount = doubleIndirs;
    *alwaysZero = 0;
    return 1;
}
