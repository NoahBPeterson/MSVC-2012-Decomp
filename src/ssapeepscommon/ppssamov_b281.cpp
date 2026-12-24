// build: ltcg
// PpSsaMov (ssapeepscommon.obj), from c2.dll 17.00.61030. It leaves ecx alive across set_ssa_DefNo, whose body the link
// has to see for that.
// The Tuple layout is read off 17.00.61030, as in src/include/tuple.h; the
// members are declared here so their public names come out right.

struct tagSYM;

enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };

class TupleType {
public:
    unsigned bits;                  // 0x00

    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
    TyBaseType Base() const { return (TyBaseType)(bits >> 12 & 0x1f); }
    unsigned short Size() const { return bits & 0xfff; }

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    union { Tuple *prev; Tuple *udLink; };          // 0x18
    union { void *block; unsigned operandFlags; };  // 0x1c
    unsigned field_20;              // 0x20
    union { void *field_24; Tuple *symTuple; tagSYM *sym; }; // 0x24
    union {
        __int64 value;              // 0x28
        struct {
            tagSYM *reg;            // 0x28
            union { int field_2c; Tuple *parameters; }; // 0x2c
        };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *UseLeaf(Tuple *t);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *PrependSrc(Tuple *t, Tuple *a);
    static Tuple *InsertSrc1(Tuple *instr, Tuple *leaf);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    void set_ssa_DefNo(unsigned value);
};

#pragma pack(push, 1)
struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 8
    unsigned char flags_9;          // 9
    char pad_a[2];
    tagSYM *root;                   // 0xc
    char pad_10[0x20 - 0x10];
    unsigned number;                // 0x20
    char pad_24[4];
    int field_28;                   // 0x28
    char pad_2c[0x38 - 0x2c];
    unsigned flags;                 // 0x38
    char pad_3c[0x64 - 0x3c];
};

struct SsaUse {
    Tuple **sym;                    // 0
    Tuple *use;                     // 4
};

struct SsaDefUses {
    unsigned count;                 // 0
    unsigned capacity;              // 4
    SsaUse *list;                   // 8
};

struct DcccInfo {
    char pad_0[0x58];
    unsigned field_58;              // 0x58
    char pad_5c[0xe8 - 0x5c];
    unsigned field_e8;              // 0xe8
};

struct ThreadState {
    char pad_100[0xdccc - 0x100];
    DcccInfo *field_dccc;           // 0xdccc
    char pad_dcd0[0x113f4 - 0xdcd0];
    tagSYM *regs;                   // 0x113f4
    char pad_113f8[0x114cc - 0x113f8];
    SsaDefUses *defUses;            // 0x114cc
};
#pragma pack(pop)

// The block of thread-local state; the link of this file alone needs it to start at 0x100, not at 0, for the same offsets.
extern __declspec(thread) ThreadState tls_100;
extern const unsigned long RegAttrib[];
int __fastcall PpCanPropagateForward(Tuple *a, Tuple *b, Tuple *c);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
void __fastcall PpSsaTupRemove(Tuple *t);
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int extra);

// The body of Tuple::set_ssa_DefNo (tupleGetSet/operands.cpp): it leaves ecx alone, and PpSsaMov uses that.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}

// Another caller, with a value that is not 0: without one the link takes the argument for a constant and drops it.
void __fastcall SetDefNo(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

// The kind tests keep their mask in a value: the compiler then leaves the
// `shl`/`and` pair alone instead of turning it into a `test` (docs/codegen.md).
__forceinline int Reg12Mask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

__forceinline int Reg56Mask(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Each helper below reads its leaf again, as the original does.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

__forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Reads that stay apart: each use of an accessor is a load of its own.
__forceinline unsigned char Read_kind(Tuple *t)
{
    _ReadWriteBarrier();
    return t->kind;
}

__forceinline tagSYM *Read_reg(Tuple *t)
{
    __assume(t != 0);
    return t->reg;
}

// Whether a leaf is a physical register.
__forceinline bool IsPhysReg(Tuple *leaf)
{
    if (KindOf(leaf) != 1)
        return false;
    tagSYM *reg = Read_reg(leaf);
    return reg && reg->kind == 1;
}

// Whether SSA covers a leaf: not a register with a fixed use.
__forceinline bool InSsa(Tuple *leaf, unsigned char kind)
{
    if (!Reg12Mask(kind) && !Reg56Mask(KindOf(leaf)))
        return false;
    if (kind == 1) {
        tagSYM *reg = Read_reg(leaf);
        if (reg && reg->kind == 1 && (RegAttrib[reg->number] & 4))
            return false;
    }
    return true;
}

__forceinline bool InSsa(Tuple *leaf)
{
    return InSsa(leaf, Read_kind(leaf));
}

__forceinline Tuple *Read_prev(Tuple *t)
{
    __assume(t != 0);
    return t->prev;
}

// The definition an SSA leaf refers to.
__forceinline Tuple *SsaDef(Tuple *leaf)
{
    if (!InSsa(leaf))
        return 0;
    return leaf->prev;
}

__forceinline DcccInfo *Dccc(ThreadState *state)
{
    __assume(state != 0);
    return state->field_dccc;
}

__forceinline SsaDefUses *DefUses(ThreadState *state)
{
    __assume(state != 0);
    return state->defUses;
}

extern TupleType g_103fa300;
int __fastcall PpDstUse(Tuple *a, Tuple *b);
int __fastcall PpSsaCanReplaceByAnotherRegister(Tuple *t, Tuple *reg);
int __fastcall PpSsaMdCanDelete(Tuple *t);
Tuple *__fastcall PpSsaSimpleHigh32BitsZero(Tuple *t);
int __fastcall PpSsaHigh32BitsZero(Tuple *t, int flag, int *out);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int offset, int flag);

__forceinline unsigned Number(tagSYM *reg)
{
    unsigned number = reg->number;
    _ReadWriteBarrier();
    return number;
}

// Whether the upper half of the source does not matter. The opcode is tested twice, as in the original.
__forceinline int IgnoresHigh(Tuple *t, Tuple *src)
{
    int high = 0;
    if (t->opcode == 0x13b || (t->opcode == 0x161 && SsaDef(src) && PpSsaSimpleHigh32BitsZero(src)))
        return 1;
    int zero = t->opcode == 0x13b || (t->opcode == 0x161 && SsaDef(src) && PpSsaHigh32BitsZero(src, 0, &high));
    return high ? 0 : zero;
}

// @ 0x10076630 forced 0,1,2,3,5,6,7,8,9,10,12,13,14,15,16,17,18,19,20,21,23,24,26,49,50,51,57,58,60,88,89,90,91,94,96,97,98,99,104,105,59,67,68,71,72,74,75,76,77,78,79,80,82,84,85,86,87,4~,61,62,63,66,22~,52,53,54,55,56,64,65,27,28,30,31,32,33,34,35,36,37,38,40,41,42,43,44,45,47,48,73~,92,46,81~,83,95,69,70,100,101,102,103/11,25,29,39,93; prio _dst$1 first; reg _replaced$1 ecx; order 0 4 < 5 < 2 < 6 < 7 < 3; order 2 4 < 3
int __fastcall PpSsaMov(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (!IsPhysReg(src))
        return 0;
    Tuple *dst = t->dst;
    if (!SsaDef(dst) || !SsaDef(src))
        return 0;

    if (IsPhysReg(dst)) {
        if (PpDstUse(src, t))
            return 0;
    } else {
        if (Read_kind(dst) != 2)
            return 0;
        tagSYM *sym = dst->sym;
        if (dst->operandFlags & 0x2100)
            return 0;
        if (tls_100.defUses[dst->field_14 >> 2].count == 0 && PpSsaMdCanDelete(t) && sym->kind == 4 &&
            !(sym->flags_9 & 2)) {
            *out = t->next;
            PpSsaTupRemove(t);
            return 1;
        }
        return 0;
    }

    if (Dccc(&tls_100)->field_58 && Number(dst->reg) == Dccc(&tls_100)->field_58)
        return 0;
    if (((Dccc(&tls_100)->field_e8 & 0x4000000) || (Dccc(&tls_100)->field_e8 & 0x8000000)) &&
        dst->reg == &tls_100.regs[6])
        return 0;

    Tuple *srcDef = src->prev;
    int result = 0;
    unsigned idx = dst->field_14 >> 2;
    int size = src->type.Size();
    int ignoreHigh = IgnoresHigh(t, src);

    unsigned i = 0;
    while (i < tls_100.defUses[idx].count) {
        Tuple **sym = DefUses(&tls_100)[idx].list[i].sym;
        Tuple *use = DefUses(&tls_100)[idx].list[i].use;
        Tuple *name = *sym;
        do {
            if (name->type.Size() > size) {
                if (size != 4 || t->opcode != 0x161)
                    break;
                if (use->opcode != 0x13b && !(name->operandFlags & 0x80))
                    break;
            }
            if (!(name->operandFlags & 0x80) || !ignoreHigh) {
                if (!PpSsaCanReplaceByAnotherRegister(use, name))
                    break;
                if (!IsPhysReg(use->dst) && (t->opcode != 0x13b || tls_100.defUses[idx].count != 1))
                    break;
                if (t->field_2c != use->field_2c)
                    break;
            }
            if (!PpCanPropagateForward(t->src, t, use))
                break;
            name = *sym;
            SsaRemoveAllUses(use);
            Tuple *leaf = *sym;
            if (!(leaf->operandFlags & 0x80) && leaf->type.Size() > size) {
                use->opcode = MapOpcode(0x161);
                Tuple::ChangeLeafType(use->src, g_103fa300);
                Tuple *wide = use->src;
                wide->reg = RegGetSubReg(&tls_100.regs[wide->reg->root->number], 0x20, 0);
            }
            Tuple *next;
            for (Tuple *p = use->src; p; p = next) {
                next = p->next;
                if (InSsa(p, KindOf(p)) && Read_prev(p) == dst && Read_prev(p) &&
                    ((p->operandFlags & 0x80) || p == name)) {
                    TupleType type = p->type;
                    Tuple *replaced = Tuple::ReplaceSrc(use, p, t->src);
                    if (replaced->type.Size() != type.Size())
                        SzoRetypeLeaf(replaced, type, 0);
                    replaced->field_14 &= ~3u;
                    replaced->set_ssa_DefNo(0);
                    replaced->prev = srcDef;
                    result = 1;
                }
            }
            SsaAddAllUses(use);
        } while (0);
        if (tls_100.defUses[idx].list[i].sym == sym)
            ++i;
    }

    if (result)
        *out = t->next;
    if (DefUses(&tls_100)[idx].count == 0) {
        *out = t->next;
        PpSsaTupRemove(t);
        result = 1;
    }
    return result;
}

