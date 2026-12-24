// build: /Zc:wchar_t-
#include "accessors.h"

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

// Which leaves an unrolled copy of the body names the induction variable by, and their new names (lur.obj).
struct SymBase {
    unsigned char field_0[0x10];
    void *field_10;                 // 0x10
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char storage;          // 0x08
    unsigned char field_9;          // 0x09
    unsigned char field_a;          // 0x0a
    unsigned char field_b;
    SymBase *base;                  // 0x0c
    unsigned char field_10[0x28 - 0x10];
    int offset;                     // 0x28
    unsigned char field_2c[0x44 - 0x2c];
    unsigned char field_44;         // 0x44
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 2 a symbol, 5 and 6 memory through a base, 7 a constant
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *udLink;                  // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    union { __int64 ival; unsigned align; };    // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long offset;                    // 0x38
    unsigned char field_3c;         // 0x3c

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned align, unsigned char flag);
    static Tuple *ReplaceSrc(Tuple *instr, Tuple *old, Tuple *with);
    static void InsertBefore(Tuple *where, Tuple *t);
};

class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
__declspec(noreturn) void assert(const unsigned short *file, int line);
Tuple *LurGenBinary(unsigned long opcode, Tuple *dst, Tuple *a, Tuple *b, Tuple *where);
Tuple *LurInsertIntermediateIv(Tuple *instr, Tuple *iv, Tuple *src, __int64 delta);
int LurSymsEqual(tagSYM *a, tagSYM *b);

// The line number of t. The assumption makes c2 read it as an unsigned (movzx), as the original does.
static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(line <= 0xffff);
    return line;
}

CHECKED_READ(storage)

// Whether the symbol may live in a register.
static __forceinline int IsRegisterSymbol(tagSYM *sym)
{
    if (sym->base->field_10)
        return 0;
    if (Read_storage(sym) == 4 || Read_storage(sym) == 5 || Read_storage(sym) == 3 || Read_storage(sym) == 6)
        return !(sym->field_9 & 2) || !(sym->field_a & 0x80);
    return 0;
}

static __forceinline int IsRegisterLeaf(Tuple *t)
{
    if (NoCodeGenPass.value)
        return t->kind == 1 || (t->kind == 2 && (t->sym->field_44 & 4));
    return t->kind == 1 || (t->kind == 2 && IsRegisterSymbol(t->sym));
}

// The same test as above, for LurAdmissibleConstIvInc: the original reads the storage class again for every comparison.
static __forceinline int IsRegisterSymbolReread(tagSYM *sym)
{
    volatile unsigned char *storage = &sym->storage;
    if (sym->base->field_10)
        return 0;
    if (*storage == 4 || *storage == 5 || *storage == 3 || *storage == 6)
        return !(sym->field_9 & 2) || !(sym->field_a & 0x80);
    return 0;
}

static __forceinline int IsRegisterLeafReread(Tuple *t, unsigned char kind, int noCodeGen)
{
    if (noCodeGen) {
        if (kind == 1)
            return 1;
        if (kind == 2 && (t->sym->field_44 & 4))
            return 1;
        return 0;
    }
    if (kind == 1)
        return 1;
    if (kind == 2 && IsRegisterSymbolReread(t->sym))
        return 1;
    return 0;
}

// The assumption gives the kind a value of its own, as if it were read again.
static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}

// Whether the increment t adds a positive constant to a leaf with a known definition.
// @ 0x10089d70 forced 0,5,6,21,26,27,28,29,33,36,37,38,39,40,20,42,30,31,32,35,41,34,7,8,12,15,16,17,18,19~,9,13,14~/1,2,3,4,10,11,22,23,24,25; prio _noCodeGen$1 first; reg _noCodeGen$1 eax; recalc k2 on; recalc k0 on; recalc k1 on
int LurAdmissibleConstIvInc(Tuple *t)
{
    int noCodeGen = NoCodeGenPass.value;
    Tuple *a = t->src;
    Tuple *b = a->next;
    unsigned char kindB = b->kind;
    if ((IsRegisterLeafReread(b, KindOf(b), noCodeGen) || kindB == 2) && b->udLink && a->kind == 7 && a->ival >= 1)
        return 1;
    unsigned char kindA = a->kind;
    if ((IsRegisterLeafReread(a, KindOf(a), noCodeGen) || kindA == 2) && kindB == 7 && a->udLink && b->ival >= 1)
        return 1;
    return 0;
}

// Puts iv + n * stride in the place of every source of t that is iv; the last instruction made, or 0.
// @ 0x1008a9f0 forced 0,1,2,3,8,9,10,11,15,18,22,23,27,21,24,26,19,20,12,13,14,17~,16/4,5,6,7,25; frame align pad; reg t320 eax
Tuple *LurRenameInstr(Tuple *t, Tuple *iv, int n, __int64 stride)
{
    tagSYM *sym = iv->sym;
    Tuple *result = 0;
    Tuple *next;
    for (Tuple *s = t->src; s; s = next) {
        next = s->next;
        if (s->kind == 6 || s->kind == 5) {
            if (LurSymsEqual(s->src->sym, sym)) {
                if (result)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\lur.c", 0x271e);
                result = LurInsertIntermediateIv(t, iv, s, n * stride);
                break;
            }
        } else if (IsRegisterLeaf(s) || s->kind == 2) {
            if (s->sym->base == sym->base && s->sym->offset == sym->offset)
                result = LurInsertIntermediateIv(t, iv, s, n * stride);
        }
    }
    return result;
}

// Puts iv + delta, calculated before instr, in the place of its source src (or of the base of the memory src).
// @ 0x1008ab40 forced 0,1,2,4,6,7,8,9,11,12,13,15,10,3,14/5
Tuple *LurInsertIntermediateIv(Tuple *instr, Tuple *iv, Tuple *src, __int64 delta)
{
    TupleType type;
    if (src->kind == 6 || src->kind == 5)
        type.bits = src->src->type.bits;
    else
        type.bits = src->type.bits;
    if (!iv->type.IsCompatibleWith(type)) {
        Tuple *convert = Tuple::MakeTmpUnary(0x514, type, Tuple::Copy(iv, MEMPOOL_DEFAULT), Tuple::InsertBefore, instr);
        convert->line = LineOf(instr);
        iv = convert->dst;
        type = iv->type;
    }
    Tuple *sum;
    if (delta >= 0)
        sum = LurGenBinary(0x52c, 0, Tuple::Copy(iv, MEMPOOL_DEFAULT), Tuple::MakeIntConst(type, delta), instr);
    else
        sum = LurGenBinary(0x52d, 0, Tuple::Copy(iv, MEMPOOL_DEFAULT), Tuple::MakeIntConst(type, -delta), instr);
    sum->line = LineOf(instr);
    if (src->kind == 6 || src->kind == 5) {
        unsigned char flag = src->field_3c;
        long offset = src->offset;
        Tuple::ReplaceSrc(instr, src, Tuple::MakeIndir(0x4fe, src->type, 0, offset,
                                                       Tuple::Copy(sum->dst, MEMPOOL_DEFAULT), 0, src->align, flag));
    } else {
        Tuple::ReplaceSrc(instr, src, Tuple::Copy(sum->dst, MEMPOOL_DEFAULT));
    }
    return sum;
}
