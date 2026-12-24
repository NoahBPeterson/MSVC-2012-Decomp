// Runs the SSA peephole patterns over a function, last instruction first, and again while something changed.
struct tagSYM;

class TupleType {
public:
    unsigned bits;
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

extern __declspec(thread) unsigned tls_dcb0;    // the source line, in the file
extern __declspec(thread) unsigned tls_dcbc;    // and in the function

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

static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char v = leaf->kind; __assume(leaf != 0); return v; }
static __forceinline const TupleType &TypeOf(Tuple *t) { __assume(t != 0); return t->type; }
static __forceinline unsigned short SizeOf(const TupleType &type) { return (unsigned short)type.bits & 0xfff; }

static __forceinline int IsVector(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
        || TupleType::EquivType(type, g_103e7368))
        return 1;
    unsigned base = (type.bits >> 12) & 0x1f;
    return base == 12 && SizeOf(type) <= 16 || base == 13 && SizeOf(type) <= 16 || base == 14 && SizeOf(type) <= 16;
}

// MscIsTupCopy, in place.
static __forceinline int IsCopy(Tuple *t)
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
        if (SizeOf(TypeOf(t)) < 16)
            return 1;
        break;
    }
    return 0;
}

static __forceinline int IsMemory(Tuple *leaf) { return leaf->kind == 6 || leaf->kind == 2; }
static __forceinline int IsIndirect(Tuple *leaf) { return leaf->kind == 6; }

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
        return PpSsaLea(t, next) || PpSsaTryRewriteLea(t, next) || PpSsaSplitComplexLea(t, next)
            || PpSsaRetargetAddImmed(t, next) || PpSsaHoistAddImmed(t, next);
    case 0x13b:
        if (PpSsaMov(t, next) || PpSsaMovIndir(t, 0, next))
            return 1;
        if (IsCopy(t) && KindOf(t->src) == 1 && IsMemory(t->dst) && PpSsaFoldMemOpEqNS::PpSsaFoldMemOpEq(t, next))
            return 1;
        if (PpSsaTryRemoveMOV(t, next) || PpSsaMoveUseUp(t, next) || PpSsaMovMinusOne(t, next)
            || PpSsaMovZero(t, next) || PpSsaALUToLea(t, next))
            return 1;
        PpSsaSwapMovs(t);
        return 0;
    case 0x13c: case 0x13d: case 0x142: case 0x143: case 0x148: case 0x149:
    case 0x154: case 0x159: case 0x15e: case 0x15f: case 0x326: case 0x327:
    case 0x32a: case 0x32b: case 0x33e: case 0x342: case 0x344: case 0x345:
        return PpSsaMovIndir(t, 0, next) || PpSsaTryRemoveMOV(t, next);
    case 0x32:
        return PpSsaCmp(t, next) || PpSsaExtraCompare(t, next) || PpSsaLengthenCompare(t, next);
    case 0x2a4:
        return PpSsaTest(t, next) || PpSsaSrcTest(t, next) || PpSsaExtraCompare(t, next);
    case 0x03:
        if (PpSsaAddReg(t, next))
            return 1;
        // fall through
    case 0x75: case 0xf7: case 0x29e:
        return PpSsaAddImmed(t, next) || PpSsaALUToLea(t, next) || PpSsaMovAddToLea(t, next)
            || t->opcode == 0x29e && PpSsaSubToCmp(t, next)
            || PpSsaRetargetAddImmed(t, next) || PpSsaHoistAddImmed(t, next);
    case 0x15c: case 0x15d:
        if (PpSsaTrySignExtendA(t, next))
            return 1;
        // fall through
    case 0x15b:
        return PpSsaSignExtend(t, next)
            || t->opcode == 0x15b && 2 == SizeOf(TypeOf(t->dst)) && PpSsaExtendByteToWord(t, next);
    case 0x161:
        if (PpSsaMov(t, next) || PpSsaMovzxd(t, next) || PpSsaMoveUseUp(t, next) || PpSsaTryRemoveMOV(t, next))
            return 1;
        // fall through
    case 0x160: case 0x162:
        return PpSsaMOVZX(t, next)
            || t->opcode == 0x160 && 2 == SizeOf(TypeOf(t->dst)) && PpSsaExtendByteToWord(t, next);
    case 0x21a:
        return PpSsaSar(t, next);
    case 0x288:
        return PpSsaShl(t, next) || PpSsaFoldShl(t, next);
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
        return PpSsaShuffleToScalar(t, next) || PpSsaShuffleToBroadcast(t, next) || PpSsaShuffleToBlend(t, next);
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

// @ 0x10076bf0 open 73% layout: whole body; the profile puts blocks apart and tests opcode 0x13b before the switches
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
                tls_dcbc = t->line;
                if (t->line)
                    tls_dcb0 = t->line + func->firstLine;
                Tuple *next = 0;
                int done = 0;
                if (round == 0) {
                    if (IsCopy(t) && KindOf(t->dst) == 1 && IsMemory(t->src) && IsIndirect(t->src))
                        done = PpSsaIndirLoad(t, &next);
                    if (!done && IsCopy(t) && KindOf(t->src) == 1 && IsMemory(t->dst) && IsIndirect(t->dst))
                        done = PpSsaIndirStore(t, &next);
                }
                if (!done && IsCopy(t) && KindOf(t->dst) == 1 && KindOf(t->src) == 1)
                    done = PpSsaRegCopy(t, &next);
                if (done || PpSsaForwardHighZero(t, &next)
                    || IsExtension(t) && PpSsaSignZeroExtendProp(t, &next) || MatchOpcode(t, &next)) {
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
