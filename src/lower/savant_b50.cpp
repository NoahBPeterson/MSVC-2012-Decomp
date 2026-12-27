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
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned Base() const { return (bits >> 12) & 0x1f; }
    // noalias: the whole-program build saw that these keep no address and touch no other memory
    __declspec(noalias) int GetIndex() const;
    static __declspec(noalias) bool __fastcall EquivType(const TupleType &, const TupleType &);
    __declspec(noalias) int IsCompatibleWith(TupleType other) const;
private:
    __declspec(noalias) void Init(TyBaseType base, unsigned short size, TyFEAlign align);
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
    static __declspec(noalias) Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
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

Tuple *WvmMakeInstr(unsigned long opcode, TupleType type);
Tuple *WvmMakeUnary(unsigned long opcode, TupleType type, Tuple *src);
__declspec(noreturn) void assert(const unsigned short *file, int line);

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

// @ 0x101b0520 forced 0,1,2,3,8,38,39,40,63,9,10,11,41/4,5,6,7,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62; frame align pad; reg _toValue$1 edi
void WvmLoConvert(Tuple *t, unsigned char force)
{
    Tuple *src = t->src;
    TupleType fromValue = src->type;
    TupleType toValue = t->dst->type;
    // The address of from and to is taken below, which keeps them in memory; the values can stay in registers.
    TupleType from = fromValue;
    TupleType to = toValue;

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
        unsigned short fromSize = fromValue.Size();
        if (toValue.Size() > fromSize && toValue.Size() == 4 && !force)
            return;
        if (toValue.Size() > fromSize) {
            bool wide = TupleType::EquivType(to, g_103fa11c);
            _ReadWriteBarrier();                    // no code; keeps the choice below from moving up to the call
            unsigned long opcode = 0x647;
            if (!wide)
                opcode = 0x646;
            WvmMakeInstr(opcode, g_103fa118);
        }
        if (TupleType::EquivType(from, g_103fa128) && toValue.Size() < fromSize) {
            if (TupleType::EquivType(TupleType(toValue.Size()), TupleType((unsigned short)4)))
                WvmMakeInstr(0x646, g_103fa118);
            else
                assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x15ac);
        }
        if (toValue.Size() < 4 || force)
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
        if (fromValue.Base() == 2)                  // the original computes the base again here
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
        unsigned short fromSize = fromValue.Size(), toSize = toValue.Size();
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
        unsigned long opcode;
        if (toValue.Size() == 8)
            opcode = 0x649;
        else
            opcode = 0x648;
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


// Accessors that c2 did not merge: the original loads these members again at each use. The barrier makes no code; a
// volatile read would keep the function's locals from sharing stack slots.
static __forceinline Tuple *NextOf(Tuple *t) { _ReadWriteBarrier(); return t->next; }
static __forceinline Tuple *DefOf(Tuple *t) { _ReadWriteBarrier(); return t->def; }
static __forceinline Tuple *DefOf(tagSYM *s) { _ReadWriteBarrier(); return s->def; }
static __forceinline unsigned char KindOf(Tuple *t)
{
    _ReadWriteBarrier();
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}
static __forceinline int IsSymKindOf(Tuple *t) { unsigned char kind = KindOf(t); int r = (1 << kind) & 6; __assume(t != 0); return r; }
static __forceinline int IsValueKindOf(Tuple *t) { unsigned char kind = KindOf(t); int r = (1 << kind) & 0x60; __assume(t != 0); return r; }

// The same test; the signed type only keeps c2 from sharing the shift with IsSymKind's: the original shifts again.
static __forceinline int IsValueKindAgain(Tuple *t)
{
    int r = (1 << (signed char)t->kind) & 0x60;
    __assume(t != 0);
    return r;
}

// A register that the machine reserves.
static __forceinline bool IsFixedReg(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->storage == 1 && (RegAttrib[t->reg->number] & 4);
}

static __forceinline ThreadState &State() { ThreadState *state = &tls_8; __assume(state != 0); return *state; }

// @ 0x1019c280 forced 0,79,1,2,3,5,9,10,13,14,15,16,64,66,67,68,70,71,78,11,12,17,18,19,29,30,31,6,7,65,43,44,45,46,53,54,55,57,61,62,63~,47,48,58,59,20,21,23,24,25,27,28/4,8,22,26,32,33,34,35,37,39,41,40,38,36,42,49,51,52,50,56,60,69,72,73,74,75,76,77; copyprop L71#2 off; copyprop L93#9 off; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; slot _use$1 -4; slot _leafType -12; slot _srcType -12; cse L13#2 off; prio _def$3 first; reg _low$1 ecx
void LurTryReplaceShiftByRotate(tagLOOP *loop, Tuple *t)
{
    Tuple *count = t->src;
    if (count->kind != 7 || count->low != 1 || count->extra != 0)
        return;
    if (!IsSymKindOf(NextOf(count)) && !IsValueKindOf(NextOf(count)))
        return;
    Tuple *index = NextOf(count);
    if (IsFixedReg(index) || !index->def)
        return;

    int size = t->type.Size();
    Tuple *reduced = 0;
    Tuple *iv = count->next->def->def;
    TupleType type(TBT_INT, size, TFA_DEFAULT);
    int bitsPerByte = 8;
    SR_Action action = SR_ACTION_4;
    if (size == 4) {
        if (LurIsIvInstr(iv, SR_ACTION_3))
            reduced = LurTryStrengthReduceVar(loop, iv, type, SR_ACTION_3);
    } else if (size == bitsPerByte) {
        if (LurIsIvInstr(iv, action))
            reduced = LurTryStrengthReduceVar(loop, iv, type, action);
    }

    if (!reduced) {
        Tuple *src = t->src;
        Tuple *def = NextOf(src)->def->def;
        while (def->opcode == 0x510) {
            if (((unsigned short)NextOf(src)->type.bits ^ (unsigned short)def->type.bits) & 0xfff)
                return;
            def = def->src;
            if (!IsSymKind(def) && !IsValueKindAgain(def))
                return;
            if (IsFixedReg(def))
                return;
            if (!def->def)
                return;
            _ReadWriteBarrier();
            Tuple *instr = def->def;
            _ReadWriteBarrier();
            src = t->src;
            def = instr->def;
        }
        int bytes;
        Tuple *amount;
        __int64 value;
        unsigned char kind;
        switch (def->opcode) {
        case 0x531:                                 // and with a mask
            def = def->src;
            kind = NextOf(def)->kind;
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
            else if (amount->low == 0x3f)
                action = SR_ACTION_4;
            else
                return;
            {
                int low = def->next->low;
                __assume(low != 0);                 // keeps low a value of its own: the original adds with a lea
                bytes = (low + 1) / bitsPerByte;
            }
            break;
        case 0x535:                                 // remainder
            if ((def->type.bits & 0x1f000) == 0x1000)
                return;
            def = def->src;
            kind = NextOf(def)->kind;
            if (kind != 7)
                return;
            amount = NextOf(def);
            value = amount->value;
            if (value & 0xffffffff00000000)
                return;
            if (amount->low == bitsPerByte)
                action = SR_ACTION_1;
            else if (amount->low == 0x10)
                action = SR_ACTION_2;
            else if (amount->low == 0x20)
                action = SR_ACTION_3;
            else if (amount->low != 0x40)
                return;
            bytes = NextOf(def)->low / bitsPerByte;
            break;
        default:
            return;
        }
        if (bytes > size)
            return;
        if (!IsSymKindOf(def) && !IsValueKindOf(def))
            return;
        _ReadWriteBarrier();
        if (IsFixedReg(def) || !def->def)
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
        TupleType leafValue = leaf->type;
        TupleType leafType = leafValue;
        Tuple *with = Tuple::ReplaceSrc(use, leaf, reduced);
        if (!leafType.IsCompatibleWith(with->type))
            with = Tuple::ChangeLeafType(with, leafValue);
        with->def = reduced;
        _ReadWriteBarrier();
        with->field_14 &= ~3;
        SduRemoveTree(t);
        LurInsertTreeForSrc(use, with);
    } else {
        Tuple::RemoveSrc(t, t->src);
        Tuple *leaf = t->src;
        t->opcode = MapOpcode(0x510);
        if (IsSymKind(leaf) && leaf->sym->def)
            SduRemoveTree(DefOf(leaf->sym));
        TupleType srcValue = t->type;
        TupleType srcType = srcValue;
        Tuple *with = Tuple::ReplaceSrc(t, leaf, reduced);
        if (!srcType.IsCompatibleWith(with->type)) {
            Tuple::ChangeLeafType(with, srcValue);
            t->opcode = MapOpcode(0x514);
        }
        t->src->def = reduced;
        t->src->field_14 &= ~3;
        LurInsertTreeForSrc(t, t->src);
    }
}
