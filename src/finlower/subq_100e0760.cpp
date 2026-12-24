// build: /O2 /GS /Oy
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
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { unsigned base = bits >> 12 & 0x1f; __assume(base < 32); return base; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    void Set(unsigned base, unsigned size) { bits = (base & 0x1f) << 12 | size & 0xfff; }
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
struct tagBV;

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
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) tagSYM *tls_113f4;            // the registers once more, by their own name
extern const TupleType g_103fa654;                      // a four-byte integer
extern const TupleType g_103e7370, g_103e736c, g_103e7368;

int MscWrnAvxSseMixing(tagFUNC *);
int MdmRegsEqual(tagSYM *, tagSYM *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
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

// The original keeps the pointer to the thread's state here, and reads the kinds below into a register.
static __forceinline ThreadState *State() { ThreadState *state = &tls_8; __assume(state != 0); return state; }
static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char kind = leaf->kind; __assume(leaf != 0); return kind; }
// Read again at each use.
static __forceinline Tuple *NextOf(Tuple *leaf) { __assume(leaf != 0); return leaf->next; }
static __forceinline int IsRegOrTemporary(unsigned char kind)
{
    int mask = 1 << kind & 6;
    if (!mask)
        return 0;
    return mask;
}

// The size of a type, compared by value as a class: that keeps the compare 16 bits wide with the constant first.
struct TypeSize {
    unsigned short value;
    TypeSize(unsigned short v) : value(v) {}
    bool operator==(const TypeSize &other) const { return value == other.value; }
};
static __forceinline bool IsSize(TypeSize size, TypeSize want) { return want == size; }

static __forceinline bool CopyOperandType(Tuple *leaf)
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
        if (!CopyOperandType(t->src) || !CopyOperandType(t->dst))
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
    unsigned long word = (unsigned long)pos->remaining;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + bit + base;
    pos->remaining &= BIT_clear_masks[index & 63];
    return index;
}

static __forceinline bool IsRealInstruction(Tuple *t)
{
    return t->get_opcode() != 0 && t->get_opcode() < 0x4f5 && t->get_kind() != 0xe;
}

static __forceinline int IsPhysical(Tuple *leaf) { return leaf->kind == KIND_REG && leaf->reg && leaf->reg->kind == 1; }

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

// @ 0x100e0760 open 86% other: every arm, call and table of the original is there. Left: the profile tests 0x13b first and splits the main switch by hand-like compares; get_opcode and get_kind leave ecx alone and Remove takes no second argument (whole-program link); the current instruction lives in edi and the operand of the definition walk in ebx, both in the stack here; block order. The vector type test as three tests in a row, the checked reads and the sizes compared by value brought it from 83%
void LoFinalRunAtEnd(tagFUNC *func)
{
    bool changed = false;
    MscWrnAvxSseMixing(func);
    // Which of the sixteen registers were last written with four bytes, so that their upper halves are zero.
    __declspec(align(8)) unsigned char zeroExtended[16];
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
                    unsigned number = State()->registers[dst->reg->number].whole->number;
                    if (number > 16)
                        continue;
                    if (number >= 1)
                        zeroExtended[number - 1] = IsSize(dst->type.Size(), 4) && IsRealInstruction(before);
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
        if (IsCopy(t) && t->dst->kind == KIND_REG && t->src->kind == KIND_REG &&
                MdmRegsEqual(t->dst->reg, t->src->reg)) {
            Tuple::Remove(t, 0);
            continue;
        }

        unsigned long opcode = t->opcode;
        switch (opcode) {
        case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a:
        case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
        case 0x13b: {
            Tuple *dst = t->dst;
            Tuple *src = t->src;
            if (KindOf(dst) != KIND_REG)
                break;
            if (Read_kind(src) == KIND_REG && dst->reg == src->reg && (opcode == 0x13b || IsSize(t->type.Size(), 8))) {
                Tuple::Remove(t, 0);
                break;
            }
            if (dst->kind != KIND_REG)
                break;
            if (dst->type.Size() != dst->sym->whole->size) {
                unsigned number = dst->reg->whole->number;
                if (number != 1 && number != 2 && number != 8 && (number < 3 || number > 16))
                    break;
            }
            unsigned char kind = KindOf(src);
            if (kind == KIND_CONSTANT) {
                if (t->type.Size() != 8)
                    break;
                __int64 value = src->value;
                if (Tuple::FixIval(src->value, g_103fa654) == value && dst->kind == KIND_REG) {
                    TupleType type;
                    type.Set(t->type.BaseType(), 4);
                    t->type = type;
                    Narrow(dst, type);
                    Tuple::ChangeLeafType(src, type);
                }
                break;
            }
            if (kind == KIND_REG && IsSize(t->type.Size(), 8) && zeroExtended[tls_113f4[src->reg->number].number - 1] &&
                    (opcode == 0x13b || zeroExtended[tls_113f4[dst->reg->number].number - 1])) {
                TupleType type;
                type.Init((TyBaseType)t->type.BaseType(), 4, ALIGN_0);
                t->type = type;
                Narrow(dst, type);
                Narrow(src, type);
                break;
            }
            if (opcode != 0x13b)
                break;
            if (kind != KIND_MEMORY && !IsRegOrTemporary(kind))
                break;
            unsigned short size = t->type.Size();
            if (size == 2 || size == 1 && State()->extendBytes) {
                if (kind == KIND_MEMORY && src->opcode == 0x504)
                    break;
                t->opcode = MapOpcode(size == 1 ? 0x160 : 0x162);
                MakeInt(t, dst);
            }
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
                    t->dst->reg->whole->number == 1 && t->src->reg->whole->number == 1)
                t->opcode = MapOpcode(0x1b);
            break;
        case 0x15d:
            if (IsPhysical(t->dst) && IsPhysical(t->src) && t->dst->type.Size() == 4 && t->src->type.Size() == 2 &&
                    t->dst->reg->whole->number == 1 && t->src->reg->whole->number == 1)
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
        if (func->flagsE4 & 0x80000)
            LoFinalCleanupFunclet(func);
        else
            TryRemoveArgumentAreaFromStackFrame(func);
    }
}
