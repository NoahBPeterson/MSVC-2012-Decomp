// build: ltcg /Ob1
// MSIL operators that work on the reader's stack of operands: box, unbox, castclass, cpobj, newobj, conversions,
// arithmetic, and the change of an address into the operand it points to.
#include <new>

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum TyBaseType { TYBT_INT = 1, TYBT_UINT = 2, TYBT_FLOAT = 5, TYBT_STRUCT = 6, TYBT_BLOCK = 7, TYBT_GCREF = 0xc };
enum TyFEAlign { TYFEA_DEFAULT = 0 };
enum { SYM_TEMP = 3 };
enum { KIND_REG = 1, KIND_SYM = 2, KIND_DATA_ADDR = 3, KIND_INDIR = 6 };
struct tagCILMETASCOPE;
struct tagSYMBOL;
struct tagFUNC;
struct tagLABELOFFSETLIST;
struct tag_TARGETFIXUPLIST;
class Tuple;
typedef void (*InsertFn)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;                                    // bits 0..11: the size, bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned Base() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    // Whether the base type is this one, tested in place.
    bool Is(TyBaseType base) const { return (bits & 0x1f000) == (unsigned)base << 12; }
    // A value that is moved as a block of Size() bytes.
    __forceinline bool IsBlock() const { return Base() == TYBT_STRUCT || Base() == TYBT_BLOCK; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned type;                                    // bits 0..4: the base type
    unsigned Base() const
    {
        unsigned base = type & 0x1f;
        __assume(base <= 0x1f);                       // true of five bits; it keeps the callers' compares 32 bits wide
        return base;
    }
};
#pragma pack(pop)
struct SymOwner {
    int field_0;
    tagSYMBOL *symbol;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;                               // 3: a temporary of the reader
    char field_9;
    unsigned char gcFlags;
    unsigned char flags;
    SymOwner *owner;
    char field_10[8];
    Tuple *TakeDefiner() { Tuple *t = definer; definer = 0; return t; }
    Tuple *definer;                                   // the instruction that sets a temporary
};
class Tuple {
public:
    virtual ~Tuple() {}
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    union {
        Tuple *link;                                  // on the reader's stack, the entry below
        unsigned long token;                          // of a method operand
    };
    unsigned field_1c : 6;
    unsigned mustCopy : 1;                            // a conversion's result that the stack may not hold itself
    unsigned field_1c_7 : 1;
    unsigned isVolatile : 1;
    unsigned field_1c_9 : 23;
    int field_20;
    tagSYM *sym;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *ChangeToSym(Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, InsertFn, Tuple *);
    static void Free(Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeQuestion(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned char, InsertFn, Tuple *);
    static void SetKind(Tuple *, unsigned char);
    static void ChangeToExtract(Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, InsertFn, Tuple *);
    void set_isGcPtrRef(unsigned char);
};

class SymTuple : public Tuple {
public:
    SymTuple() { kind = KIND_SYM; }
};
class IndirTuple : public Tuple {
public:
    IndirTuple() { kind = KIND_INDIR; }
};
class IntConstTuple : public Tuple {
public:
    int Value() const { return field_28; }
};
class CallTuple : public Tuple {
public:
    char field_38[4];
    tagSYMBOL *callee;
    char field_40;
    unsigned char field_41;
};

// What the functions here read in the thread's block.
__declspec(thread) unsigned char tls_0[0xdcc0];
#define OBJECT_TYPE (*(TupleType *)(tls_0 + 0xdca0))  // the type of an object reference
// The same, seen from the state that starts at +8 there.
struct ModuleFlags {
    char field_0[0x398];
    unsigned char flags;                              // 2: comparisons stay expressions
};
struct ThreadState {
    char field_0[0x848];
    ModuleFlags *module;
    char field_84c[0xdc98 - 0x84c];
    TupleType objectType;
};
static __forceinline ThreadState *GetThreadState()
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);                             // keeps the add of 8 apart from the offset
    return state;
}
static __forceinline TupleType ObjectType() { return OBJECT_TYPE; }
extern TupleType g_103fa184, g_103fa1a4;
TupleType type_aryth(TupleType, TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYMBOL *WvmHashLookupToken(unsigned long);
Tuple *MSILCall(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *, int, int, int, tagFUNC *, int);
tagSYMBOL *funcnewlabel(tagFUNC *);
Tuple *MSILCopyStack(Tuple *);
Tuple *MSILHandleNonEmptyStack(Tuple *, unsigned, tag_TARGETFIXUPLIST **, Tuple *);
Tuple *MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned);
__declspec(noreturn) void assert(const unsigned short *, int);
Tuple *MSILUntangleExprs(Tuple *, Tuple *);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (unsigned char)((flags & 0x7f) | (value << 7));
}
// ChangeToExtract too leaves ecx alone. Its body is the matched one (0x1015a920, tuple/operands.cpp); of SetKind
// (0x10148220, bgi/change_to_address.cpp) these are the two kinds that it asks for.
__declspec(noinline) void Tuple::SetKind(Tuple *t, unsigned char kind)
{
    switch (kind) {
    case KIND_SYM: new (t) SymTuple; break;
    case KIND_INDIR: new (t) IndirTuple; break;
    }
}
__declspec(noinline) void Tuple::ChangeToExtract(Tuple *t)
{
    SetKind(t, t->kind == KIND_DATA_ADDR ? KIND_SYM : KIND_INDIR);
}
// MSILLoweredUnary (0x101ff4a0, helpers.cpp) passes a flag it was given, so the link keeps the argument.
void MarkResult(Tuple *t, int gc)
{
    t->set_isGcPtrRef((unsigned char)gc);
}

// @ 0x102012b0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg _object$1 esi; reg _type$1 edi; reg _second$1 esi; reg _below$1 ebx; reg t282 ecx; reg s29 ecx; reg s352 edx; reg t286 ecx
Tuple *MSILUnbox(Tuple *object, Tuple *type, Tuple *where)
{
    Tuple *result = Tuple::MakeTmpReg(OBJECT_TYPE);
    result->set_isGcPtrRef(1);
    result->sym->gcFlags |= 0x40;
    Tuple *below = object->link;
    Tuple *second = Tuple::MakeTmpUnary(0x50d, object->type, object, Tuple::InsertBefore, where);
    Tuple *first = Tuple::MakeTmpUnary(0x50d, type->type, type, Tuple::InsertBefore, second);
    result->sym->definer = Tuple::MakeIntrinsic(0x50d, OBJECT_TYPE, result, second->dst, first->dst, 0, 0, 0x21e,
                                                Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}

// @ 0x101fc0d0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg _object$1 esi; reg _type$1 edi; reg _second$1 esi; reg _below$1 ebx; reg t282 ecx; reg s29 ecx; reg s352 edx; reg t286 ecx
Tuple *MSILCast(Tuple *object, Tuple *type, Tuple *where)
{
    Tuple *result = Tuple::MakeTmpReg(OBJECT_TYPE);
    result->set_isGcPtrRef(1);
    result->sym->gcFlags |= 0x40;
    Tuple *below = object->link;
    Tuple *second = Tuple::MakeTmpUnary(0x50d, object->type, object, Tuple::InsertBefore, where);
    Tuple *first = Tuple::MakeTmpUnary(0x50d, type->type, type, Tuple::InsertBefore, second);
    result->sym->definer = Tuple::MakeIntrinsic(0x50d, OBJECT_TYPE, result, second->dst, first->dst, 0, 0, 0x17b,
                                                Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}

// @ 0x101fa2e0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg t355 ecx; reg s452 ecx; reg _value$1 esi; reg _cls$1 edx; reg _second$1 esi; reg s457 ecx
Tuple *MSILBox(Tuple *value, Tuple *cls, Tuple *where)
{
    Tuple *result = Tuple::MakeTmpReg(OBJECT_TYPE);
    result->set_isGcPtrRef(1);
    result->sym->gcFlags |= 0x40;
    Tuple *below = value->link;
    Tuple *second;
    if (!value->type.IsBlock())
        second = Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertBefore, where);
    else
        second = Tuple::MakeTmpMbUnary(0x524, value->type, value,
                                       Tuple::MakeIntConst(g_103fa184, value->type.Size()), Tuple::InsertBefore, where);
    Tuple *first = Tuple::MakeTmpUnary(0x50d, cls->type, cls, Tuple::InsertBefore, second);
    result->sym->definer = Tuple::MakeIntrinsic(0x50d, OBJECT_TYPE, result, second->dst, first->dst, 0, 0, 0x21d,
                                                Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}

// @ 0x101fc7a0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
Tuple *MSILCpObj(Tuple *source, Tuple *cls, Tuple *where)
{
    Tuple *target = source->link;
    Tuple *below = target->link;
    Tuple *first = Tuple::MakeTmpUnary(0x50d, target->type, target, Tuple::InsertBefore, where);
    Tuple *second = Tuple::MakeTmpUnary(0x50d, source->type, source, Tuple::InsertBefore, where);
    Tuple *third = Tuple::MakeTmpUnary(0x50d, cls->type, cls, Tuple::InsertBefore, where)->dst;
    Tuple *store = Tuple::MakeIntrinsic(0x50d, GetThreadState()->objectType, 0, first->dst, second->dst, third, 0,
                                        0x21c, Tuple::InsertBefore, where);
    return MSILUntangleExprs(below, store);
}

// @ 0x101fc640 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _valueType$1 ecx
Tuple *MSILConv(Tuple *top, TupleType type, Tuple *where, int checkOverflow, int isUnsigned, tagFUNC *)
{
    Tuple *below = top->link;
    Tuple *value = top;
    Tuple *last;
    if (isUnsigned) {
        TupleType valueType = value->type;
        if (!valueType.Is(TYBT_UINT)) {
            TupleType unsignedType(TYBT_UINT, valueType.Size(), TYFEA_DEFAULT);
            last = where->link;
            RdrAddCvts(&value, unsignedType, &last);
        }
    }
    Tuple *result;
    if (checkOverflow) {
        result = Tuple::Copy(Tuple::MakeTmpUnary(0x51d, type, value, Tuple::InsertBefore, where)->dst, MEMPOOL_DEFAULT);
    } else {
        // A signed value widened to an unsigned type becomes unsigned first.
        if (type.Is(TYBT_UINT) && value->type.Is(TYBT_INT) && type.Size() > value->type.Size()) {
            last = where->link;
            RdrAddCvts(&value, TupleType(TYBT_UINT, value->type.Size(), TYFEA_DEFAULT), &last);
        }
        last = where->link;
        RdrAddCvts(&value, type, &last);
        result = value;
        if (value->mustCopy)
            result = Tuple::Copy(value, MEMPOOL_DEFAULT);
    }
    result->link = below;
    return result;
}

// @ 0x101f9fa0 exact
Tuple *MSILAddrToIndir(Tuple *address, TupleType type, unsigned char *align, int *isVolatile, Tuple *where)
{
    Tuple *below = address->link;
    Tuple *target = address;
    if (address->kind == KIND_DATA_ADDR) {
        Tuple::ChangeToExtract(target);
        target->type = type;
        target->sym = SymMakeEquiv(target->sym, type, type.Size(), 0);
        if (target->sym->owner->symbol->Base() == TYBT_GCREF) {
            target->set_isGcPtrRef(1);
            target->sym->gcFlags |= 0x40;
        }
    } else {
        if (address->kind == KIND_INDIR)
            address = Tuple::MakeTmpUnary(0x510, GetThreadState()->objectType, address, Tuple::InsertBefore, where)->dst;
        target = Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, 0, *align);
    }
    target->isVolatile = *isVolatile;
    *align = 0xff;
    *isVolatile = 0;
    target->link = below;
    return target;
}

// The temporary's type goes through a parameter by value: the address of the thread's block then comes before the push.
static __forceinline Tuple *MakeTemp(TupleType type) { return Tuple::MakeTmpReg(type); }

// @ 0x101ff8f0 forced conv ?MSILCall@@YIPAVTuple@@PAUtagCILMETASCOPE@@PAV1@11HHHPAUtagFUNC@@H@Z dead=7
Tuple *MSILNewObj(tagCILMETASCOPE *scope, Tuple *args, Tuple *method, Tuple *where, tagFUNC *func)
{
    unsigned long token = method->token;
    Tuple *rest = MSILCall(scope, args, method, where, 0, 0, 1, func, 5);
    CallTuple *call = (CallTuple *)where->link;
    call->callee = WvmHashLookupToken(token);
    call->field_41 |= 8;
    if (call->dst) {
        Tuple::RemoveDst(call, call->dst);
        Tuple *unused = rest;
        rest = unused->link;
        Tuple::Free(unused);
    }
    Tuple *result = MakeTemp(OBJECT_TYPE);
    result->set_isGcPtrRef(1);
    result->sym->gcFlags |= 0x40;
    result->sym->definer = call;
    Tuple::AppendDst(call, result);
    call->type = ObjectType();
    Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
    copy->link = rest;
    return copy;
}

// @ 0x101fc4f0 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
Tuple *MSILCondBranch(Tuple *top, unsigned char condition, Tuple *target, Tuple *where, unsigned offset,
                      tagLABELOFFSETLIST *labels, tag_TARGETFIXUPLIST **fixups, int isUnsigned)
{
    Tuple *last;
    Tuple *right = top;
    TupleType rightType = right->type;
    Tuple *left = top->link;
    TupleType leftType = left->type;
    Tuple *below = left->link;
    if (below) {
        int distance = ((IntConstTuple *)target)->Value();
        if (distance < 0)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x939);
        below = MSILHandleNonEmptyStack(below, offset + distance, fixups, where);
    }
    TupleType type;
    type = type_aryth(leftType, rightType);
    if (isUnsigned && !type.Is(TYBT_FLOAT))
        type = TupleType(TYBT_UINT, type.Size(), TYFEA_DEFAULT);
    if (leftType.bits != type.bits) {
        last = where->link;
        RdrAddCvts(&left, type, &last);
    }
    if (rightType.bits != type.bits) {
        last = where->link;
        RdrAddCvts(&right, type, &last);
    }
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, type, left, right, Tuple::InsertBefore, where);
    int distance = ((IntConstTuple *)target)->Value();
    Tuple::Free(target);
    Tuple *label = MSILGetTargetLabel(labels, distance + offset);
    Tuple *branch = Tuple::MakeBranch(0x546, condition, label, compare->dst, compare, Tuple::InsertBefore, where);
    if (type.Is(TYBT_FLOAT) && !isUnsigned)
        branch->condition |= 0x20;
    return MSILCopyStack(below);
}

// Whether the operand is a register or a memory reference.
static __forceinline int HasSym(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & (1 << KIND_REG | 1 << KIND_SYM);
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101fc1d0 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@111EP6IX11@Z1@Z dead=0; reg _where$1#1 edi; reg s904 edx; reg t763 edx; frame align pad
Tuple *MSILCmp(Tuple *top, unsigned char condition, Tuple *where, int isUnsigned, tagFUNC *func)
{
    Tuple *last;
    Tuple *right = top;
    TupleType rightType = right->type;
    Tuple *left = top->link;
    TupleType leftType = left->type;
    Tuple *below = left->link;
    TupleType type;
    type = type_aryth(leftType, rightType);
    if (isUnsigned && !type.Is(TYBT_FLOAT))
        type = TupleType(TYBT_UINT, type.Size(), TYFEA_DEFAULT);
    if (leftType.bits != type.bits) {
        last = where->link;
        RdrAddCvts(&left, type, &last);
    }
    if (rightType.bits != type.bits) {
        last = where->link;
        RdrAddCvts(&right, type, &last);
    }
    if (below && !(GetThreadState()->module->flags & 2)) {
        // The branches below end the block, so what is on the stack goes into variables.
        last = 0;
        for (Tuple *t = below; t; t = t->link) {
            if (HasSym(t) && t->sym->definer || t->kind == KIND_INDIR && HasSym(t->src) && t->src->sym->definer) {
                Tuple *variable = Tuple::MakeTmpVar(t->type);
                Tuple::MakeUnary(0x510, t->type, variable, t, Tuple::InsertBefore, where);
                Tuple *copy = Tuple::Copy(variable, MEMPOOL_DEFAULT);
                copy->link = t->link;
                if (!last)
                    below = copy;
                else
                    last->link = copy;
                t = copy;
            }
            last = t;
        }
    }
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, type, left, right, Tuple::InsertBefore, where);
    Tuple *result;
    if (GetThreadState()->module->flags & 2) {
        result = Tuple::MakeTmpReg(g_103fa184);
        result->sym->definer = Tuple::MakeQuestion(0x54e, g_103fa184, result, compare->dst, Tuple::MakeIntConst(g_103fa184, 1),
                                                   Tuple::MakeIntConst(g_103fa184, 0), condition, Tuple::InsertBefore,
                                                   where);
    } else {
        Tuple *isTrue = Tuple::MakeLabel(funcnewlabel(func));
        Tuple::InsertBefore(where, isTrue);
        Tuple *end = Tuple::MakeLabel(funcnewlabel(func));
        Tuple::InsertBefore(where, end);
        Tuple *branch = Tuple::MakeBranch(0x546, condition, isTrue, compare->dst, compare, Tuple::InsertBefore, isTrue);
        if (type.Is(TYBT_FLOAT) && !isUnsigned)
            branch->condition |= 0x20;
        result = Tuple::MakeTmpVar(g_103fa184);
        Tuple::MakeUnary(0x510, g_103fa184, result, Tuple::MakeIntConst(g_103fa184, 0), Tuple::InsertBefore, isTrue);
        Tuple::MakeBranch(0x547, 0, end, 0, 0, Tuple::InsertBefore, isTrue);
        Tuple::MakeUnary(0x510, g_103fa184, result, Tuple::MakeIntConst(g_103fa184, 1), Tuple::InsertBefore, end);
    }
    Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}

// @ 0x10201380 exact
Tuple *MSILUntangleExprs(Tuple *top, Tuple *where)
{
    Tuple *below = where->link;
    Tuple *last = 0;
    for (Tuple *t = top; t; t = t->link) {
        if (HasSym(t) && t->sym->definer) {
            // An expression: it is cut off, and the instruction that computed it leaves its value in a variable.
            Tuple *definer = t->sym->TakeDefiner();
            if (t->kind == KIND_REG) {
                Tuple::ChangeToSym(t);
                Tuple::ChangeToSym(definer->dst);
            }
            t->sym->flags |= 4;
        } else if (t->kind == KIND_SYM && t->sym->kind != SYM_TEMP || t->kind == KIND_INDIR) {
            Tuple *variable = Tuple::MakeTmpVar(t->type);
            variable->sym->flags |= 4;
            if (!t->type.IsBlock()) {
                Tuple::MakeUnary(0x510, t->type, variable, t, Tuple::InsertAfter, below);
                if (t->flags & 0x80) {
                    variable->set_isGcPtrRef(1);
                    variable->sym->gcFlags |= 0x40;
                }
            } else {
                Tuple::MakeMbUnary(0x525, t->type, variable, t, Tuple::MakeIntConst(g_103fa184, t->type.Size()),
                                   Tuple::InsertAfter, below);
            }
            Tuple *copy = Tuple::Copy(variable, MEMPOOL_DEFAULT);
            copy->link = t->link;
            t = copy;
            if (!last)
                top = t;
            else
                last->link = t;
        }
        last = t;
    }
    return top;
}
