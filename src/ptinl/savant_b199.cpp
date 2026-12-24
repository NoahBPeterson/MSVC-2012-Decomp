// Functions of ptinl.obj, bp.obj and optimize.obj: the benefit of a partial inline,
// and Pogo's post-dominator sets.
enum tagMEMPOOL { Pool0, MEMPOOL_ONE, POOL_TWO };

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple;

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;               // +0x0c
    char field_10[8];
    Tuple *definition;          // +0x18
    char field_1c[0xc];
    long offset;                // +0x28
};

class Tuple {
public:
    void *vtable;               // +0x00
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d
    unsigned char field_e;      // +0x0e
    unsigned char condition;    // +0x0f
    TupleType type;             // +0x10
    int field_14;               // +0x14
    int field_18;               // +0x18
    int field_1c;               // +0x1c
    unsigned short line;        // +0x20
    unsigned short field_22;    // +0x22
    union {
        tagSYM *sym;            // +0x24 of a leaf
        unsigned char field_24; // +0x24 of an instruction
    };
    int field_28;               // +0x28
    int field_2c;               // +0x2c
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34
    int field_38;               // +0x38

    static void DetachInstrMemRefRegs(Tuple *t);
};

Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
void OptChangeDstType(Tuple *t, TupleType type);

enum {
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPSHR = 0x537,
    OP_CONDSET = 0x552,
};

#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)

// The compiler's thread-local state (thread offset 0 in this file's link). The fields are the
// ones these functions read: the post-dominator set array and block count of bp.obj, and the
// optimizer's "tree changed" flag at 0xf6ec.
struct tagBV;
struct ThreadState {
    char field_0[0xb9c0];
    tagBV **postDoms;           // 0xb9c0
    char field_b9c4[0xdc50 - 0xb9c4];
    unsigned long blockCount;   // 0xdc50
    char field_dc54[0xeaec - 0xdc54];
    int field_eaec;             // 0xeaec
    int field_eaf0;             // 0xeaf0
    char field_eaf4[0xeb34 - 0xeaf4];
    int field_eb34;             // 0xeb34
    int field_eb38;             // 0xeb38
    char field_eb3c[0xeb44 - 0xeb3c];
    int field_eb44;             // 0xeb44
    int field_eb48;             // 0xeb48
    int field_eb4c;             // 0xeb4c
    char field_eb50[0xeb60 - 0xeb50];
    int field_eb60;             // 0xeb60
    char field_eb64[0xf6ec - 0xeb64];
    int treeChanged;            // 0xf6ec
    char field_f6f0[0x1073c - 0xf6f0];
    int field_1073c;            // 0x1073c
};
__declspec(thread) ThreadState tls_0;
#define TREE_CHANGED (tls_0.treeChanged)

// ---------------------------------------------------------------------------
// PogoFindPostDominators (bp.obj): post-dominator sets of a flowgraph, one bit
// vector per block, iterated from the exit block backwards.

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];


struct tagBV {
    BitWord *words;
    int pool : 8;
    unsigned bitCount : 24;
};

struct tagARC {
    tagARC *nextOut;                 // +0
    void *field_4;
    void *field_8;
    struct tagBLOCK *destination;    // +0xc
};

struct tagBLOCK {
    tagBLOCK *next;                  // +0
    tagBLOCK *prev;                  // +4
    void *field_8;                   // +8
    tagARC *outgoing;                // +0xc
    char field_10[0xc];
    Tuple *field_1c;                 // +0x1c
    Tuple *field_20;                 // +0x20
    char field_24[0x7c];
    tagBV *bv_a0;                    // +0xa0
    char field_a4[4];
    tagBV *bv_a8;                    // +0xa8
    char field_ac[0xc];
    int number;                      // +0xb8
    char field_bc[0x14];
    __int64 field_d0;                // +0xd0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    void *symbol;
    int field_4;
    tagFLOWGRAPH *graph;            // +8
};

tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long bits);
void __fastcall FbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall FbvSetAll(tagBV *bv, unsigned long bits);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall BvFreePbv(tagBV *bv);
char *__fastcall getmem(unsigned pool, unsigned size);

static __forceinline void setAllBits(tagBV *bv, unsigned long bits)
{
    BitWord *w = bv->words;
    unsigned last = ((bits + 63) >> 6) - 1;
    unsigned word;
    for (word = 0; word < last; ++word)
        *w++ = ~(BitWord)0;
    unsigned base = word << 6;
    unsigned rem = bits - base;
    if (rem == 64)
        *w = ~(BitWord)0;
    else if (rem) {
        for (unsigned i = 0; i < rem; ++i)
            *w |= BIT_masks[(i + base) & 63];
    }
}

static __forceinline void andBits(tagBV *dst, const tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out &= *in;
        ++out;
        ++in;
    } while (--count);
}

static __forceinline void setBit(tagBV *bv, unsigned long bit)
{
    BitWord *word = &bv->words[bit >> 6];
    *word |= BIT_masks[bit & 63];
}

static __forceinline int equalBits(const tagBV *a, const tagBV *b)
{
    unsigned ca = a->bitCount, cb = b->bitCount;
    if (ca != cb)
        return 0;
    unsigned n = (ca + 63) >> 6;
    const BitWord *wb = b->words;
    for (unsigned k = 0; k < n; ++k)
        if (a->words[k] != wb[k])
            return 0;
    return 1;
}

static __forceinline void copyBits(tagBV *dst, const tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out++ = *in++;
    } while (--count);
}

// The array of sets. The assertion makes c2 read its address again at each use.
static __forceinline tagBV **PostDoms()
{
    tagBV **sets = tls_0.postDoms;
    __assume(sets != 0);
    return sets;
}

// @ 0x1006f2d0 forced 0,1,2,4,5,6,7,8,10,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,32,33,34,35,36,28,29,30,31,9,3,11; speed on; reg _out$1 ecx; reg _ca$1 edx; reg _k$1 edi; reg _scratch$1 edi; prio _w$1 first; frame align pad; cse L29#1 off
void __fastcall PogoFindPostDominators(tagFUNC *func)
{
    tls_0.postDoms = (tagBV **)getmem(8, tls_0.blockCount * 4);

    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        unsigned long bits = tls_0.blockCount;
        tagBV *bv = BvAllocPbv(POOL_TWO);
        bv->bitCount = bits;
        bv->words = (BitWord *)getmem(2, ((bits + 63) >> 6) * 8);
        bv->pool = POOL_TWO;
        tls_0.postDoms[b->number] = bv;
        if (b->outgoing)
            FbvSetAll(tls_0.postDoms[b->number], tls_0.blockCount);
        else
            FbvSetBit(tls_0.postDoms[b->number], b->number);
    }

    tagBV *scratch = FbvCreate(POOL_TWO, tls_0.blockCount);
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->last; b; b = b->prev) {
            if (!b->outgoing)
                continue;
            setAllBits(scratch, tls_0.blockCount);
            for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut)
                andBits(scratch, tls_0.postDoms[arc->destination->number]);
            setBit(scratch, b->number);
            if (!equalBits(scratch, PostDoms()[b->number])) {
                copyBits(PostDoms()[b->number], scratch);
                changed = 1;
            }
        }
    } while (changed);

    BvFreePbv(scratch);
}

// ---------------------------------------------------------------------------
// PtInlComputeBenefit (ptinl.obj): the inlining benefit of every call site
// whose callee is a partial-inline candidate, weighted by the profile counts.

struct tagNODEDATA {
    tagBV *params;          // 0x00: the parameters of the call, as a bit vector
    int *weights;           // 0x04: one weight per parameter
    int field_8;            // 0x08
    int field_c;            // 0x0c
    __int64 field_10;       // 0x10
    __int64 field_18;       // 0x18
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9a];
    tagNODEDATA *field_9a;   // 0x9a
    char field_9e[0x51];
    unsigned char field_ef; // 0xef
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned field_3b;      // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *node; // 0x58
    char field_5c[0x32];
    int field_8e;           // 0x8e
    char field_92[0x5d];
    unsigned char field_ef; // 0xef
};
#pragma pack(pop)

struct tagINLSAVINGS {
    int field_0;            // 0x00
    int field_4;            // 0x04
    int field_8;            // 0x08
    int field_c;            // 0x0c
    int field_10;           // 0x10
    int field_14;           // 0x14
    int field_18;           // 0x18
    int field_1c;           // 0x1c
    int field_20;           // 0x20
};

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};

void __fastcall BpComputeFlowgraphProbabilities(tagFUNC *func);
void __fastcall BpComputeFrequencies(tagFUNC *func);
tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
tagINLSAVINGS *__fastcall InlBenefit(tagCALLGRAPHNODE *node, Tuple *call, tagFUNC *func, int pogo);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
int __fastcall WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index);

void __fastcall PtInlComputeBenefit(tagFUNC *func);

