// build: ltcg
// MSIL operators that become a call of an intrinsic, and the null and string literals.
#include <new>
#include <string.h>
#include "context.h"

enum tagMEMPOOL { MP_DEFAULT };
class Tuple;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    char field_0[0xa];
    unsigned char gcFlags;                            // +0xa
    char field_b[0xd];
    Tuple *definer;                                   // +0x18: the instruction that sets a temporary
};
class Tuple {
public:
    virtual ~Tuple() {}
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, flags_e, field_f;      // flags & 0x80: an object reference
    TupleType type;
    int field_14;
    Tuple *prev;                                      // +0x18: on the reader's stack, the entry below
    int field_1c;
    unsigned short line, field_22;
    tagSYM *sym;                                      // +0x24
    char field_28[8];
    Tuple *src, *dst;                                 // +0x30, +0x34

    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, InsertFn, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *,
                                   unsigned short, InsertFn, Tuple *);
    void set_isGcPtrRef(unsigned char);
};
class IntrinsicTuple : public Tuple {
public:
    char field_38[0x10];
    unsigned short intrinNum;
    char field_4a[6];
};

// What the functions here read in the thread's block, seen from the state that starts at +8 there.
#define THREAD_STATE (&tlsContext)

extern TupleType g_103fa184, g_103fa1a4;
char *getmem(unsigned, unsigned);
unsigned long MapOpcode(unsigned long);
Tuple *MSILUntangleExprs(Tuple *, Tuple *);

// The original was linked knowing that MakeIntrinsic does not read the opcode it is given, that set_isGcPtrRef leaves
// ecx alone, and which arguments differ between their callers. So these are here for the
// whole-program link: the body of MakeIntrinsic (0x100bb8e0, still open in tuple/intrinsic_makers.cpp, where registers and
// block order differ), the matched ones of set_isGcPtrRef and MSILLoweredUnary, and two other callers.
Tuple *Tuple::MakeIntrinsic(unsigned long, TupleType type, Tuple *dest, Tuple *a, Tuple *b,
                            Tuple *c, Tuple *d, unsigned short number, InsertFn insert, Tuple *where)
{
    void *storage = THREAD_STATE->freeTuples[0x50];
    if (storage) {
        THREAD_STATE->freeTuples[0x50] = THREAD_STATE->freeTuples[0x50]->next;
        memset(storage, 0, sizeof(IntrinsicTuple));
    } else {
        storage = getmem(0, sizeof(IntrinsicTuple));
    }
    IntrinsicTuple *t = new (storage) IntrinsicTuple;
    t->flags_e |= 1;
    t->kind = 0x12;
    t->flags |= 1;
    t->opcode = MapOpcode(0x553);
    t->type = type;
    t->intrinNum = number;
    if (dest)
        t->dst = UseLeaf(dest);
    if (a)
        t->src = UseLeaf(a);
    if (b)
        t->src->next = UseLeaf(b);
    if (c)
        t->src->next->next = UseLeaf(c);
    if (d)
        t->src->next->next->next = UseLeaf(d);
    AppendSrcInstrMemRefRegs(t);
    if (insert)
        insert(where, t);
    t->line = THREAD_STATE->line;
    return t;
}

__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (unsigned char)((flags & 0x7f) | (value << 7));
}

Tuple *MSILLoweredUnary(unsigned long opcode, Tuple *t, Tuple *where, int gc)
{
    Tuple *r = Tuple::MakeUnaryNoDst(opcode, t->type, t, Tuple::InsertBefore, where);
    r->set_isGcPtrRef((unsigned char)gc);
    return r;
}

// The call that LoMBAssign (0x10045f80) makes: all four sources, no destination.
Tuple *MakeBlockAssignment(TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *where)
{
    return Tuple::MakeIntrinsic(0x553, type, 0, a, b, c, d, 0xac, Tuple::InsertBefore, where);
}

// The real bodies of MdmGetTlsArrayBase (0x10252ff0, mdmisc/tlsbase.cpp) and of the builder it calls, which insert after.
Tuple *Tuple::MakeTmpIntrinsic(unsigned long, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                               Tuple *, unsigned short number, InsertFn insert, Tuple *where)
{
    Tuple *dest = MakeTmpReg(type);
    Tuple *instr = MakeIntrinsic(0x553, type, dest, a, b, c, 0, number, insert, where);
    dest->sym->definer = instr;
    return instr;
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;
extern TupleType g_103fa81c;

Tuple *MdmGetTlsArrayBase(Tuple **where)
{
    unsigned n = GenFiber.value ? 0xb9f : 0xb9e;
    *where = Tuple::MakeTmpIntrinsic(0x553, g_103fa81c, 0, 0, 0, 0, n, Tuple::InsertListAfter, *where);
    return (*where)->dst;
}

// @ 0x101fa090 exact
Tuple *MSILArglist(Tuple *stack, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg((TupleType &)THREAD_STATE->pointerType);
    Tuple *call = Tuple::MakeIntrinsic(0x553, (TupleType &)THREAD_STATE->pointerType, tmp, 0, 0, 0, 0, 0xba9,
                                       Tuple::InsertBefore, where);
    tmp->sym->definer = call;
    Tuple *result = Tuple::Copy(tmp, MP_DEFAULT);
    result->prev = stack;
    return result;
}

// @ 0x10200ac0 exact
Tuple *MSILSizeof(Tuple *stack, Tuple *cls, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(g_103fa1a4);
    Tuple *use = Tuple::MakeTmpUnary(0x50d, cls->type, cls, Tuple::InsertBefore, where);
    Tuple *call = Tuple::MakeIntrinsic(0x553, g_103fa1a4, tmp, use->dst, 0, 0, 0, 0x535,
                                       Tuple::InsertBefore, where);
    tmp->sym->definer = call;
    Tuple *result = Tuple::Copy(tmp, MP_DEFAULT);
    result->prev = stack;
    return result;
}

// Four of the operators below take an operand off the reader's stack. The original does it by moving the parameter
// on (`array = stack; stack = stack->prev;`): with a local for the entry below instead, c2 keeps ecx away from the
// first TupleType argument, and the registers after it change.

// @ 0x101feae0 exact
Tuple *MSILLoadLen(Tuple *stack, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(g_103fa1a4);
    Tuple *array = stack;
    stack = stack->prev;
    Tuple *use = Tuple::MakeTmpUnary(0x50d, array->type, array, Tuple::InsertBefore, where);
    Tuple *call = Tuple::MakeIntrinsic(0x553, g_103fa1a4, tmp, use->dst, 0, 0, 0, 0x17e,
                                       Tuple::InsertBefore, where);
    tmp->sym->definer = call;
    Tuple *result = Tuple::Copy(tmp, MP_DEFAULT);
    result->prev = stack;
    return result;
}

// @ 0x101feed0 forced frame align pad
Tuple *MSILLoadToken(Tuple *stack, Tuple *token, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg((TupleType &)THREAD_STATE->pointerType);
    Tuple *use = Tuple::MakeTmpUnary(0x50d, token->type, token, Tuple::InsertBefore, where);
    Tuple *call = Tuple::MakeIntrinsic(0x553, (TupleType &)THREAD_STATE->pointerType, tmp, use->dst, 0, 0, 0, 0x340,
                                       Tuple::InsertBefore, where);
    tmp->sym->definer = call;
    Tuple *result = Tuple::Copy(tmp, MP_DEFAULT);
    result->prev = stack;
    return result;
}

// @ 0x101ff020 forced frame align pad
Tuple *MSILLocAlloc(Tuple *stack, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg((TupleType &)THREAD_STATE->pointerType);
    Tuple *size = stack;
    stack = stack->prev;
    Tuple *use = Tuple::MakeTmpUnary(0x50d, size->type, size, Tuple::InsertBefore, where);
    Tuple *call = Tuple::MakeIntrinsic(0x553, (TupleType &)THREAD_STATE->pointerType, tmp, use->dst, 0, 0, 0, 0xd8,
                                       Tuple::InsertBefore, where);
    tmp->sym->definer = call;
    Tuple *result = Tuple::Copy(tmp, MP_DEFAULT);
    result->prev = stack;
    return result;
}

// @ 0x101fe2d0 forced frame align pad
Tuple *MSILInitObj(Tuple *stack, Tuple *cls, Tuple *where)
{
    Tuple *object = stack;
    stack = stack->prev;
    Tuple *objectUse = Tuple::MakeTmpUnary(0x50d, object->type, object, Tuple::InsertBefore, where);
    Tuple *clsUse = Tuple::MakeTmpUnary(0x50d, cls->type, cls, Tuple::InsertBefore, where);
    Tuple *clsTmp = clsUse->dst; // read before the thread's block is, which then has eax
    CContext *state = THREAD_STATE;
    Tuple *call = Tuple::MakeIntrinsic(0x553, ((TupleType &)(TupleType &)state->pointerType), 0, objectUse->dst, clsTmp, 0, 0, 0x21a,
                                       Tuple::InsertBefore, where);
    return MSILUntangleExprs(stack, call);
}

// @ 0x101fe530 forced frame align pad
Tuple *MSILIsInst(Tuple *stack, Tuple *cls, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(g_103fa184);
    Tuple *object = stack;
    stack = stack->prev;
    Tuple *objectUse = Tuple::MakeTmpUnary(0x50d, object->type, object, Tuple::InsertBefore, where);
    Tuple *clsUse = Tuple::MakeTmpUnary(0x50d, cls->type, cls, Tuple::InsertBefore, objectUse);
    Tuple *call = Tuple::MakeIntrinsic(0x553, g_103fa184, tmp, objectUse->dst, clsUse->dst, 0, 0, 0xba8,
                                       Tuple::InsertBefore, where);
    tmp->sym->definer = call;
    Tuple *result = Tuple::Copy(tmp, MP_DEFAULT);
    result->prev = stack;
    return result;
}

// @ 0x101feb60 exact
Tuple *MSILLoadNull(Tuple *stack)
{
    CContext *state = THREAD_STATE;
    Tuple *literal = Tuple::MakeIntConst(((TupleType &)(TupleType &)state->pointerType), 0);
    literal->set_isGcPtrRef(1);
    literal->prev = stack;
    return literal;
}

// @ 0x101fed80 forced frame align pad
Tuple *MSILLoadStr(Tuple *stack, Tuple *token, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg((TupleType &)THREAD_STATE->pointerType);
    Tuple *use = Tuple::MakeTmpUnary(0x50d, token->type, token, Tuple::InsertBefore, where);
    Tuple *call = Tuple::MakeIntrinsic(0x553, (TupleType &)THREAD_STATE->pointerType, tmp, use->dst, 0, 0, 0, 0x17a,
                                       Tuple::InsertBefore, where);
    tmp->sym->definer = call;
    tmp->set_isGcPtrRef(1);
    tmp->sym->gcFlags |= 0x40;
    Tuple *result = Tuple::Copy(tmp, MP_DEFAULT);
    result->prev = stack;
    return result;
}
