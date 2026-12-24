// ssapeeps.obj: the SAR peephole. An arithmetic shift right by the whole width less one, of a value that was itself
// shifted right, only spreads the sign: it becomes a sign extension of the flags the first shift leaves.

struct tagSYM {
    char field_0[8];
    unsigned char kind;                          // 0x08
    char field_9[3];
    tagSYM *base;                                // 0x0c: the full register
    char field_10[0x10];
    unsigned number;                             // 0x20
    char field_24[0x40];
};

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                 // 0x04
    unsigned opcode;                             // 0x08
    unsigned char kind;                          // 0x0c
    char field_d[3];
    TupleType type;                              // 0x10
    unsigned ssaKind : 2;                        // 0x14
    unsigned ssa : 30;                           // the SSA definition number
    union { Tuple *def; Tuple *prev; };          // 0x18
    char field_1c[0xc];
    union {
        __int64 value;                           // 0x28: of an integer constant
        struct { tagSYM *reg; void *block; };
    };
    Tuple *src;                                  // 0x30
    Tuple *dst;                                  // 0x34

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static void RemoveSrc(Tuple *, Tuple *);
    void set_ssa_DefNo(unsigned);
};

struct SsaUse { Tuple **link; Tuple *instr; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };

struct ThreadState {
    char field_0[0xdd08];
    int field_dd08;                              // 0xdd08
    char field_dd0c[0x113f4 - 0xdd0c];
    tagSYM *regs;                                // 0x113f4: the physical registers
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;                            // 0x114cc: the uses of each SSA definition
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

enum { REG_FLAGS = 0x161 };

unsigned long MapOpcode(unsigned long);
Tuple *PpSsaFindDef(Tuple *, Tuple **);
Tuple *ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);

// Accessors: the original reads the member again at each use (docs/codegen.md, "Reading fields").
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline Tuple *NextOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

static __forceinline Tuple *SrcOf(Tuple *t)
{
    __assume(t != 0);
    return t->src;
}

static __forceinline tagSYM *RegOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->reg;
}

// The value of an integer constant.
static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = t->value;
    __assume(t != 0);
    return value;
}

// The same, read again although the sign test has just read it.
static __forceinline __int64 RereadValue(Tuple *t)
{
    _ReadWriteBarrier();
    __int64 value = t->value;
    _ReadWriteBarrier();
    return value;
}

static __forceinline unsigned TypeBits(Tuple *t)
{
    unsigned bits = (unsigned short)t->type.bits;
    _ReadWriteBarrier();
    return bits;
}

static __forceinline bool IsIntConst(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind == 7;
}

// Whether a leaf is a physical register.
static __forceinline bool IsReg(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1;
}

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int LeafKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemRefKind(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool HasDef(Tuple *t)
{
    if (!LeafKind(t) && !MemRefKind(t))
        return false;
    if (IsReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    if (!t->def)
        return false;
    return true;
}

// The instruction that defines an operand.
static __forceinline Tuple *DefOf(Tuple *use)
{
    Tuple *leaf;
    return PpSsaFindDef(use, &leaf);
}

// How many uses an SSA definition has.
static __forceinline unsigned UseCount(Tuple *def)
{
    _ReadWriteBarrier();
    return tls_0.uses[def->ssa].count;
}

// The operand through which an instruction writes the flags.
static __forceinline Tuple *FlagsOf(Tuple *instr)
{
    return Tuple::FindDstRegInterf(instr, &tls_0.regs[REG_FLAGS]);
}

// @ 0x101a85a0 forced 0,35,36/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34; spill k0xfff; reg _dst$1 ecx; cse L23#7 off; cse L23#6 off; cse L17#1 off; reg _shift$1 esi; reg _amount$1 ebx; reg _value$1#2 esi; reg t719 eax; order 19 4 < 3; order 24 8 < 7; order 21 9 < 5
int PpSsaSar(Tuple *t, Tuple **out)
{
    if (tls_0.field_dd08)
        return 0;
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    if (RegOf(dst)->base != RegOf(src)->base)
        return 0;
    if (!IsIntConst(NextOf(src)))
        return 0;
    Tuple *count = NextOf(src);
    if (count->value < 0)
        return 0;
    __int64 length = RereadValue(count);
    unsigned bits = TypeBits(t);
    if (length != (int)(bits & 0xfff) * 8 - 1)
        return 0;
    if (UseCount(FlagsOf(t)))
        return 0;
    if (!HasDef(src))
        return 0;
    Tuple *shift = DefOf(src);
    if (!shift || shift->opcode != 0x288)
        return 0;
    Tuple *value = shift->src;
    if (!IsIntConst(NextOf(value)))
        return 0;
    unsigned shiftBits = TypeBits(shift);
    if ((shiftBits ^ bits) & 0xfff)
        return 0;
    // One test of both: written as two, the 64-bit comparison has its jumps the other way round.
    if (!(ValueOf(NextOf(value)) && NextOf(SrcOf(shift))->value <
            (int)(shiftBits & 0xfff) * 8))
        return 0;
    if (shift->block != t->block)
        return 0;
    // As UseCount(), but the original keeps a copy of the operand only after it has found the place in the table.
    Tuple *found = FlagsOf(shift);
    unsigned id = found->ssa;
    SsaDefUses *uses = tls_0.uses;
    unsigned offset = id * sizeof(SsaDefUses);
    __assume(offset != 1);                      // keeps the offset a value of its own
    Tuple *flags = found;
    _ReadWriteBarrier();
    if (((SsaDefUses *)((char *)uses + offset))->count)
        return 0;
    if (ItfUseOrDefInRange(shift->next, t->prev, flags))
        return 0;
    if (UseCount(shift->dst) != 1)
        return 0;

    shift->opcode = MapOpcode(0x28a);
    Tuple *amount = shift->src;
    NextOf(amount)->value = ((unsigned short)t->type.bits & 0xfff) * 8 - ValueOf(NextOf(amount));

    SsaRemoveAllUses(t);
    t->opcode = MapOpcode(0x21b);
    Tuple::RemoveSrc(t, t->src);
    Tuple::RemoveSrc(t, t->src);
    Tuple::AppendSrc(t, flags);
    t->src->ssaKind = 0;
    t->src->set_ssa_DefNo(0);
    t->src->def = flags;
    Tuple *phys = Tuple::MakePhysReg(t->dst->reg->number, t->type);
    Tuple::PrependSrc(t, phys);
    Tuple::PrependSrc(t, phys);
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
