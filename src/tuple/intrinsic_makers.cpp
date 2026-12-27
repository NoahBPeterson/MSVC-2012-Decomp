// build: ltcg /Ob1 /EHs-c-
#include <new>
#include <string.h>
#include "context.h"

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple;
struct tagSYM {
    char field_0[0x18];
    Tuple *definer;
};
typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class Tuple {
public:
    virtual ~Tuple() {}
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, flags_e, field_f;
    TupleType type;
    char field_14[0xc];
    unsigned short line, field_22;
    tagSYM *sym;
    char field_28[8];
    Tuple *src, *dst;

    static void InsertBefore(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *MakeTmpReg(TupleType);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *,
                                   unsigned short, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsicNoDst(unsigned short, TupleType, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
};
class IntrinsicTuple : public Tuple {
public:
    char field_38[0x10];
    unsigned short intrinNum;
    char field_4a[6];
};
char *getmem(unsigned, unsigned);
unsigned long MapOpcode(unsigned long);

// Matched in makeintrinsic.cpp; the body is here without a marker because the other makers
// only match when the linked build sees it.
Tuple *Tuple::MakeIntrinsic(unsigned long, TupleType type, Tuple *dest, Tuple *a, Tuple *b,
                            Tuple *c, Tuple *d, unsigned short number, Insert insert, Tuple *where)
{
    void *storage = tlsContext.freeTuples[0x50];
    if (storage) {
        tlsContext.freeTuples[0x50] = tlsContext.freeTuples[0x50]->next;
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
    t->line = ((unsigned short &)tlsContext.line);
    return t;
}

// The temporary form uses at most three sources in this build.
// @ 0x10175340 forced frame align pad
Tuple *Tuple::MakeTmpIntrinsic(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                               Tuple *, unsigned short number, Insert insert, Tuple *where)
{
    Tuple *dest = MakeTmpReg(type);
    Tuple *instr = MakeIntrinsic(op, type, dest, a, b, c, 0, number, insert, where);
    dest->sym->definer = instr;
    return instr;
}

// Several overloads have only InsertBefore callers in the linked compiler.
// @ 0x10175640 exact
Tuple *Tuple::MakeIntrinsicNoDst(unsigned short n, TupleType type, Insert, Tuple *where)
{
    return MakeIntrinsic(0x553, type, 0, 0, 0, 0, 0, n, InsertBefore, where);
}

// @ 0x10176f10 forced frame align pad
Tuple *Tuple::MakeIntrinsic(unsigned short n, TupleType type, Tuple *dst, Insert, Tuple *where)
{
    return MakeIntrinsic(0x553, type, dst, 0, 0, 0, 0, n, InsertBefore, where);
}

// @ 0x101769b0 exact
Tuple *Tuple::MakeIntrinsic(unsigned short n, TupleType type, Tuple *dst, Tuple *a, Insert insert, Tuple *where)
{
    return MakeIntrinsic(0x553, type, dst, a, 0, 0, 0, n, insert, where);
}

// @ 0x10175e40 forced frame align pad
Tuple *Tuple::MakeIntrinsic(unsigned short n, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Insert insert, Tuple *where)
{
    return MakeIntrinsic(0x553, type, dst, a, b, 0, 0, n, insert, where);
}

// @ 0x10178ed0 exact
Tuple *Tuple::MakeIntrinsic(unsigned short n, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c, Insert, Tuple *where)
{
    return MakeIntrinsic(0x553, type, dst, a, b, c, 0, n, InsertBefore, where);
}

// @ 0x10176a90 exact
Tuple *Tuple::MakeTmpIntrinsic(unsigned short n, TupleType type, Insert, Tuple *where)
{
    return MakeTmpIntrinsic(0x553, type, 0, 0, 0, 0, n, InsertBefore, where);
}

// @ 0x10175310 forced frame align pad
Tuple *Tuple::MakeTmpIntrinsic(unsigned short n, TupleType type, Tuple *a, Insert, Tuple *where)
{
    return MakeTmpIntrinsic(0x553, type, a, 0, 0, 0, n, InsertBefore, where);
}

// @ 0x10175e70 exact
Tuple *Tuple::MakeTmpIntrinsic(unsigned short n, TupleType type, Tuple *a, Tuple *b, Insert, Tuple *where)
{
    return MakeTmpIntrinsic(0x553, type, a, b, 0, 0, n, InsertBefore, where);
}

// The three-source overload. It keeps c live in the general builder.
// @ 0x101e7800 forced frame align pad
Tuple *Tuple::MakeTmpIntrinsic(unsigned short n, TupleType type, Tuple *a, Tuple *b, Tuple *c, Insert, Tuple *where)
{
    return MakeTmpIntrinsic(0x553, type, a, b, c, 0, n, InsertBefore, where);
}

// Keep the other call shapes visible to the whole-program link. LoMBAssign
// (0x10045f80) supplies all four sources, and the TLS read inserts after.
Tuple *MakeBlockAssignmentIntrinsic(TupleType type, Tuple *dest, Tuple *a, Tuple *b, Tuple *c,
                                    Tuple *d, Tuple *where)
{
    return Tuple::MakeIntrinsic(0x553, type, dest, a, b, c, d, 0xac, Tuple::InsertBefore, where);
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
