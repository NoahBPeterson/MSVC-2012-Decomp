// lowerw.obj, lur.obj, lower.obj: type conversions of the wide machine, shifts by one turned into strength-reduced
// addresses, and the scratch registers of a call.

#include <string.h>
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum TyBaseType { TBT_INT = 2 };
enum TyFEAlign { TFA_DEFAULT = 0 };
enum SR_Action { SR_ACTION_UNKNOWN = 0, SR_ACTION_1 = 1, SR_ACTION_2 = 2, SR_ACTION_3 = 3, SR_ACTION_4 = 4 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size in bytes, 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline explicit TupleType(unsigned short size) : bits(size) {}
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Base() const { return (bits >> 12) & 0x1f; }
    int GetIndex() const;
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
    int IsCompatibleWith(TupleType other) const;
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYMBOL;
struct tagLOOP;
class Tuple;
struct tagBV;

class BottomUpInformation {
public:
    static bool __fastcall IsReadDeterministic(tagSYMBOL *sym);
    tagBV *get_ipKilledRegsBv();
};

struct CallInfo {                                   // of a call graph node
    char field_0[4];
    tagSYMBOL *symbol;                              // +4
    char field_8[0x48];
    BottomUpInformation bottomUp;                   // +0x50
    char field_51[0xf];
    int field_60;
};

#pragma pack(push, 1)
struct tagSYMBOL {                                  // a function's symbol
    char field_0[0x34];
    unsigned char kind;                             // +0x34
    char field_35[6];
    unsigned field_3b;
    char field_3f[0x19];
    CallInfo *info;                                 // +0x58
};
#pragma pack(pop)

struct tagSYM {                                     // a register or a memory location
    char field_0[4];
    tagSYMBOL *symbol;                              // +4
    unsigned char storage;                          // +8
    unsigned char flags_9;
    unsigned char flags_a;
    char field_b;
    tagSYM *base;                                   // +0xc
    char field_10[8];
    Tuple *def;                                     // +0x18
    char field_1c[4];
    unsigned number;                                // +0x20
    int size;                                       // +0x24
    int offset;                                     // +0x28
    char field_2c[0x38];
};

#pragma pack(push, 4)
class Tuple {
public:
    Tuple *next;                                    // +4, after the vtable
    unsigned long opcode;                           // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    unsigned field_14;                              // +0x14, SSA flags
    Tuple *def;                                     // +0x18
    int field_1c;                                   // +0x1c
    unsigned line;                                  // +0x20
    union { tagSYM *sym; tagBV *regs; };            // +0x24
    union { tagSYM *reg; __int64 value; struct { int low, extra; }; };  // +0x28
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    Tuple() {}
    virtual void unknown_0();
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *with);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *reg);
    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
    void set_ssa_DefNo(unsigned value);
};
#pragma pack(pop)

// The conversion: g_103fa0c8[source base type]->map[destination base type].
enum LoCvtOp {
    LO_CVT_0, LO_CVT_1, LO_CVT_2, LO_CVT_3, LO_CVT_4, LO_CVT_5, LO_CVT_6, LO_CVT_7,
    LO_CVT_8, LO_CVT_9, LO_CVT_A, LO_CVT_B, LO_CVT_C, LO_CVT_D, LO_CVT_E, LO_CVT_F,
};

template <class T> class BaseTypeMap {
public:
    T map[7];
    T operator[](unsigned base) const { return map[base]; }
};

extern BaseTypeMap<const BaseTypeMap<LoCvtOp> *> g_103fa0c8;
extern TupleType g_103fa108, g_103fa10c, g_103fa114, g_103fa118, g_103fa11c, g_103fa124, g_103fa128, g_103fa12c;
extern unsigned long g_103f9d10[];
extern const char g_1003ac88[];

Tuple *WvmMakeInstr(unsigned long opcode, TupleType type);
Tuple *WvmMakeUnary(unsigned long opcode, TupleType type, Tuple *src);
void assert(const char *file, int line);

static __forceinline int IsSymKind(Tuple *t) { int r = (1 << t->kind) & 6; __assume(t != 0); return r; }
static __forceinline int IsValueKind(Tuple *t) { int r = (1 << t->kind) & 0x60; __assume(t != 0); return r; }
static __forceinline int Flag15(tagSYMBOL *s) { int r = (s->field_3b >> 15) & 1; __assume(s != 0); return r; }
static __forceinline int Flag10(tagSYMBOL *s) { int r = (s->field_3b >> 10) & 1; __assume(s != 0); return r; }
static __forceinline int IsCallKind(Tuple *t) { int r = (1 << t->kind) & 0x1e; __assume(t != 0); return r; }

static __forceinline void WvmMakeMask(const TupleType &type)
{
    Tuple *mask = Tuple::MakeIntConst(g_103fa10c, TupleType::EquivType(type, g_103fa114) ? 0xffff : 0xff);
    WvmMakeUnary(0x5f2, g_103fa10c, mask);
    WvmMakeInstr(0x665, g_103fa10c);
}

// @ 0x101b0520 open 90% regalloc: every case is there; forced _toValue$1 into edi (and s601 into edx), what is left is the frame (0x1c, ours 0x20: the original's spilled fromBase and the copy of from share slots with the call temporaries, cjoin refuses that here), the 0xfff test of LO_CVT_F done in 16 bits (`and ax, di`), a load of g_103fa118 before the test of al, and the block order
void WvmLoConvert(Tuple *t, unsigned char force)
{
    Tuple *src = t->src;
    TupleType from = src->type;
    TupleType to = t->dst->type;
    // The address of to and from is taken below, which keeps them in memory; these copies can stay in registers.
    TupleType toValue = to;
    TupleType fromValue = from;

    if ((src->flags & 0x80) || (IsSymKind(src) && (src->sym->flags_a & 0x40)))
        WvmMakeInstr(0x642, g_103fa10c);
    else if (fromValue.bits == toValue.bits && (fromValue.bits & 0x1f000) != 0x5000 && !force)
        return;

    unsigned fromBase = fromValue.Base(), toBase = toValue.Base();
    LoCvtOp op = (*g_103fa0c8[fromBase])[toBase];
    switch (op) {
    case LO_CVT_0: {
        unsigned short toSize = toValue.Size(), fromSize = fromValue.Size();
        if (toSize > fromSize && toSize == 4 && !force)
            return;
        WvmMakeInstr(g_103f9d10[to.GetIndex()], toValue);
        break;
    }
    case LO_CVT_1:
    case LO_CVT_2: {
        unsigned short toSize = toValue.Size(), fromSize = fromValue.Size();
        if (toSize > fromSize && toSize == 4 && !force)
            return;
        _ReadWriteBarrier();                        // the original compares the sizes again
        if (toSize > fromSize) {
            if (TupleType::EquivType(to, g_103fa11c))
                WvmMakeInstr(0x647, g_103fa118);
            else
                WvmMakeInstr(0x646, g_103fa118);
        }
        if (TupleType::EquivType(from, g_103fa128) && toSize < fromSize) {
            if (TupleType::EquivType(TupleType(toValue.Size()), TupleType((unsigned short)4)))
                WvmMakeInstr(0x646, g_103fa118);
            else
                assert(g_1003ac88, 0x15ac);
        }
        if (toSize < 4 || force)
            WvmMakeInstr(g_103f9d10[to.GetIndex()], toValue);
        break;
    }
    case LO_CVT_3:
    case LO_CVT_7:
    case LO_CVT_B:
        if (fromValue.Size() < 4) {
            if (fromBase == 1)
                WvmMakeInstr(0x646, g_103fa10c);
            else
                WvmMakeMask(to);
        }
        if (fromBase == 2)
            WvmMakeInstr(0x663, g_103fa124);
        if (toValue.Size() == 4)
            WvmMakeInstr(0x648, g_103fa108);
        else
            WvmMakeInstr(0x649, g_103fa108);
        break;

    case LO_CVT_4:
    case LO_CVT_5:
    case LO_CVT_6:
    case LO_CVT_8:
    case LO_CVT_9:
    case LO_CVT_A: {
        unsigned short toSize = toValue.Size(), fromSize = fromValue.Size();
        if (toSize > fromSize && toSize == 4 && !force)
            return;
        if (toSize == fromSize && (toSize >= 4 || fromBase == toBase) && !force)
            return;
        unsigned long opcode = fromBase == 2 && toSize == 8 ? 0x64d : g_103f9d10[to.GetIndex()];
        WvmMakeInstr(opcode, toValue);
        break;
    }
    case LO_CVT_C:
    case LO_CVT_D:
    case LO_CVT_E: {
        if (fromValue.Size() == 4)
            WvmMakeInstr(0x649, g_103fa124);
        unsigned short toSize = toValue.Size();
        if (toSize <= 4) {
            unsigned long opcode = toBase == 2 ? 0x64c : 0x646;
            WvmMakeInstr(opcode, toValue);
            if (toSize < 4) {
                if (toBase == 1) {
                    opcode = TupleType::EquivType(to, g_103fa12c) ? 0x645 : 0x644;
                    WvmMakeInstr(opcode, g_103fa10c);
                } else {
                    WvmMakeMask(to);
                }
            }
        } else if (op == LO_CVT_D) {
            WvmMakeInstr(0x64d, g_103fa11c);
        } else {
            WvmMakeInstr(0x647, g_103fa128);
        }
        break;
    }
    case LO_CVT_F: {
        unsigned long opcode = toValue.Size() == 8 ? 0x649 : 0x648;
        WvmMakeInstr(opcode, toValue);
        break;
    }
    default:
        __assume(0);
    }
}

int LurIsIvInstr(Tuple *t, SR_Action action);
Tuple *LurTryStrengthReduceVar(tagLOOP *loop, Tuple *t, TupleType type, SR_Action action);
void SduRemoveTree(Tuple *t);
void LurInsertTreeForSrc(Tuple *t, Tuple *src);
unsigned long MapOpcode(unsigned long op);

#pragma pack(push, 4)
struct SetNode {
    unsigned index;
    unsigned __int64 bits;                          // +4
    SetNode *next;                                  // +0xc
};
struct tagBV {
    SetNode *first;
    signed char pool;                               // +4
};
struct FreeTuple { void *vtable; FreeTuple *next; };
struct GlobalState { char field_0[0xe8]; unsigned char flags_e8; };
struct ThreadState {                                // the block's variables from offset 8 on
    char field_8[0x448];
    SetNode *freeNodes[0x2f];                       // +0x450, by memory pool
    SetNode *lastNodes[0x30];                       // +0x50c
    tagBV *freeSets;                                // +0x5cc
    char field_5d0[0x1cc];
    FreeTuple *freeTuples;                          // +0x79c, of 0x28 bytes
    char field_7a0[0xd52c];
    GlobalState *field_dccc;
    char field_dcd0[0x30];
    int field_dd00;
    char field_dd04[0x36f0];
    tagSYM *registers;                              // +0x113f4
    char field_113f8[0xe4];
    unsigned ssaNumber;                             // +0x114dc
};
#pragma pack(pop)
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) tagBV *tls_5cc;
extern const unsigned long RegAttrib[];


// The volatile reads stand for accessors that c2 did not merge: the original loads these members again at each use.
static __forceinline Tuple *NextOf(Tuple *t) { return *(Tuple *volatile *)&t->next; }
static __forceinline unsigned char KindOf(Tuple *t) { return *(unsigned char volatile *)&t->kind; }
static __forceinline Tuple *DefOf(Tuple *t) { return *(Tuple *volatile *)&t->def; }
static __forceinline int IsSymKindOf(Tuple *t) { int r = (1 << KindOf(t)) & 6; __assume(t != 0); return r; }
static __forceinline int IsValueKindOf(Tuple *t) { int r = (1 << KindOf(t)) & 0x60; __assume(t != 0); return r; }

// A register that the machine reserves.
static __forceinline bool IsFixedReg(Tuple *t)
{
    return KindOf(t) == 1 && t->reg && t->reg->storage == 1 && (RegAttrib[t->reg->number] & 4);
}

static __forceinline ThreadState &State() { ThreadState *state = &tls_8; __assume(state != 0); return *state; }

// @ 0x1019c280 open 89% regalloc: every block is there; copyprop off at the constant 8 (site L86#1 when it is a variable) gives the idiv; the original stores the action in a slot and keeps 1 in ebx and 8 in ecx, and shares its slots (frame 0x1c, ours 0x2c); fit with 700 builds did not settle the registers; the block order differs too
void LurTryReplaceShiftByRotate(tagLOOP *loop, Tuple *t)
{
    Tuple *count = t->src;
    if (count->kind != 7 || count->low != 1 || count->extra != 0)
        return;
    if (!IsSymKindOf(NextOf(count)) && !IsValueKindOf(NextOf(count)))
        return;
    if (IsFixedReg(NextOf(count)) || !NextOf(count)->def)
        return;

    int size = t->type.Size();
    Tuple *reduced = 0;
    Tuple *iv = NextOf(count)->def->def;
    TupleType type(TBT_INT, size, TFA_DEFAULT);
    SR_Action action = SR_ACTION_4;
    if (size == 4) {
        if (LurIsIvInstr(iv, SR_ACTION_3))
            reduced = LurTryStrengthReduceVar(loop, iv, type, SR_ACTION_3);
    } else if (size == 8) {
        if (LurIsIvInstr(iv, action))
            reduced = LurTryStrengthReduceVar(loop, iv, type, action);
    }

    if (!reduced) {
        Tuple *def = NextOf(t->src)->def->def;
        while (def->opcode == 0x510) {
            if (((unsigned short)NextOf(t->src)->type.bits ^ (unsigned short)def->type.bits) & 0xfff)
                return;
            def = def->src;
            if (!IsSymKind(def) && !IsValueKind(def))
                return;
            if (def->kind == 1 && def->reg && def->reg->storage == 1 && (RegAttrib[def->reg->number] & 4))
                return;
            if (!DefOf(def))
                return;
            def = DefOf(def)->def;
        }
        int bits;
        Tuple *amount;
        __int64 value;
        unsigned char kind;
        switch (def->opcode) {
        case 0x531:                                 // and with a mask
            def = def->src;
            kind = KindOf(NextOf(def));
            if (kind != 7)
                return;
            amount = NextOf(def);
            value = amount->value;
            if (value & 0xffffffff00000000)
                return;
            if (amount->low == 0x1f)
                action = SR_ACTION_3;
            else if (amount->low == 7)
                action = SR_ACTION_1;
            else if (amount->low == 0xf)
                action = SR_ACTION_2;
            else if (amount->low != 0x3f)
                return;
            bits = amount->low + 1;
            break;
        case 0x535:                                 // remainder
            if ((def->type.bits & 0x1f000) == 0x1000)
                return;
            def = def->src;
            kind = KindOf(NextOf(def));
            if (kind != 7)
                return;
            amount = NextOf(def);
            value = amount->value;
            if (value & 0xffffffff00000000)
                return;
            if (amount->low == 8)
                action = SR_ACTION_1;
            else if (amount->low == 0x10)
                action = SR_ACTION_2;
            else if (amount->low == 0x20)
                action = SR_ACTION_3;
            else if (amount->low != 0x40)
                return;
            bits = NextOf(def)->low;
            break;
        default:
            return;
        }
        int bytes = bits / 8;
        if (bytes > size)
            return;
        if (!IsSymKindOf(def) && !IsValueKindOf(def))
            return;
        if (IsFixedReg(def) || !DefOf(def))
            return;
        Tuple *inner = DefOf(def)->def;
        TupleType innerType(TBT_INT, bytes, TFA_DEFAULT);
        if (!LurIsIvInstr(inner, action))
            return;
        reduced = LurTryStrengthReduceVar(loop, inner, innerType, action);
        if (!reduced)
            return;
    }

    if (!TupleType::EquivType(reduced->type, t->type)) {
        Tuple *convert = Tuple::MakeTmpUnary(0x514, t->type, reduced, 0, 0);
        convert->extra = t->extra;
        convert->src->def = reduced;
        convert->src->field_14 &= ~3;
        convert->dst->set_ssa_DefNo(++State().ssaNumber);
        convert->dst->field_14 = (convert->dst->field_14 & ~1) | 2;
        convert->dst->def = convert;
        reduced = convert->dst;
    }

    if (IsSymKind(t->dst) && t->dst->sym->def) {
        Tuple *leaf;
        Tuple *use = Tuple::FindUse(t, &leaf);
        TupleType leafType = leaf->type;
        Tuple *with = Tuple::ReplaceSrc(use, leaf, reduced);
        if (!leafType.IsCompatibleWith(with->type))
            with = Tuple::ChangeLeafType(with, leafType);
        with->def = reduced;
        with->field_14 &= ~3;
        SduRemoveTree(t);
        LurInsertTreeForSrc(use, with);
    } else {
        Tuple::RemoveSrc(t, t->src);
        Tuple *leaf = t->src;
        t->opcode = MapOpcode(0x510);
        if (IsSymKind(leaf) && leaf->sym->def)
            SduRemoveTree(leaf->sym->def);
        TupleType leafType = t->type;
        Tuple *with = Tuple::ReplaceSrc(t, leaf, reduced);
        if (!leafType.IsCompatibleWith(with->type)) {
            Tuple::ChangeLeafType(with, leafType);
            t->opcode = MapOpcode(0x514);
        }
        t->src->def = reduced;
        t->src->field_14 &= ~3;
        LurInsertTreeForSrc(t, t->src);
    }
}

char *getmem(unsigned pool, unsigned size);
unsigned char SbvTestBit(tagBV *set, unsigned long bit);
void SbvFree(tagBV *set);
extern const unsigned __int64 BIT_masks[];
extern TupleType g_103fa7e4;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template <class T, class P> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

static __forceinline tagBV *NewSet()
{
    tagBV *set = tls_5cc;                           // tls_8.freeSets
    if (set) {
        tls_8.freeSets = (tagBV *)set->first;
        set->first = 0;
    } else {
        set = (tagBV *)getmem(1, 8);
    }
    set->pool = 1;
    return set;
}

static __forceinline SetNode *NewNode(int pool)
{
    SetNode *node = tls_8.freeNodes[pool];
    if (node) {
        tls_8.freeNodes[pool] = node->next;
    } else {
        node = (SetNode *)getmem(pool, 0xa0);
        SetNode *last = node + 9;
        SetNode *n = node + 1;
        tls_8.freeNodes[pool] = n;
        for (; n < last; n = n->next)
            n->next = n + 1;
        tls_8.lastNodes[pool] = last;
        last->next = 0;
    }
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline void SetBit(tagBV *set, unsigned long bit)
{
    unsigned index = bit & ~0x3f;
    SetNode **link = &set->first;
    SetNode *node;
    for (node = *link; node; node = *link) {
        if (node->index >= index)
            break;
        link = &node->next;
    }
    if (!node || node->index != index) {
        node = NewNode(set->pool);
        node->index = index;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 0x3f];
}

static __forceinline bool TestBit(tagBV *set, unsigned long bit)
{
    unsigned index = bit & ~0x3f;
    for (SetNode *node = set->first; node; node = node->next)
        if (node->index >= index)
            return node->index == index && (node->bits & BIT_masks[bit & 0x3f]) != 0;
    return false;
}

static __forceinline bool HasEbp(tagBV *set)               // TestBit(set, 0x70)
{
    for (SetNode *node = set->first; node; node = node->next)
        if (node->index >= 0x40)
            return node->index == 0x40 && (node->bits & (1i64 << 0x30)) != 0;
    return false;
}

static __forceinline int OffsetOf(tagSYM *s) { int offset = s->offset; __assume(s != 0); return offset; }

// Whether the instruction writes a part of the register.
static __forceinline bool Defines(Tuple *t, tagSYM *reg)
{
    tagSYM *base = reg->base;
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (dst->kind == 1) {
            tagSYM *r = dst->reg;
            if (r && r->base == base
                    && (r == reg || (OffsetOf(r) < reg->size + reg->offset && reg->offset < r->size + OffsetOf(r))))
                return true;
        } else if (dst->kind == 0xa) {
            if (SbvTestBit(dst->regs, reg->number))
                return true;
        }
    }
    return false;
}

class RegSetTuple : public Tuple {
public:
    __forceinline RegSetTuple() { field_e |= 1; kind = 0xa; }
    virtual void unknown_0();
    static __forceinline void *operator new(unsigned size)
    {
        FreeTuple *p = tls_8.freeTuples;
        if (p) {
            tls_8.freeTuples = p->next;
            memset(p, 0, 0x28);
        } else {
            p = (FreeTuple *)getmem(0, 0x28);
        }
        return p;
    }
};

// The registers that the called function is known to change, if it is known.
static __forceinline tagBV *KilledRegs(Tuple *callee)
{
    tagSYMBOL *symbol;
    if (callee->kind == 4) {
        symbol = (tagSYMBOL *)callee->sym;
        if (!symbol || symbol->kind != 4 || !Flag15(symbol))
            return 0;
    } else {
        if (!IsCallKind(callee))
            return 0;
        symbol = callee->sym->base->symbol;
        if (!symbol || !Flag10(symbol))
            return 0;
    }
    if (!CGnodes)
        return 0;
    CallInfo *info = symbol->info;
    if (tls_8.field_dd00 || !BottomUpInformation::IsReadDeterministic(info->symbol) || !info->field_60
            || (tls_8.field_dccc->flags_e8 & 0x20))
        return 0;
    return symbol->info->bottomUp.get_ipKilledRegsBv();
}

// @ 0x100be5f0 open 82% regalloc: every block is there; needs speed on; the register numbers, sets and loop counters sit in other registers and slots (frame 0x24, ours 0x1c); fit with 1200 builds did not settle them, and neither volatile offsets nor other operand orders in the overlap test help; the block order differs too
void LoAddCallScratchRegs(Tuple *t)
{
    tagBV *scratch = NewSet();
    tagBV *killed = KilledRegs(t->src);

    for (unsigned i = 1; i <= 0x10; i++)
        if (!(RegAttrib[i] & 0xb) && (!killed || SbvTestBit(killed, i))
                && !Defines(t, &tls_8.registers[i]))
            SetBit(scratch, i);
    for (unsigned i = 0x70; i <= 0x7f; i++)
        if ((!killed || TestBit(killed, i)) && !Defines(t, &tls_8.registers[i]))
            SetBit(scratch, i);

    if (!HasEbp(scratch) && (!killed || SbvTestBit(killed, 0x70))
            && !Tuple::FindDstRegInterf(t, &tls_8.registers[0x80]))
        Tuple::AppendDst(t, Tuple::MakePhysReg(0x80, g_103fa7e4));

    if (scratch->first) {
        Tuple *set = new RegSetTuple;
        set->opcode = 0x50b;
        set->regs = scratch;
        Tuple::AppendDst(t, set);
    } else {
        SbvFree(scratch);
    }
}
