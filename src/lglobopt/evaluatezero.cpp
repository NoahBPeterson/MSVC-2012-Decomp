// build: ltcg /O2
// Global data-flow over one block: which dwords of the XMM registers are known to be zero.
//
// Every XMM register has four bits, one for each 32-bit part. For each instruction that writes an XMM
// register the function builds two sets, the parts the instruction defines (`kill`) and the parts that
// are zero afterwards (`gen`), and updates the running set: in = (in & ~kill) | gen. Along the way it
// rewrites instructions that the zero parts make simpler (LgoRemoveOrConvertToXor, LgoMakeFullRegMov,
// LgoCheckNConvertToPackedOperation) and narrows destinations.
//
// Compiled for speed, as the profile had it. The macros below keep the forty cases readable; each expands to
// the calls the original makes one after the other.
struct tagBLOCK;

struct tagSYM {                          // a register symbol is 100 bytes
    char pad_0[0xc];
    tagSYM *field_c;                     // the symbol of the whole register
    char pad_10[0x10];
    unsigned field_20;                   // register number
    char pad_24[0x40];
};

struct SbvNode;
struct tagBV {
    union {
        SbvNode *head;                   // of a sparse set
        unsigned *bits;
        unsigned __int64 *words;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned size : 24;                  // in bits
};

#pragma pack(push, 4)
struct SbvNode {
    unsigned base;                       // number of the first bit
    unsigned __int64 bits;
    SbvNode *next;
};
#pragma pack(pop)
#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    SbvNode *node;
    unsigned __int64 bits;
};
#pragma pack(pop)

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // Out of line without __forceinline once a profile is replayed; the original has it inline.
    __forceinline TupleType(const TupleType &o) : bits(o.bits) {}
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
};

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    unsigned opcode;                                   // 0x08
    unsigned char kind, flags, field_e, condition;     // 0x0c
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    tagBLOCK *block;                                   // 0x1c
    unsigned short line, field_22;                     // 0x20
    tagBV *regs;                                       // 0x24, of a register-set operand
    tagSYM *sym;                                       // 0x28
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34

    unsigned long get_opcode();
    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void __fastcall Remove(Tuple *, int);
    static void __fastcall Free(Tuple *);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                        // +0x1c
    Tuple *last;                         // +0x20
};

struct Node {
    Node *next;
    Tuple *tuple;
};
struct tagBlkInfo {
    char pad_0[0xc];
    int hasXmmDef;                       // +0xc
    Node *tuples;                        // +0x10, what LgoAddTuples collects
};

struct GlobalState {
    char pad_0[0x364];
    unsigned char field_364;
    char pad_365[0x398 - 0x365];
    unsigned char flags_398;
};

struct CompilerState {
    char pad_8[0x5c0 - 0];
    tagBV *freeVectors[32];              // 0x5c8, free bit vectors, by pool
    char pad_648[0x850 - 0x648];
    GlobalState *global;                 // 0x850
    char pad_854[0xed28 - 0x854];
    Node *freeNodes;                     // 0xed28
    char pad_ed2c[0x113f4 - 0xed2c];
    tagSYM *registers;                   // 0x113f4, the register symbols, by register number
};
struct ThreadBlock {
    int field_0[2];
    CompilerState state;
};
__declspec(thread) ThreadBlock tls_0;
// The state through a pointer that the caller takes as valid: the __assume is what an assertion leaves in a release build.
static __forceinline CompilerState *State() { CompilerState *s = &tls_0.state; __assume(s != 0); return s; }
#define tls_5c8 tls_0.state.freeVectors
#define tls_850 State()->global
#define tls_ed28 tls_0.state.freeNodes
#define tls_113f4 tls_0.state.registers
static __forceinline unsigned char Flag364() { return tls_850->field_364; }

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];
extern const __int64 Opcode_dope[];
// The flags of an opcode, read again at each test.
static __forceinline const __int64 *DopeOf(unsigned opcode) { const __int64 *d = &Opcode_dope[opcode]; __assume(d != 0); return d; }
extern TupleType g_103fa2b0, g_103fa2b8, g_103fa2bc;
extern const TupleType g_103fa2c0;

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(enum tagMEMPOOL pool);
void __fastcall FbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);
void __fastcall FbvSetAll(tagBV *, unsigned long);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
int __fastcall MscIsLoadingZero(Tuple *);
void __fastcall LgoRemoveOrConvertToXor(Tuple *, tagBV *, tagBV *);
void __fastcall LgoMakeFullRegMov(Tuple *);
int __fastcall LgoCheckNConvertToPackedOperation(Tuple *, tagBV *, tagBV *, tagBV *, Tuple **);
void __fastcall LgoAddTuples(tagBlkInfo *, Tuple *);

enum tagMEMPOOL { POOL_9 = 9 };

extern "C" unsigned char _BitScanForward(unsigned long *, unsigned long);
#pragma intrinsic(_BitScanForward)

// The bit-vector helpers are macros, not inline functions: c2force's counts line names a branch by its line in the
// function, and docs/forced/1006d150.txt holds those names.
#define NEWFBV(v) tagBV *v = BvAllocPbv(POOL_9); v->size = 0x40; v->bits = (unsigned *)getmem(9, 8); v->pool = 9;
// A set goes back to the free list of its pool.
#define FreeFbv(v) { \
    tagBV *bv_ = (v); int pool_ = bv_->pool; \
    bv_->nextFree = State()->freeVectors[pool_]; State()->freeVectors[pool_] = bv_; }
// The same with the list named directly.
#define FreeFbvDirect(v) { \
    tagBV *bv_ = (v); int pool_ = bv_->pool; \
    bv_->nextFree = tls_5c8[pool_]; tls_5c8[pool_] = bv_; }
#define WORDS(v) (((v)->size + 0x3f) >> 6)
#define ZeroFbv(v) { \
    unsigned n_ = WORDS(v); \
    for (unsigned __int64 *p_ = (v)->words; n_; --n_) *p_++ = 0; }
#define CopyFbv(to, from) { \
    unsigned __int64 *d_ = (to)->words; unsigned n_ = WORDS(from); unsigned __int64 *s_ = (from)->words; \
    do { *d_++ = *s_++; } while (--n_); }
#define MinusFbv(to, from) { \
    unsigned __int64 *d_ = (to)->words; unsigned n_ = WORDS(from); unsigned __int64 *s_ = (from)->words; \
    for (; n_; --n_) { *d_ &= ~*s_; ++d_; ++s_; } }
#define OrFbv(to, from) { \
    unsigned __int64 *d_ = (to)->words; unsigned n_ = WORDS(from); unsigned __int64 *s_ = (from)->words; \
    do { *d_ |= *s_; ++d_; ++s_; } while (--n_); }
#define SetBitInline(bv, n) (bv)->words[(n) >> 6] |= BIT_masks[(n) & 0x3f]
// The next member of a sparse set, as SbvNextEx(0, &pos) gives it; leaves the loop behind the last node.
#define SBVNEXT(r, pos) { \
    if (!pos.bits) { \
        if (!pos.node) break; \
        pos.node = pos.node->next; \
        if (!pos.node) break; \
        pos.bits = pos.node->bits; \
    } \
    unsigned long bit_, next_; unsigned half_, shift_; \
    if ((unsigned)pos.bits) { shift_ = 0; half_ = (unsigned)pos.bits; } \
    else { shift_ = 0x20; half_ = (unsigned)(pos.bits >> 32); } \
    if (_BitScanForward(&bit_, half_)) { \
        bit_ += shift_; \
        next_ = pos.node->base + bit_; \
        pos.bits &= BIT_clear_masks[next_ & 0x3f]; \
    } else \
        next_ = ~0UL; \
    r = next_; }

// The __assume, as an assertion becomes in a release build, keeps the four reads of the number apart (docs/codegen.md).
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }
#define REGNO(x) (SymOf(x)->field_20)
// An operand that is one of the XMM or YMM registers.
#define IS_XMM(x) ((x)->kind == 1 && ((REGNO(x) >= 0x70 && REGNO(x) <= 0x7f) || \
                                      (REGNO(x) >= 0x90 && REGNO(x) <= 0x15f)))
// Its number among the XMM registers.
static __forceinline unsigned XMM_INDEX(tagSYM *s)
{
    tagSYM *x = MscGetCorrespondingXMMRegister(s, 0);
    return x->field_c->field_20 - State()->registers[0x90].field_c->field_20;
}

#define KILL(n) FbvSetBit(kill, (n))
#define GEN(n) FbvSetBit(gen, (n))
#define Z(n) FbvTestBit(in, (n))
#define D (d * 4)
#define S1 (s1 * 4)
#define S2 (s2 * 4)
#define S3 (s3 * 4)
#define KILL4() (KILL(D + 3), KILL(D + 2), KILL(D + 1), KILL(D))
#define SIZE(x) ((unsigned short)(x)->type.bits & 0xfff)
#define TO_XOR() LgoRemoveOrConvertToXor(t, in, gen)
#define NARROW_DST(to, ty) Tuple::ReplaceDst(t, (to), Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(SymOf(to), 0)->field_20, ty))
#define SMALL_VECTOR() (TupleType::EquivType(t->type, g_103fa2b0) || ((t->type.bits & 0x1f000) == 0xd000 && SIZE(t) <= 0x10))

#define BODY_7() \
    KILL(D + 1); KILL(D); GEN(D + 3); GEN(D + 2); \
    if (IS_XMM(src1) && Z(S1 + 3) && Z(S1 + 2)) { GEN(D + 3); GEN(D + 2); GEN(D + 1); }
#define BODY_18() \
    GEN(D + 3); GEN(D + 2); KILL(D + 1); KILL(D); \
    NARROW_DST(dst, g_103fa2c0); \
    if (s1zero) TO_XOR();

// Three callees with their bodies, never inlined here: the whole-program link of the original knew which registers
// they leave alone, and the calls below depend on it.
__declspec(noinline) unsigned long Tuple::get_opcode() { return opcode; }
__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}
__declspec(noinline) unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->bits = pos->node->bits;
        else
            pos->bits = 0;
    } else if (!pos->bits) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->bits = pos->node->bits;
    }
    unsigned long bit, base, word = (unsigned long)pos->bits;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(pos->bits >> 32);
        base = 32;
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit = pos->node->base + (bit + base);
    pos->bits &= BIT_clear_masks[bit & 63];
    return bit;
}

// @ 0x1006d150 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,34,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,36,35,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,54,55,56,57,638,58,59,60,61,62,63,64,65,86,87,637~,69,66,67,68,102,83,84,70,71,72,73,74,92,109,110,111,100,101,93,94,95,96,97,99,145,146,147,148,112,159,121,127,128,227,228,88,89,90,91,75,76,77,78,79,80,81,149,162,163,164,165,166,167,237,131,132,52,53,226,221,222,223,85,122,123,124,125,152,153,126,154,155,242,113,114,115,116,156,118,157,119,120,232,150,151,135,136,137,138,139,140,141,142,143,144,133,134,217,98,117,220,168,187,188,189,190,191,192,82,181,182,183,184,185,186,236,158,103,104,105,106,107,108,211,212,213,214,215,216,231,160,161,240,241,171,172,173,174,175,176,224,225,129,130,177,178,179,180,199,200,201,202,203,204,229,205,206,207,208,209,210,230,169,170,218,219,193,194,195,196,197,198,234,235,238,239,243,233,244/245,246,247,248,249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,274,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292,293,294,295,296,297,298,299,300,301,302,303,304,305,306,307,308,309,310,311,312,313,314,315,316,317,318,319,320,321,322,323,324,325,326,327,328,329,330,331,332,333,334,335,336,378,337,338,339,340,341,342,343,344,345,346,347,348,349,350,351,352,353,354,355,356,357,358,359,360,361,362,363,364,365,366,367,368,369,370,371,372,373,374,375,376,377,379,380,381,382,383,384,385,386,387,388,389,390,391,392,393,394,395,396,397,398,399,400,401,402,403,404,405,406,407,408,409,410,411,412,413,414,415,416,417,418,419,420,421,422,423,424,425,426,427,428,429,430,431,432,433,434,435,436,437,438,439,440,441,442,443,444,445,446,447,448,449,450,451,452,453,454,455,456,457,458,459,460,461,462,463,464,465,466,467,468,469,470,471,472,473,474,475,476,477,478,479,480,481,482,483,484,485,486,487,488,489,490,491,492,493,494,495,496,497,498,499,500,501,502,503,504,505,506,507,508,509,510,511,512,513,514,515,516,517,518,519,520,521,522,523,524,525,526,527,528,529,530,531,532,533,534,535,536,537,538,539,540,541,542,543,544,545,546,547,548,549,550,551,552,553,554,555,556,557,558,559,560,561,562,563,564,565,566,567,568,569,570,571,572,573,574,575,576,577,578,579,580,581,582,583,584,585,586,587,588,589,590,591,592,593,594,595,596,597,598,599,600,601,602,603,604,605,606,607,608,609,610,611,612,613,614,615,616,617,618,619,620,621,622,623,624,625,626,627,628,629,630,631,632,633,634,635,636; lines docs/forced/1006d150.txt
void __fastcall LgoEvaluateZero(tagBLOCK *blk, tagBlkInfo *info, tagBV *in)
{
    NEWFBV(gen)
    NEWFBV(kill)
    NEWFBV(tmp)

    if (info->tuples) {
        Node *n = info->tuples;
        Node **link;
        do {
            link = &n->next;
            n = *link;
        } while (n);
        *link = tls_ed28;
        tls_ed28 = info->tuples;
        info->tuples = 0;
    }

    Tuple *last = blk->last;
    Tuple *next;
    for (Tuple *t = blk->first->next; t != last; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        Tuple *dstNext;
        for (Tuple *dst = t->dst; dst; dst = dstNext) {
            dstNext = dst->next;
            ZeroFbv(gen);
            ZeroFbv(kill);
            ZeroFbv(tmp);
            if (IS_XMM(dst)) {
                unsigned d = XMM_INDEX(dst->sym);
                unsigned s2 = (unsigned)-1, s1 = (unsigned)-1, s3;
                int s2zero = 0, s1zero = 0;
                Tuple *src1 = t->src, *src2, *src3;
                if (src1) {
                    s1zero = MscIsLoadingZero(src1);
                    if (IS_XMM(src1)) {
                        s1 = XMM_INDEX(src1->sym);
                        src2 = t->src->next;
                        if (src2) {
                            s2zero = MscIsLoadingZero(src2);
                            if (IS_XMM(src2))
                                s2 = XMM_INDEX(src2->sym);
                            src3 = t->src->next->next;
                            if (src3) {
                                MscIsLoadingZero(src3);
                                if (IS_XMM(src3))
                                    s3 = XMM_INDEX(src3->sym);
                            }
                        }
                    }
                }
                info->hasXmmDef = 1;
                switch (t->opcode) {
                case 0x5b: case 0x61: case 0x6c: case 0x10d: case 0x13d: case 0x142: case 0x143: case 0x15f:
                case 0x23e: case 0x23f: case 0x240: case 0x249: case 0x26f: case 0x295: case 0x2f4: case 0x2fa:
                case 0x305: case 0x317: case 0x327: case 0x32a: case 0x32b: case 0x339: case 0x345: case 0x34d:
                case 0x34e: case 0x34f: case 0x3d0: case 0x3d8:
                    KILL4();
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3)) GEN(D + 3);
                        if (Z(S1 + 2)) GEN(D + 2);
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                    }
                    // falls through
                case 0x13c: case 0x15e: case 0x26e: case 0x294: case 0x326: case 0x344: case 0x3cf: case 0x3d7:
                    KILL4();
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3) && Z(S1 + 2)) { GEN(D + 3); GEN(D + 2); }
                        if (Z(S1 + 1) && Z(S1)) { GEN(D + 1); GEN(D); }
                    }
                    if (s1zero && SIZE(dst) <= 0x10)
                        TO_XOR();
                    break;
                case 0x159: case 0x342:
                    KILL(D);
                    if (IS_XMM(src1)) {
                        if (Z(S1)) GEN(D);
                        if (Z(D + 3) && Z(D + 2) && Z(D + 1) && Z(S1 + 3) && Z(S1 + 2) && Z(S1 + 1))
                            LgoMakeFullRegMov(t);
                    } else {
                        GEN(D + 3); GEN(D + 2); GEN(D + 1);
                        if (SIZE(t->dst) < 0x10)
                            NARROW_DST(t->dst, g_103fa2b8);
                    }
                    if (s1zero) TO_XOR();
                    break;
                case 0x343:
                    KILL4();
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    if (Z(S1 + 1)) GEN(D + 1);
                    if (Z(S2)) GEN(D);
                    if (Z(S1 + 3) && Z(S1 + 2) && Z(S1 + 1) && Z(S2 + 3) && Z(S2 + 2) && Z(S2 + 1)) {
                        LgoMakeFullRegMov(t);
                        GEN(D + 3); GEN(D + 2); GEN(D + 1);
                    }
                    break;
                case 0x154: case 0x33e:
                    KILL(D + 1); KILL(D);
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                        if (Z(D + 3) && Z(D + 2) && Z(S1 + 3) && Z(S1 + 2))
                            LgoMakeFullRegMov(t);
                    } else {
                        GEN(D + 3); GEN(D + 2);
                        if (SIZE(t->dst) < 0x10)
                            NARROW_DST(t->dst, g_103fa2bc);
                    }
                    if (s1zero) TO_XOR();
                    break;
                case 0x148: case 0x149: case 0x332: case 0x334:
                    KILL(D + 1); KILL(D);
                    if (s1zero) { GEN(D + 1); GEN(D); }
                    break;
                case 0x333: case 0x335: case 0x33f:
                    KILL4();
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    if (IS_XMM(src2)) {
                        if (Z(S2 + 1)) GEN(D + 1);
                        if (Z(S2)) GEN(D);
                        if (Z(S1 + 3) && Z(S1 + 2) && Z(S2 + 3) && Z(S2 + 2)) {
                            LgoMakeFullRegMov(t);
                            GEN(D + 3); GEN(D + 2);
                        }
                    }
                    if (s2zero) { GEN(D + 1); GEN(D); }
                    break;
                case 0x13e: case 0x328:
                    if (SIZE(src1) == 4) {
                        GEN(D + 3); GEN(D + 2); GEN(D + 1); KILL(D);
                        NARROW_DST(dst, g_103fa2c0);
                        if (s1zero) TO_XOR();
                        break;
                    }
                    // falls through
                case 0x151: case 0x33c:
                    if (s1 == d && Z(S1 + 3) && Z(S1 + 2) && !dstNext) {
                        Tuple::Remove(t, 0);
                        break;
                    }
                    // falls through
                case 0x152:
                    BODY_18();
                    break;
                case 0x13f: case 0x25f: case 0x260: case 0x261: case 0x262: case 0x263: case 0x264: case 0x265:
                case 0x266: case 0x267: case 0x268: case 0x269: case 0x26a: case 0x329: case 0x394: case 0x395:
                case 0x396: case 0x397: case 0x398: case 0x399: case 0x39a: case 0x39b: case 0x39c: case 0x39d:
                case 0x39e: case 0x39f:
                    KILL4();
                    if (SIZE(dst) < 0x20) {
                        if (s1zero || (IS_XMM(src1) && Z(S1 + 1) && Z(S1)))
                            TO_XOR();
                    }
                    break;
                case 0x156: case 0x157: case 0x340: case 0x341:
                    KILL4();
                    if (SIZE(dst) < 0x20) {
                        if (s1zero || (IS_XMM(src1) && Z(S1 + 3) && Z(S1 + 2) && Z(S1 + 1) && Z(S1)))
                            TO_XOR();
                    }
                    break;
                case 0x32c:
                    KILL(D + 3); KILL(D + 2);
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    if (0) {     // 0x32c goes on with case 6, as 0x2d8 does: the arms up to there are entered at their labels only
                case 0x32e: case 0x330: case 0x331:
                    KILL(D + 1); KILL(D);
                    if (Z(S1 + 1)) GEN(D + 1);
                    if (Z(S1)) GEN(D);
                    // falls through
                case 0x145: case 0x146: case 0x147:
                    KILL(D + 3); KILL(D + 2);
                    break;
                case 0x66: case 0x415:
                    KILL(D + 1); KILL(D);
                    // falls through
                case 0x67: case 0x416:
                    KILL(D);
                    if (tls_850->flags_398 & 0x40) { KILL4(); } else if ((dst->type.bits & 0x1f000) != 0x5000)
                        KILL4();
                    else
                        LgoCheckNConvertToPackedOperation(t, in, gen, kill, &dstNext);
                    break;
                case 0x68: case 0x296: case 0x417: case 0x41a:
                    KILL(D + 1); KILL(D);
                    // falls through
                case 0x65: case 0x202: case 0x219: case 0x297: case 0x414: case 0x418: case 0x419: case 0x41b:
                    KILL(D);
                    if (tls_850->flags_398 & 0x40) { KILL4(); } else if ((dst->type.bits & 0x1f000) != 0x5000) {
                        KILL4();
                    } else if (!LgoCheckNConvertToPackedOperation(t, in, gen, kill, &dstNext) && s1 != d) {
                        if (!Flag364() || !IS_XMM(src1)) {
                            LgoAddTuples(info, t);
                            if (SIZE(dst) == 8) {
                                GEN(D + 3); GEN(D + 2);
                            } else {
                                GEN(D + 3); GEN(D + 2); GEN(D + 1);
                            }
                        } else {
                            KILL4();
                            if (SIZE(dst) == 8) {
                                if (Z(S1 + 3)) GEN(D + 3);
                                if (Z(S1 + 2)) GEN(D + 2);
                            } else {
                                if (Z(S1 + 3)) GEN(D + 3);
                                if (Z(S1 + 2)) GEN(D + 2);
                                if (Z(S1 + 1)) GEN(D + 1);
                            }
                        }
                    }
                    break;
                case 0x2f5: case 0x2f7: case 0x303: case 0x475:
                    if (SIZE(t->src) >= 0x20) {
                        KILL4();
                        break;
                    }
                    // falls through
                case 0x5c: case 0x5e: case 0x6a:
                    BODY_7();
                    break;
                case 0x5a: case 0x62: case 0x2f3: case 0x2fb: case 0x474:
                    KILL4();
                    if (IS_XMM(src1) && Z(S1 + 1)) { GEN(D + 3); GEN(D + 2); }
                    break;
                case 0x3ea:
                    FbvSetAll(gen, 0x40);
                    break;
                case 0x2d9: case 0x30c: case 0x321: case 0x325: case 0x34a: case 0x3d2: case 0x3df: case 0x3ef:
                case 0x3f3: case 0x3f7: case 0x3fb: case 0x3ff: case 0x403: case 0x407: case 0x40b:
                    KILL(D + 3); KILL(D + 2); KILL(D + 1);
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    if (Z(S1 + 1)) GEN(D + 1);
                    // falls through
                case 0x7: case 0x36: case 0x3a: case 0x3e: case 0x42: case 0x46: case 0x4a: case 0x4e: case 0x53:
                case 0x7a: case 0x134: case 0x139: case 0x167: case 0x271: case 0x2a2:
                    KILL(D);
                    break;
                case 0x2d8: case 0x30b: case 0x320: case 0x324: case 0x349: case 0x3d1: case 0x3de: case 0x3ee:
                case 0x3f2: case 0x3f6: case 0x3fa: case 0x3fe: case 0x402: case 0x406: case 0x40a:
                    KILL(D + 3); KILL(D + 2);
                    if (Z(S1 + 3)) GEN(D + 3);
                    if (Z(S1 + 2)) GEN(D + 2);
                    }            // of the if (0) in case 0x32c
                    // falls through
                case 0x6: case 0x35: case 0x39: case 0x3d: case 0x41: case 0x45: case 0x49: case 0x4d: case 0x52:
                case 0x79: case 0x133: case 0x138: case 0x144: case 0x166: case 0x270: case 0x2a1:
                    KILL(D + 1); KILL(D);
                    break;
                case 0x1ff: case 0x2b6: case 0x2b7: case 0x3cc: case 0x3e8: case 0x3e9:
                    KILL4();
                    if (s1 == s2 && s1 == d)
                        TO_XOR();
                    break;
                case 0xb: case 0xd: case 0x164: case 0x1d3: case 0x2e2: case 0x2e4: case 0x347: case 0x3a7:
                    KILL4();
                    if ((Z(S1 + 3) && Z(S1 + 2)) || (IS_XMM(src2) && Z(S2 + 3) && Z(S2 + 2))) { GEN(D + 3); GEN(D + 2); }
                    if ((Z(S1 + 1) && Z(S1)) || (IS_XMM(src2) && Z(S2 + 1) && Z(S2))) { GEN(D + 1); GEN(D); }
                    break;
                case 0x4: case 0x8: case 0x131: case 0x136: case 0x16e: case 0x1a0: case 0x1ee: case 0x241:
                case 0x243: case 0x245: case 0x29f: case 0x2d6: case 0x2da: case 0x2e6: case 0x2e8: case 0x30d:
                case 0x31e: case 0x322: case 0x34b: case 0x356: case 0x3bd: case 0x3dc:
                    KILL4();
                    if (Z(S1 + 3) && Z(S1 + 2) && IS_XMM(src2) && Z(S2 + 3) && Z(S2 + 2)) { GEN(D + 3); GEN(D + 2); }
                    if (Z(S1 + 1) && Z(S1) && IS_XMM(src2) && Z(S2 + 1) && Z(S2)) { GEN(D + 1); GEN(D); }
                    break;
                case 0x5: case 0x9: case 0xc: case 0xe: case 0x132: case 0x137: case 0x165: case 0x16f: case 0x19e:
                case 0x19f: case 0x1a1: case 0x1a2: case 0x1a3: case 0x1a4: case 0x1a5: case 0x1a6: case 0x1a7:
                case 0x1a9: case 0x1ab: case 0x1ca: case 0x1cb: case 0x1cc: case 0x1cd: case 0x1d0: case 0x1d1:
                case 0x1d2: case 0x1d6: case 0x1ec: case 0x1ed: case 0x1ef: case 0x1f0: case 0x1f1: case 0x1f2:
                case 0x1f3: case 0x23a: case 0x23b: case 0x23c: case 0x242: case 0x244: case 0x246: case 0x24c:
                case 0x24d: case 0x257: case 0x258: case 0x259: case 0x25a: case 0x25b: case 0x25c: case 0x25d:
                case 0x25e: case 0x26c: case 0x2a0: case 0x2d7: case 0x2db: case 0x2e3: case 0x2e5: case 0x2e7:
                case 0x2e9: case 0x30e: case 0x315: case 0x31f: case 0x323: case 0x348: case 0x34c: case 0x354:
                case 0x355: case 0x357: case 0x358: case 0x359: case 0x35a: case 0x35b: case 0x35d: case 0x35e:
                case 0x35f: case 0x360: case 0x361: case 0x362: case 0x387: case 0x388: case 0x389: case 0x38a:
                case 0x38b: case 0x38c: case 0x38d: case 0x38e: case 0x38f: case 0x390: case 0x391: case 0x392:
                case 0x3a3: case 0x3a4: case 0x3a5: case 0x3a6: case 0x3a8: case 0x3ae: case 0x3af: case 0x3b0:
                case 0x3bb: case 0x3bc: case 0x3be: case 0x3bf: case 0x3c0: case 0x3c1: case 0x3c2: case 0x3dd:
                    KILL4();
                    if (Z(S1) && IS_XMM(src2) && Z(S2)) GEN(D);
                    if (Z(S1 + 1) && IS_XMM(src2) && Z(S2 + 1)) GEN(D + 1);
                    if (Z(S1 + 2) && IS_XMM(src2) && Z(S2 + 2)) GEN(D + 2);
                    if (Z(S1 + 3) && IS_XMM(src2) && Z(S2 + 3)) GEN(D + 3);
                    break;
                case 0x41f: case 0x423: case 0x425: case 0x427: case 0x42b: case 0x42f: case 0x442: case 0x443:
                case 0x444: case 0x445:
                    KILL4();
                    if (Z(S1 + 3) && Z(S1 + 2) && IS_XMM(src2) && Z(S2 + 3) && Z(S2 + 2) &&
                        IS_XMM(src3) && Z(S3 + 3) && Z(S3 + 2)) { GEN(D + 3); GEN(D + 2); }
                    if (Z(S1 + 1) && Z(S1) && IS_XMM(src2) && Z(S2 + 1) && Z(S2) &&
                        IS_XMM(src3) && Z(S3 + 1) && Z(S3)) { GEN(D + 1); GEN(D); }
                    break;
                case 0x41e: case 0x422: case 0x424: case 0x426: case 0x42a: case 0x42e: case 0x43c: case 0x43d:
                case 0x43e: case 0x43f: case 0x440: case 0x441: case 0x446: case 0x447:
                    KILL4();
                    if (Z(S1) && IS_XMM(src2) && Z(S2) && IS_XMM(src3) && Z(S3)) GEN(D);
                    if (Z(S1 + 1) && IS_XMM(src2) && Z(S2 + 1) && IS_XMM(src3) && Z(S3 + 1)) GEN(D + 1);
                    if (Z(S1 + 2) && IS_XMM(src2) && Z(S2 + 2) && IS_XMM(src3) && Z(S3 + 2)) GEN(D + 2);
                    if (Z(S1 + 3) && IS_XMM(src2) && Z(S2 + 3) && IS_XMM(src3) && Z(S3 + 3)) GEN(D + 3);
                    break;
                case 0x421: case 0x429: case 0x42d: case 0x431:
                    KILL(D + 1); KILL(D);
                    GEN(D + 3); GEN(D + 2);
                    if (Z(S1 + 1) && Z(S1) && IS_XMM(src2) && Z(S2 + 1) && Z(S2) &&
                        IS_XMM(src3) && Z(S3 + 1) && Z(S3)) { GEN(D + 1); GEN(D); }
                    break;
                case 0x420: case 0x428: case 0x42c: case 0x430:
                    KILL(D);
                    GEN(D + 3); GEN(D + 2); GEN(D + 1);
                    if (Z(S1) && IS_XMM(src2) && Z(S2) && IS_XMM(src3) && Z(S3)) GEN(D);
                    break;
                case 0x432: case 0x433: case 0x434: case 0x435: case 0x436: case 0x437: case 0x438: case 0x439:
                case 0x43a: case 0x43b:
                    KILL4();
                    break;
                case 0x458: case 0x459:
                    KILL4();
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3)) GEN(D + 3);
                        if (Z(S1 + 2)) GEN(D + 2);
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                    }
                    break;
                case 0x45b:
                    KILL(D + 1); KILL(D);
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                    }
                    break;
                case 0x45a:
                    KILL(D);
                    if (IS_XMM(src1) && Z(S1)) GEN(D);
                    break;
                case 0x448: case 0x449: case 0x44a: case 0x44c: case 0x44d: case 0x44e: case 0x450: case 0x451:
                case 0x452: case 0x454: case 0x455: case 0x456: case 0x45c: case 0x45d: case 0x45f: case 0x462:
                case 0x463: case 0x468: case 0x469:
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3)) GEN(D + 3);
                        if (Z(S1 + 2)) GEN(D + 2);
                        if (Z(S1 + 1)) GEN(D + 1);
                        if (Z(S1)) GEN(D);
                    }
                    // falls through
                case 0x44b: case 0x44f: case 0x453: case 0x457: case 0x45e: case 0x460: case 0x461: case 0x464:
                case 0x466: case 0x467: case 0x46a:
                    KILL4();
                    if (IS_XMM(src1)) {
                        if (Z(S1 + 3) && Z(S1 + 2)) { GEN(D + 3); GEN(D + 2); }
                        if (Z(S1 + 1) && Z(S1)) { GEN(D + 1); GEN(D); }
                    }
                    break;
                default:
                    if (t->get_opcode() && t->get_opcode() < 0x4f5 && (*DopeOf(t->opcode) & 0x8000000000i64)) {
                        if (*DopeOf(t->opcode) & 0x10000000) {
                            if (SMALL_VECTOR()) {
                                KILL4();
                                if (IS_XMM(src3)) {
                                    if (Z(S1 + 3) && Z(S1 + 2) && Z(S2 + 3) && Z(S2 + 2) && Z(S3 + 3) && Z(S3 + 2)) {
                                        GEN(D + 3); GEN(D + 2);
                                    }
                                    if (Z(S1 + 1) && Z(S1) && Z(S2 + 1) && Z(S2) && Z(S3 + 1) && Z(S3)) {
                                        GEN(D + 1); GEN(D);
                                    }
                                }
                            } else {
                                KILL4();
                                if (IS_XMM(src3)) {
                                    if (Z(S1) && Z(S2) && Z(S3)) GEN(D);
                                    if (Z(S1 + 1) && Z(S2 + 1) && Z(S3 + 1)) GEN(D + 1);
                                    if (Z(S1 + 2) && Z(S2 + 2) && Z(S3 + 2)) GEN(D + 2);
                                    if (Z(S1 + 3) && Z(S2 + 3) && Z(S3 + 3)) GEN(D + 3);
                                }
                            }
                        } else {
                            if (SMALL_VECTOR()) { KILL(D + 1); KILL(D); break; }
                            KILL(D);
                        }
                    } else {
                        KILL4();
                    }
                    break;
                }
            } else if (dst->kind == 0xa) {
                tagSBVNEXTPOS pos;
                for (unsigned long r = SbvNextEx(dst->regs, &pos); r != (unsigned long)-1; ) {
                    if ((r >= 0x70 && r <= 0x7f) || (r >= 0x90 && r <= 0x15f)) {
                        unsigned n = XMM_INDEX(&tls_113f4[r]); unsigned x = n * 4;
                        SetBitInline(kill, x + 3);
                        SetBitInline(kill, x + 2);
                        SetBitInline(kill, x + 1);
                        SetBitInline(kill, x);
                        info->hasXmmDef = 1;
                    }
                    SBVNEXT(r, pos)
                }
            }
            CopyFbv(tmp, in);
            MinusFbv(tmp, kill);
            OrFbv(tmp, gen);
            CopyFbv(in, tmp);
        }
    }

    FreeFbv(tmp);
    FreeFbv(gen);
    FreeFbvDirect(kill);
}
