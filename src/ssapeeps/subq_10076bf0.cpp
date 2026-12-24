// build: ltcg
// Runs the SSA peephole patterns over a function, last instruction first, and again while something changed.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

extern const TupleType g_103e7370, g_103e736c, g_103e7368;     // the 16-byte vector types

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;            // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char field_e[2];
    TupleType type;             // 0x10
    unsigned field_14;
    Tuple *prev;                // 0x18
    char field_1c[4];
    unsigned short line;        // 0x20
    char field_22[0xe];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};

struct tagFGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFGRAPH *graph;           // 0x08
    char field_c[0x3c];
    int firstLine;              // 0x48
};

struct ThreadBlock {
    char field_0[0xdcb0];
    unsigned line;                  // 0xdcb0: the source line, in the file
    char field_dcb4[8];
    unsigned relativeLine;          // 0xdcbc: and in the function
};
__declspec(thread) ThreadBlock tls_0;

int PpSsaAddImmed(Tuple *t, Tuple **next);
int PpSsaAddReg(Tuple *t, Tuple **next);
int PpSsaALUToLea(Tuple *t, Tuple **next);
int PpSsaCmp(Tuple *t, Tuple **next);
int PpSsaExtendByteToWord(Tuple *t, Tuple **next);
int PpSsaExtendRotateCFlags(Tuple *t, Tuple **next);
int PpSsaExtraCompare(Tuple *t, Tuple **next);
int PpSsaExtract(Tuple *t, Tuple **next);
int PpSsaFoldShl(Tuple *t, Tuple **next);
int PpSsaForwardHighZero(Tuple *t, Tuple **next);
int PpSsaHoistAddImmed(Tuple *t, Tuple **next);
int PpSsaIndirLoad(Tuple *t, Tuple **next);
int PpSsaIndirStore(Tuple *t, Tuple **next);
int PpSsaIntExtractToStore(Tuple *t, Tuple **next);
int PpSsaLea(Tuple *t, Tuple **next);
int PpSsaLengthenCompare(Tuple *t, Tuple **next);
int PpSsaMov(Tuple *t, Tuple **next);
int PpSsaMovAddToLea(Tuple *t, Tuple **next);
int PpSsaMoveUseUp(Tuple *t, Tuple **next);
int PpSsaMovMinusOne(Tuple *t, Tuple **next);
int PpSsaMovZero(Tuple *t, Tuple **next);
int PpSsaMOVZX(Tuple *t, Tuple **next);
int PpSsaMovzxd(Tuple *t, Tuple **next);
int PpSsaPackedFloatOp(Tuple *t, Tuple **next);
int PpSsaRegCopy(Tuple *t, Tuple **next);
int PpSsaRemoveMovSxdBeforeBt(Tuple *t, Tuple **next);
int PpSsaRetargetAddImmed(Tuple *t, Tuple **next);
int PpSsaSar(Tuple *t, Tuple **next);
int PpSsaShl(Tuple *t, Tuple **next);
int PpSsaShuffleToBlend(Tuple *t, Tuple **next);
int PpSsaShuffleToBroadcast(Tuple *t, Tuple **next);
int PpSsaShuffleToScalar(Tuple *t, Tuple **next);
int PpSsaSignExtend(Tuple *t, Tuple **next);
int PpSsaSignZeroExtendProp(Tuple *t, Tuple **next);
int PpSsaSplitComplexLea(Tuple *t, Tuple **next);
int PpSsaSrcTest(Tuple *t, Tuple **next);
int PpSsaSubToCmp(Tuple *t, Tuple **next);
int PpSsaTest(Tuple *t, Tuple **next);
int PpSsaTryRemoveMOV(Tuple *t, Tuple **next);
int PpSsaTryRewriteLea(Tuple *t, Tuple **next);
int PpSsaTrySignExtendA(Tuple *t, Tuple **next);
int PpSsaVINSERT128(Tuple *t, Tuple **next);
int PpSsaVM(Tuple *t, Tuple **next);
int PpSsaVMOVHP(Tuple *t, Tuple **next);
int PpSsaVmread(Tuple *t, Tuple **next);
int PpSsaXADD(Tuple *t, Tuple **next);
int PpSsaXOR(Tuple *t, Tuple **next);
int PpSsaMovIndir(Tuple *t, unsigned, Tuple **next);
int PpSsaSwapMovs(Tuple *t);
namespace PpSsaFoldMemOpEqNS { bool PpSsaFoldMemOpEq(Tuple *t, Tuple **next); }

static __forceinline unsigned short LineOf(Tuple *t) { unsigned short line = t->line; __assume(line <= 0xffff); return line; }
static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char v = leaf->kind; __assume(leaf != 0); return v; }
static __forceinline const TupleType &TypeOf(Tuple *t) { __assume(t != 0); return t->type; }

static __forceinline int IsVector(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
        || TupleType::EquivType(type, g_103e7368))
        return 1;
    return type.BaseType() == 12 && type.Size() <= 16 || type.BaseType() == 13 && type.Size() <= 16
        || type.BaseType() == 14 && type.Size() <= 16;
}

// MscIsTupCopy, in place. The parameter gives the test in the case of `mov` a copy of its own: its profile is another.
template <int AFTER_MOV> static __forceinline int IsCopy(Tuple *t)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x344: case 0x345:
        return 1;
    case 0x32b:
        return 1;
    case 0x151: case 0x33c:
        if (!IsVector(TypeOf(t->src)) || !IsVector(TypeOf(t->dst)))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (t->type.Size() < 16)
            return 1;
        break;
    }
    return 0;
}

static __forceinline int IsMemory(Tuple *leaf) { unsigned char kind = leaf->kind; return kind == 6 || kind == 2; }

// Kind 6 only, after a test for either kind of memory.
static __forceinline int IsIndirect(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (kind != 6 && kind != 2)
        return 0;
    _ReadWriteBarrier();                    // two tests of the kind, one after the other
    if (kind != 6)
        return 0;
    return 1;
}

static __forceinline int FoldMemOpEq(Tuple *t, Tuple **next) { int done = PpSsaFoldMemOpEqNS::PpSsaFoldMemOpEq(t, next); return done; }

static __forceinline int IsSubtraction(Tuple *t) { return t->opcode == 0x29e; }
static __forceinline int IsWord(Tuple *leaf) { return 2 == TypeOf(leaf).Size(); }

// A sign or zero extension.
static __forceinline int IsExtension(Tuple *t)
{
    return t->opcode == 0x15c || t->opcode == 0x161 || t->opcode == 0x160 || t->opcode == 0x162
        || t->opcode == 0x15b || t->opcode == 0x15d;
}

// The patterns for the instruction's opcode; true when one of them changed something.
static __forceinline int MatchOpcode(Tuple *t, Tuple **next)
{
    switch (t->opcode) {
    case 0x114:
        if (PpSsaLea(t, next) || PpSsaTryRewriteLea(t, next)
            || PpSsaSplitComplexLea(t, next) || PpSsaRetargetAddImmed(t, next))
            return 1;
        return PpSsaHoistAddImmed(t, next);
    case 0x13b:
        if (PpSsaMov(t, next) || PpSsaMovIndir(t, 0, next))
            return 1;
        if (IsCopy<1>(t) && KindOf(t->src) == 1 && IsMemory(t->dst) && FoldMemOpEq(t, next))
            return 1;
        if (PpSsaTryRemoveMOV(t, next) || PpSsaMoveUseUp(t, next) || PpSsaMovMinusOne(t, next)
            || PpSsaMovZero(t, next) || PpSsaALUToLea(t, next))
            return 1;
        PpSsaSwapMovs(t);
        return 0;
    case 0x13c: case 0x13d: case 0x142: case 0x143: case 0x148: case 0x149:
    case 0x154: case 0x159: case 0x15e: case 0x15f: case 0x326: case 0x327:
    case 0x32a: case 0x32b: case 0x33e: case 0x342: case 0x344: case 0x345:
        if (PpSsaMovIndir(t, 0, next))
            return 1;
        return PpSsaTryRemoveMOV(t, next);
    case 0x32:
        if (PpSsaCmp(t, next) || PpSsaExtraCompare(t, next))
            return 1;
        return PpSsaLengthenCompare(t, next);
    case 0x2a4:
        if (PpSsaTest(t, next) || PpSsaSrcTest(t, next))
            return 1;
        return PpSsaExtraCompare(t, next);
    case 0x03:
        if (PpSsaAddReg(t, next))
            return 1;
        // fall through
    case 0x75: case 0xf7: case 0x29e:
        if (PpSsaAddImmed(t, next) || PpSsaALUToLea(t, next)
            || PpSsaMovAddToLea(t, next) || IsSubtraction(t) && PpSsaSubToCmp(t, next) || PpSsaRetargetAddImmed(t, next))
            return 1;
        return PpSsaHoistAddImmed(t, next);
    case 0x15c: case 0x15d:
        if (PpSsaTrySignExtendA(t, next))
            return 1;
        // fall through
    case 0x15b:
        if (PpSsaSignExtend(t, next))
            return 1;
        if (t->opcode == 0x15b && IsWord(t->dst))
            return PpSsaExtendByteToWord(t, next);
        return 0;
    case 0x161:
        if (PpSsaMov(t, next) || PpSsaMovzxd(t, next) || PpSsaMoveUseUp(t, next) || PpSsaTryRemoveMOV(t, next))
            return 1;
        // fall through
    case 0x160: case 0x162:
        if (PpSsaMOVZX(t, next))
            return 1;
        if (t->opcode == 0x160 && IsWord(t->dst))
            return PpSsaExtendByteToWord(t, next);
        return 0;
    case 0x21a:
        return PpSsaSar(t, next);
    case 0x288:
        if (PpSsaShl(t, next))
            return 1;
        return PpSsaFoldShl(t, next);
    case 0x13e: case 0x151: case 0x1b2: case 0x250: case 0x251: case 0x252:
    case 0x328: case 0x33c: case 0x375: case 0x376: case 0x377: case 0x378:
        return PpSsaIntExtractToStore(t, next);
    case 0x2b6: case 0x2b7: case 0x3e8: case 0x3e9:
        return PpSsaXOR(t, next);
    case 0x126: case 0x2b2:
        return PpSsaXADD(t, next);
    case 0x12:
        return PpSsaRemoveMovSxdBeforeBt(t, next);
    case 0x200: case 0x203: case 0x215: case 0x216:
        return PpSsaExtendRotateCFlags(t, next);
    case 0x04: case 0x05: case 0x77: case 0x78: case 0x164: case 0x165:
    case 0x29f: case 0x2a0: case 0x2d6: case 0x2d7: case 0x309: case 0x30a:
    case 0x347: case 0x348: case 0x3dc: case 0x3dd:
        return PpSsaPackedFloatOp(t, next);
    case 0x28c: case 0x28d: case 0x2a8: case 0x2aa: case 0x370:
    case 0x3d5: case 0x3d6: case 0x3e4: case 0x3e6:
        if (PpSsaShuffleToScalar(t, next) || PpSsaShuffleToBroadcast(t, next))
            return 1;
        return PpSsaShuffleToBlend(t, next);
    case 0x145: case 0x146: case 0x247: case 0x310:
        return PpSsaExtract(t, next);
    case 0x22d:
        if (PpSsaVmread(t, next))
            return 1;
        // fall through
    case 0x226: case 0x227: case 0x22b: case 0x22c: case 0x22e:
        return PpSsaVM(t, next);
    case 0x32d: case 0x32f:
        if (PpSsaExtract(t, next))
            return 1;
        // fall through
    case 0x32e: case 0x330:
        return PpSsaVMOVHP(t, next);
    case 0x315: case 0x4c3:
        return PpSsaVINSERT128(t, next);
    case 0x06: case 0x07: case 0x2a1: case 0x2a2: case 0x2d8: case 0x2d9: case 0x3de: case 0x3df:
        return 0;
    }
    return 0;
}

// All the patterns for one instruction; true when one of them changed something.
static __forceinline int MatchTuple(Tuple *t, Tuple **next, int round)
{
    int done = 0;
    *next = 0;
    if (round == 0) {
        if (IsCopy<0>(t) && KindOf(t->dst) == 1 && IsIndirect(t->src)) {
            done = PpSsaIndirLoad(t, next);
            if (done)
                return 1;
        }
        if (IsCopy<0>(t) && KindOf(t->src) == 1 && IsIndirect(t->dst)) {
            done = PpSsaIndirStore(t, next);
            if (done)
                return 1;
        }
    }
    if (IsCopy<0>(t) && KindOf(t->dst) == 1 && KindOf(t->src) == 1)
        done = PpSsaRegCopy(t, next);
    if (done || PpSsaForwardHighZero(t, next))
        return 1;
    if (IsExtension(t) && PpSsaSignZeroExtendProp(t, next))
        return 1;
    return MatchOpcode(t, next);
}

// @ 0x10076bf0 forced 0,1,2,3,4,5,6,7,8,72,12,13,16,19,20,58,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,176,43,44,45,46,69,70,47,48,49,50,51,52,53,54,55,56,57,61,112,113,114,115,116,189,117,118,21,22,76,75,119,120,121,122,123,197,124,125,9,10,11,87,88,89,126,127,128,129,130,205,131,132,14,15,77,78,79,92,93,94,62,63,64,65,66,144,59,60,95,96,97,98,99,100,101,174,135,136,80,81,82,83,84,85,86,175,73,74,17,18~,71,90,91,170,171,110,111,102,103,67,68,139,140,141,142,143,180,181,104,105,106,107,108,109,137,138,169,133,134,177,173,178,172,179,241,145,146,147,148,149,150,151,152,182,183,184,185,186,187,188~,242,243,244,153,154,155,156,157,158,159,160,190,191,192,193,194,195,196~,161,162,163,164,165,166,167,168,198,199,200,201,202,203,204~,245/206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,246,247,248,249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,274,275,276; lines docs/forced/10076bf0.txt
void SsaPeepIterations(tagFUNC *func)
{
    int round = 0;
    do {
        int changed = 0;
        Tuple *first = func->graph->first->first;
        Tuple *t = func->graph->last->last->prev;
        while (t != first) {
            Tuple *following = t->prev;
            if (t->flags & 1) {
                tls_0.relativeLine = LineOf(t);
                _ReadWriteBarrier();                        // reads the line again
                if (LineOf(t))
                    tls_0.line = LineOf(t) + func->firstLine;
                Tuple *next;
                if (MatchTuple(t, &next, round)) {
                    changed = 1;
                    if (next)
                        following = next;
                }
            }
            t = following;
        }
        ++round;
        if (!changed)
            return;
    } while (round < 4);
}
