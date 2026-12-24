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
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);

static __forceinline bool IsReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_reg(t)->kind == KIND_REG;
}

static __forceinline bool IsAssignedReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_reg(t)->kind == KIND_REG && (RegAttrib[Read_reg(t)->number] & 4);
}

static __forceinline int IsRegister(Tuple *t) { return (1 << Read_kind(t)) & 6; }
static __forceinline int IsMemRef(Tuple *t) { return (1 << Read_kind(t)) & 0x60; }
static __forceinline bool IsConst(Tuple *t) { return Read_kind(t) == KIND_CONST; }

// Whether SSA numbers the operand.
static __forceinline bool HasSsaDef(Tuple *t)
{
    return (IsRegister(t) || IsMemRef(t)) && !IsAssignedReg(t) && t->prev;
}

// @ 0x1019af00 open 92% regalloc: t and src sit in ebx and edi in the original (with that and three more choices forced, 31 instructions still differ); left are the kind masks, `test al, 6` here for `and eax, 6` (a helper that returns the mask gives the `and`, but then 0xfff moves from the stack into registers), the second read of src->reg, and the block order
int __fastcall PpSsaMOVZX(Tuple *t, Tuple **out)
{
    if (tls_0.mode == 1)
        return 0;
    if (!IsReg(t->dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src) || !HasSsaDef(src))
        return 0;
    Tuple *reaching;
    Tuple *def = PpSsaFindDef(src, &reaching);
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

    if (def->type.Size() < t->type.Size())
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
            if (src->type.ByteCount() * 8 + Read_next(def->src)->value != def->type.ByteCount() * 8)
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
