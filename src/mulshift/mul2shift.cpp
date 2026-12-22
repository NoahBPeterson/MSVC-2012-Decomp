// Rewrites the multiplications and divisions by constants of a function as shifts and additions.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
#include "accessors.h"
void SymSetSyDef(tagSYM *, Tuple *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline tagSYM *SymOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->sym;
}
static __forceinline void SetDef(Tuple *leaf, Tuple *def)
{
    if (leaf->sym->owner->field_10)
        SymSetSyDef(SymOf(leaf), def);
    else
        SymOf(leaf)->def = def;
}
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

CHECKED_READ(line)
struct msnode;
struct tagGRAPH {
    struct FirstBlock { char field_0[0x1c]; Tuple *first; } *block;
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
    char field_c[0x3c];
    int firstLine;
};
extern __declspec(thread) msnode **tls_f600;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_dcbc;
msnode **MsInit();
int MsOpmul(Tuple *);
int MsIntConsiderDiv(Tuple *);
int MsIntDivide(Tuple *);
int MsIntDivideOptimization(Tuple *);
unsigned long MapOpcode(unsigned long);
tagSYM *SymMakeTmpVar(TupleType);
// @ 0x1004dc70 forced 0,1,2,3,4,5,25,26,6,7,8,9,10,11,15,16,21,24,22,23/12,13,14,17,19,18,20; reg t600 eax
void Mul2Shift(tagFUNC *func)
{
    tls_f600 = MsInit();
    Tuple *next;
    for (Tuple *t = func->graph->block->first; t; t = next) {
        tls_dcbc = Read_line(t);
        if (Read_line(t))
            tls_dcb0 = Read_line(t) + func->firstLine;
        next = t->next;
        if (!(t->flags & 1))
            continue;
        switch ((unsigned)t->opcode) {
        case 0x52e:
            MsOpmul(t);
            break;
        case 0x534:
        case 0x535:
            if (MsIntConsiderDiv(t))
                MsIntDivide(t);
            break;
        case 0x536:
            if (MsIntConsiderDiv(t) && MsIntDivideOptimization(t)) {
                Tuple *remainder = t->dst->next;
                Tuple::UnlinkDst(t, remainder);
                t->opcode = MapOpcode(0x534);
                Tuple *number = t->src;
                if (In(number->kind, 6) && number->sym->def) {
                    number = Tuple::MakeReg(0x4fb, t->type, SymMakeTmpVar(t->type), 0);
                    Tuple *copy = Tuple::MakeUnary(0x510, t->type, number, t->src, Tuple::InsertBefore, t);
                    if (*(int *)&t->src->block & 0x100)
                        Tuple::Volatilize(copy, 0);
                    Tuple::ReplaceSrc(t, t->src, number);
                }
                Tuple *quotient = t->dst;
                if (In(quotient->kind, 6) && quotient->sym->def) {
                    Tuple *reg = Tuple::MakeReg(0x4fb, t->type, SymMakeTmpVar(t->type), 0);
                    Tuple *copy = Tuple::MakeUnary(0x510, t->type, t->dst, reg, Tuple::InsertAfter, t);
                    Tuple::ReplaceDst(t, t->dst, reg);
                    SetDef(copy->dst, copy);
                    quotient = reg;
                }
                Tuple *product = Tuple::MakeTmpBinary(0x52e, t->type, quotient, t->src->next, Tuple::InsertAfter, t);
                Tuple::MakeBinary(0x52d, t->type, remainder, number, product->dst, Tuple::InsertAfter, product);
                next = t;
            }
            break;
        }
    }
}
