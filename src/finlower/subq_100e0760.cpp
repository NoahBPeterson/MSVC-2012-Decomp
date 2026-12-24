// build: ltcg /GS
// The final pass of lowering over the instructions of a function (finlower.obj): copies of a register to itself go,
// and instructions get shorter forms of the same effect.
#include <string.h>
#include "accessors.h"
#include <intrin.h>
#pragma intrinsic(memset, _BitScanForward)

struct tagBLOCK;

enum TyBaseType { TY_0 };
enum TyFEAlign { ALIGN_0 };
class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    friend void LoFinalRunAtEnd(struct tagFUNC *);
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { unsigned base = bits >> 12 & 0x1f; __assume(base < 32); return base; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    __forceinline void Set(unsigned base, unsigned size) { bits = (base & 0x1f) << 12 | size & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08: 1 a physical register
    tagSYM *whole;                  // 0x0c: the full register that this one is a part of
    char field_10[0x10];
    unsigned number;                // 0x20: of a register
    int size;                       // 0x24
    char field_28[0x64 - 0x28];
};

typedef unsigned __int64 BitWord;
extern const BitWord BIT_clear_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    char field_1c[8];
    union { tagSYM *sym; tagBV *registers; };           // 0x24
    union { tagSYM *reg; __int64 value; };              // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    unsigned long get_opcode();
    unsigned char get_kind();
    static void Remove(Tuple *, int);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *src, Tuple *by);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
};

// With their bodies here the compiler sees, as in the original's whole-program link, that they leave ecx alone.
__declspec(noinline) unsigned long Tuple::get_opcode() { return opcode; }
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

struct tagBLOCK { char field_0[0x1c]; Tuple *first, *last; };
struct BlockList { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    BlockList *blocks;              // 0x08
    char field_c[0xe4 - 0xc];
    unsigned flagsE4;               // 0xe4
};

struct ThreadState {
    char field_0[0xdd00];
    int extendBytes;                // 0xdd00: extend moves of a byte, too
    char field_dd04[0x113ec - 0xdd04];
    tagSYM *registers;              // 0x113ec
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;              // 0x08
};
__declspec(thread) ThreadBlock tls_0;                   // defined here so that the file's own link gives it offset 0
extern const TupleType g_103fa654;                      // a four-byte integer
extern const TupleType g_103e7370, g_103e736c, g_103e7368;

int MscWrnAvxSseMixing(tagFUNC *);
int MdmRegsEqual(tagSYM *, tagSYM *);
unsigned long MapOpcode(unsigned long);
void PpBitOp(Tuple *, unsigned long);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYM *RegGetSubReg(tagSYM *, int size, int offset);
int MscIsLoadingZero(Tuple *);
bool LoFinalTryCallRetToJmp(Tuple *, tagFUNC *);
void LoFinalOptimizeRet(Tuple *);
void LoTestToBitTestPeep(Tuple *);
void LoFinalCleanupFunclet(tagFUNC *);
void TryRemoveArgumentAreaFromStackFrame(tagFUNC *);

enum { KIND_REG = 1, KIND_MEMORY = 6, KIND_CONSTANT = 7, KIND_REGSET = 0x0a, KIND_LABEL = 0x1a };

CHECKED_READ(kind)
CHECKED_READ(reg)

// The original keeps the pointer to the thread's state here, and reads the kinds below into a register.
static __forceinline ThreadState *State() { ThreadState *state = &tls_0.state; __assume(state != 0); return state; }
static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char kind = leaf->kind; __assume(leaf != 0); return kind; }
// Read again at each use.
static __forceinline Tuple *NextOf(Tuple *leaf) { __assume(leaf != 0); return leaf->next; }
static __forceinline int IsRegOrTemporary(unsigned char kind)
{
    int mask = 1 << kind & 6;
    return mask;
}

// Whether the upper half of the leaf's register is known to be zero. The state is read before the register's number.
static __forceinline bool IsZeroExtended(const unsigned char *zeroExtended, Tuple *leaf)
{
    ThreadState *state = State();
    unsigned long reg = leaf->reg->number;
    return zeroExtended[state->registers[reg].number - 1] != 0;
}

// The size stands on the left and is a parameter: the original loads the constant into a register and compares 16 bits.
static __forceinline bool IsSize(const TupleType &type, unsigned short size) { return size == type.Size(); }

// Which operand of the instruction. It only keeps the two copies of CopyOperandType apart, each has its own counts.
enum Operand { SRC, DST };
template<Operand which> static __forceinline bool CopyOperandType(Tuple *leaf)
{
    const TupleType &type = leaf->type;
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
            TupleType::EquivType(type, g_103e7368) ||
            (type.BaseType() == 12 && type.Size() <= 16) ||
            (type.BaseType() == 13 && type.Size() <= 16) ||
            (type.BaseType() == 14 && type.Size() <= 16);
}

static __forceinline bool IsCopy(Tuple *t)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return true;
    case 0x151: case 0x33c:
        if (!CopyOperandType<SRC>(t->src) || !CopyOperandType<DST>(t->dst))
            return false;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (t->type.Size() < 16)
            return true;
        return false;
    default:
        return false;
    }
}

// The rest of a scan that SbvNextEx started.
static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word, base;
    if ((unsigned long)pos->remaining) {
        base = 0;
        word = (unsigned long)pos->remaining;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long bit, index;
    if (_BitScanForward(&bit, word)) {
        bit += base;
        index = pos->node->firstBit + bit;
        pos->remaining &= BIT_clear_masks[index & 63];
    } else {
        index = ~0UL;
    }
    return index;
}

// The first member of the set behind `pos`: SbvNextEx (bitvect.obj). It stands here with a body because the original was
// linked with whole-program optimization: the compiler sees that the scan does not keep the address of `pos`.
__declspec(noinline) unsigned long SbvNextEx(tagBV *set, tagSBVNEXTPOS *pos)
{
    if (set) {
        pos->node = set->head;
        pos->remaining = set->head ? set->head->bits : 0;
    }
    return NextBit(pos);
}

static __forceinline bool IsRealInstruction(Tuple *t)
{
    return t->get_opcode() != 0 && t->get_opcode() < 0x4f5 && t->get_kind() != 0xe;
}

// Whether a leaf is a physical register. A macro, because each place that asks has its own counts in the profile.
#define IsPhysical(leaf) ((leaf)->kind == KIND_REG && (leaf)->reg && (leaf)->reg->kind == 1)

static __forceinline void MakeInt(Tuple *t, Tuple *dst)
{
    t->type = g_103fa654;
    SzoRetypeLeaf(dst, g_103fa654, 0);
}

static __forceinline void Narrow(Tuple *leaf, TupleType type)
{
    leaf->reg = RegGetSubReg(leaf->reg, 0x20, 0);
    Tuple::ChangeLeafType(leaf, type);
}

// @ 0x100e0760 forced 0,1,2,3,4,5,6,7,8,9,10,11,58,16,17,18,19,20,21,22,23,24,25,26,27,45,46,47,48,49,50,51,52,87,88,29,30,31,32,33,76,77,78,79,80,81,28,35,36,37,38,53,54,55,39,40,226,41,42,43,44,61,62,169,56,57,121,122,123,124,125,126,127,128,129,133,134,135,157,158,130,72,73,74,75,59,60,63,64,65,66,67,68,103,104,105,106,107,108,12,13,14,15,159,71,85,86,69,70,95,96,131,132,186,187,89,90,99,100,101,83,84,97,98,160,161,162,163,164,102,34,91,92,93,94,113,115,116,117,118,119,136,137,138,156,109,110,111,165,166,167,176,177,178,179,140,141,142,143,144,145,146,181,182,183,184,185,199,114,120,82,150,151,153,147,170,112,154,155,168,139,152~,148,191,171,172,173,174,175,188,189,190,194,195,196,197,198,202,203,200,201,208,209,210,211,213,215,216,217,218,219,220,222,224,225~,149,192,204,205,180,193/206,207,212,214,221,223,227,228,229; lines docs/forced/100e0760.txt
void LoFinalRunAtEnd(tagFUNC *func)
{
    bool changed = false;
    MscWrnAvxSseMixing(func);
    // Which of the sixteen registers were last written with four bytes, so that their upper halves are zero.
    unsigned char zeroExtended[16];
    memset(zeroExtended, 0, sizeof zeroExtended);

    Tuple *end = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        Tuple *before = t->prev;
        while (before->opcode == 0x3eb)
            before = before->prev;
        if (before->flags & 1) {
            for (Tuple *dst = before->dst; dst; dst = dst->next) {
                if (IsPhysical(dst)) {
                    unsigned long reg = dst->reg->number;
                    unsigned number = State()->registers[reg].whole->number;
                    if (number > 16)
                        continue;
                    if (number >= 1)
                        zeroExtended[number - 1] = IsSize(dst->type, 4) && IsRealInstruction(before);
                } else if (dst->kind == KIND_REGSET) {
                    tagSBVNEXTPOS pos;
                    unsigned long bit = SbvNextEx(dst->registers, &pos);
                    if (bit == ~0UL)
                        continue;
                    tagSYM *registers = State()->registers;
                    for (; bit != ~0UL; bit = NextBit(&pos)) {
                        unsigned number = registers[bit].whole->number - 1;
                        if (number <= 15)
                            zeroExtended[number] = 0;
                    }
                }
            }
        }

        if (!(t->flags & 1)) {
            if (t->kind == KIND_LABEL)
                memset(zeroExtended, 0, sizeof zeroExtended);
            if (t->opcode == 0x597) {
                changed |= LoFinalTryCallRetToJmp(t, func);
                next = t->next;
            }
            continue;
        }
        switch (t->opcode) {
        case 0x155: t->opcode = MapOpcode(0x154); break;
        case 0x15a: t->opcode = MapOpcode(0x159); break;
        }
        unsigned long opcode = t->opcode;
        if (IsCopy(t) && t->dst->kind == KIND_REG && t->src->kind == KIND_REG &&
                MdmRegsEqual(t->dst->reg, t->src->reg)) {
            Tuple::Remove(t, 0);
            continue;
        }

        unsigned long selector = opcode;        // the original counts down in a copy: sub esi, 15dh
        switch (selector) {
        case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a:
        case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
        case 0x13b: {
            Tuple *src = t->src;
            Tuple *dst = t->dst;
            if (KindOf(dst) != KIND_REG)
                break;
            if (src->kind == KIND_REG && dst->reg == src->reg && (opcode == 0x13b || IsSize(t->type, 8))) {
                Tuple::Remove(t, 0);
                break;
            }
            if (dst->kind != KIND_REG)          // the original asks this twice
                break;
            tagSYM *whole = dst->sym->whole;
            if (dst->type.Size() != whole->size) {
                unsigned number = dst->reg->whole->number;
                if (number != 1 && number != 2 && number != 8 && (number < 3 || number > 16))
                    break;
            }
            unsigned char kind = KindOf(src);
            if (kind == KIND_CONSTANT) {
                if (t->type.Size() != 8)
                    break;
                __int64 value = src->value;
                if (value == Tuple::FixIval(src->value, g_103fa654) && dst->kind == KIND_REG) {
                    TupleType type;
                    type.Set(t->type.BaseType(), 4);
                    t->type = type;
                    Narrow(dst, type);
                    Tuple::ChangeLeafType(src, type);
                }
                break;
            }
            if (kind == KIND_REG && IsSize(t->type, 8) && IsZeroExtended(zeroExtended, src) &&
                    (opcode == 0x13b || IsZeroExtended(zeroExtended, dst))) {
                TupleType made; made.Init((TyBaseType)t->type.BaseType(), 4, ALIGN_0);
                TupleType type = made;          // the original keeps the made type and its copy in two slots
                t->type = type;
                Narrow(dst, type);
                Narrow(src, type);
                break;
            }
            if (opcode != 0x13b)
                break;
            if (kind != KIND_MEMORY && !IsRegOrTemporary(kind))
                break;
            if (!(t->type.Size() == 2 || t->type.Size() == 1 && State()->extendBytes))
                break;
            if (kind == KIND_MEMORY && src->opcode == 0x504)
                break;
            t->opcode = MapOpcode(t->type.Size() == 1 ? 0x160 : 0x162);
            MakeInt(t, dst);
            break;
        }
        case 0x0a:
            PpBitOp(t, 0x14);
            break;
        case 0x82:
        case 0x212:
            LoFinalOptimizeRet(t);
            break;
        case 0x16d:
            PpBitOp(t, 0x15);
            break;
        case 0x2a4:
            LoTestToBitTestPeep(t);
            break;
        case 0x577:
            Tuple::Remove(t, 0);
            break;
        case 0x2b5: {
            PpBitOp(t, 0x13);
            if (t->opcode != 0x2b5)
                break;
            Tuple *dst = t->dst;
            if (dst->type.Size() == 8 && t->src->kind == KIND_REG && KindOf(NextOf(t->src)) == KIND_REG &&
                    MdmRegsEqual(t->src->reg, NextOf(t->src)->reg)) {
                MakeInt(t, dst);
                SzoRetypeLeaf(t->src, g_103fa654, 0);
                SzoRetypeLeaf(t->src->next, g_103fa654, 0);
            }
            break;
        }
        case 0x154: case 0x159: case 0x33e: case 0x342:
            if (t->dst->kind == KIND_REG && t->src->kind == KIND_REG && MdmRegsEqual(t->dst->reg, t->src->reg)) {
                Tuple::Remove(t, 0);
            } else if (MscIsLoadingZero(t->src)) {
                t->opcode = MapOpcode(0x2b7);
                Tuple::ReplaceSrc(t, t->src, t->dst);
                Tuple::AppendSrc(t, t->dst);
            } else if ((t->dst->type.bits & 0x1f000) == 0x5000 && KindOf(t->src) == KIND_REG &&
                    t->dst->kind == KIND_REG) {
                t->opcode = MapOpcode(0x13d);
            }
            break;
        case 0x15c:
            if (IsPhysical(t->dst) && IsPhysical(t->src) && t->dst->type.Size() == 8 && t->src->type.Size() == 4 &&
                    Read_reg(t->dst)->whole->number == 1 && Read_reg(t->src)->whole->number == 1)
                t->opcode = MapOpcode(0x1b);
            break;
        case 0x15d:
            if (IsPhysical(t->dst) && IsPhysical(t->src) && t->dst->type.Size() == 4 && t->src->type.Size() == 2 &&
                    Read_reg(t->dst)->whole->number == 1 && Read_reg(t->src)->whole->number == 1)
                t->opcode = MapOpcode(0x71);
            break;
        case 0x161:
            t->opcode = MapOpcode(0x13b);
            MakeInt(t, t->dst);
            break;
        case 0x160:
            if (t->dst->type.Size() == 2 && t->dst->sym->kind == 3) {
                MakeInt(t, t->dst);
                break;
            }
            // fall through
        case 0x162:
            if (t->dst->type.Size() == 8 && IsPhysical(t->dst))
                MakeInt(t, t->dst);
            break;
        }
    }

    if (changed) {
        if (!(func->flagsE4 & 0x80000))
            TryRemoveArgumentAreaFromStackFrame(func);
        else
            LoFinalCleanupFunclet(func);
    }
}
