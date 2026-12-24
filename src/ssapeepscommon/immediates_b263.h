// Shared by the SSA peepholes that fold immediates and addresses (shl, rewritebylea, add-immediate, lea).
#pragma once

enum tagMEMPOOL { MP_DEFAULT };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };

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
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    __forceinline TyBaseType Base() const { return (TyBaseType)(bits >> 12 & 0x1f); }
    static bool EquivType(const TupleType &, const TupleType &);
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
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
    union {
        struct { unsigned scale : 4; unsigned field_1c : 3; unsigned isMemRefReg : 1; };
        unsigned flags;                          // 0x1c
    };
    int field_20;
    tagSYM *sym;                                 // 0x24
    union {
        __int64 value;                           // 0x28: of an integer constant
        struct { tagSYM *reg; tagSYM *symbol; };
        struct { unsigned low; long high; };
    };
    Tuple *src;                                  // 0x30
    Tuple *dst;                                  // 0x34
    long offset;                                 // 0x38: of an address

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *FindMemRef(Tuple *, Tuple *, Tuple **);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *InsertAfterLeaf(Tuple *, Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void SwapSrcs(Tuple *);
    void set_ssa_DefNo(unsigned);
};

struct SsaUse { Tuple **link; Tuple *instr; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
struct TargetOptions { char field_0[0x398]; unsigned char flags; };

struct ThreadState {
    char field_0[0x850];
    TargetOptions *options;                      // 0x850
    char field_854[0xdd08 - 0x854];
    int field_dd08;                              // 0xdd08
    char field_dd0c[0x113f4 - 0xdd0c];
    tagSYM *regs;                                // 0x113f4: the physical registers
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;                            // 0x114cc: the uses of each SSA definition
    char field_114d0[0x115ac - 0x114d0];
    int field_115ac;                             // 0x115ac
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

enum { REG_FLAGS = 0x161 };

unsigned long MapOpcode(unsigned long);
Tuple *PpSsaFindDef(Tuple *, Tuple **);
int PpSsaNotUseCarryOverflow(Tuple *, Tuple *, int);
int PpCcLiveAtTuple(Tuple *);
int PpSsaIsAGUOperationCandidate(Tuple *);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void PpSsaTupRemoveSrc(Tuple *, Tuple *);
void PpSsaTupAppendSrc(Tuple *, Tuple *);
void PpSsaTupRemove(Tuple *);
void PpAddCcDst(Tuple *);
void PpSsaRetypeReg(Tuple *, TupleType);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYM *RegGetSubReg(tagSYM *, int, int);
unsigned MdmDefCost(Tuple *);
unsigned MdmOprEncodeCost(Tuple *);

// Accessors: the original reads the member again at each use (docs/codegen.md, "Reading fields").
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline Tuple *NextOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

static __forceinline Tuple *DstOf(Tuple *t)
{
    __assume(t != 0);
    return t->dst;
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

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

// The value of an integer constant.
static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = t->value;
    __assume(t != 0);
    return value;
}

static __forceinline bool IsIntConst(Tuple *t)
{
    return KindOf(t) == 7;
}

// The same, read again although it is in a register already; the original loads the high half first.
static __forceinline __int64 RereadValue(Tuple *t)
{
    union { __int64 whole; struct { unsigned low; long high; }; } value;
    _ReadWriteBarrier();
    value.high = t->high;
    value.low = t->low;
    _ReadWriteBarrier();
    return value.whole;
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

// A use of an SSA definition: the place that points at the operand, and the instruction. The table is read again for each.
static __forceinline Tuple **LinkOf(unsigned id, unsigned i)
{
    _ReadWriteBarrier();
    return tls_0.uses[id].list[i].link;
}

static __forceinline Tuple *InstrOf(unsigned id, unsigned i)
{
    _ReadWriteBarrier();
    return tls_0.uses[id].list[i].instr;
}

// The operand through which an instruction writes the flags.
static __forceinline Tuple *FlagsOf(Tuple *instr)
{
    return Tuple::FindDstRegInterf(instr, &tls_0.regs[REG_FLAGS]);
}
