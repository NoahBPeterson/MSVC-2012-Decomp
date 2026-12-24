// Removal of a sign extension whose operand cannot be negative, or is
// sign-extended already. Reconstructed from the disassembly of ssapeepscommon.obj.
#include "accessors.h"

// Tuple::kind and tagSYM::kind
enum { KIND_REG = 1, KIND_CONST = 7 };

// Tuple::opcode
enum { OP_AND = 0x0a, OP_MOVZX = 0x13b, OP_MOVSX8 = 0x160, OP_MOVSX16 = 0x161, OP_MOVSX = 0x162, OP_SHR = 0x28a };

class TupleType {
public:
    unsigned bits;                  // bits 0..11 the size, 12..16 the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    int ByteCount() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 0x08
    unsigned char flags;            // 0x09
    char pad_a[2];
    tagSYM *root;                   // 0x0c: the register that contains this one
    char pad_10[0x10];
    unsigned number;                // 0x20
    char pad_24[0x64 - 0x24];
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char pad_d[3];
    TupleType type;                 // 0x10
    char pad_14[4];
    Tuple *prev;                    // 0x18: of an operand, its instruction
    char pad_1c[0x24 - 0x1c];
    tagSYM *sym;                    // 0x24: the variable that the register holds
    union {
        struct { tagSYM *reg; Tuple *field_2c; Tuple *src; Tuple *dst; };   // 0x28
        __int64 value;              // 0x28
    };
    static Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
};
CHECKED_READ(next)
CHECKED_READ(kind)
CHECKED_READ(reg)

struct ThreadState {
    char pad_0[0x1073c];
    int mode;                       // 0x1073c
    char pad_10740[0x113f4 - 0x10740];
    tagSYM *registers;              // 0x113f4
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

unsigned long __fastcall MapOpcode(unsigned long);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);

static __forceinline bool IsReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_reg(t)->kind == KIND_REG;
}

static __forceinline bool IsConst(Tuple *t) { return Read_kind(t) == KIND_CONST; }

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md).
static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Whether SSA numbers the operand. The volatile reads keep the original's second load of the kind and of the register,
// which IsReg has just tested.
static __forceinline bool HasSsaDef(Tuple *t)
{
    unsigned char kind = *(volatile unsigned char *)&t->kind;
    if (!KindMask(kind, 6) && !KindMask(kind, 0x60))
        return false;
    if (kind == KIND_REG) {
        tagSYM *reg = *(tagSYM *volatile *)&t->reg;
        if (reg && reg->kind == KIND_REG && (RegAttrib[reg->number] & 4))
            return false;
    }
    if (!t->prev)
        return false;
    return true;
}

// The size in the lower bits of a type word. The barrier makes c2 read the word from its stack slot, as the original does.
static __forceinline int SizeAgain(unsigned &bits)
{
    _ReadWriteBarrier();
    return bits & 0xfff;
}

// @ 0x1019af00 forced 0,1,2,3,4,28,37,38,5,6,7,9,10,11,12,13,14,15,16,20,21,22,23,29,30,31,32,18,19,17,24,25,26,27,33,34,35,36/8; reg t ebx; reg src edi; reg defType eax; reg t538 cx; cse L7#7 off; cse L7#8 off; frame align pad; order 21 19 < 12
int __fastcall PpSsaMOVZX(Tuple *t, Tuple **out)
{
    if (tls_0.mode == 1)
        return 0;
    if (!IsReg(t->dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src) || !HasSsaDef(src))
        return 0;
    // One stack slot in the original: first what the call returns through its second argument, which nobody reads, and
    // then the type of the definition.
    unsigned defType;
    Tuple *def = PpSsaFindDef(src, (Tuple **)&defType);
    if (!def)
        return 0;

    // The extensions that leave a value this one does not change.
    unsigned extension = 0;
    unsigned wider = 0;
    unsigned limit;
    switch (t->opcode) {
    case OP_MOVSX8:
        limit = 0x80;
        extension = OP_MOVSX8;
        break;
    case OP_MOVSX16:
        limit = 0x8000;
        break;
    default:
        limit = 0x8000;
        wider = OP_MOVSX;
        extension = OP_MOVSX8;
        break;
    }

    defType = (unsigned short)def->type.bits;
    if ((unsigned short)(defType & 0xfff) < t->type.Size())
        return 0;
    if (def->opcode != extension && def->opcode != wider) {
        if (def->opcode == OP_AND) {
            if (!IsConst(Read_next(def->src)))
                return 0;
            if ((unsigned __int64)Read_next(def->src)->value >= limit)
                return 0;
        } else if (def->opcode == OP_SHR) {
            if (!IsConst(Read_next(def->src)))
                return 0;
            if (src->type.ByteCount() * 8 + Read_next(def->src)->value != SizeAgain(defType) * 8)
                return 0;
        } else {
            return 0;
        }
    }
    if (src->kind == KIND_REG && src->sym && (src->sym->root->flags & 0x20))
        return 0;

    t->opcode = MapOpcode(OP_MOVZX);
    Tuple::ChangeLeafType(t->src, t->type);
    Tuple *leaf = t->src;
    leaf->reg = RegGetSubReg(&tls_0.registers[leaf->reg->root->number], t->type.ByteCount() * 8, 0);
    *out = t;
    return 1;
}
