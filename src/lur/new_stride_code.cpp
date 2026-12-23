// build: ltcg
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

// The strides of an unrolled loop (lur.obj): the code that adds n steps at once.
class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *prev;                    // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    unsigned field_24;
    __int64 ival;                   // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct tagLUR {
    unsigned char field_0[0x44];
    Tuple *step;                    // 0x44: the constant the induction variable grows by
    Tuple *iv;                      // 0x48
};

// A secondary induction variable of the loop.
struct tagSEC {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    unsigned field_8;
    unsigned field_c;               // 0x0c
    unsigned field_10;              // 0x10
    tagSEC *next;                   // 0x14
};

struct tagLOOP {
    unsigned char field_0[0x40];
    tagLUR *lur;                    // 0x40
    tagSEC *secondary;              // 0x44
};

// The line number of t. The assumption makes c2 read it as an unsigned (movzx), as the original does.
static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(line <= 0xffff);
    return line;
}

void LurRestoreIvStrides(tagLOOP *loop);

// The body src/lur/small.cpp matches: it leaves ecx alone, which the caller below relies on.
__declspec(noinline) int LurCanRenameSecondaryIV(tagSEC *sec)
{
    if (sec->field_c || sec->field_10)
        return 1;
    return 0;
}

// Adds n steps to the induction variable after `where`, and to every secondary one that may be renamed.
// @ 0x10173850 forced 0,4,5,1,2,3; swap 3; reg t320 ecx
Tuple *LurGenerateNewStrideCode(tagLOOP *loop, int n, Tuple *stride, Tuple *, Tuple *where)
{
    LurRestoreIvStrides(loop);
    Tuple *iv = loop->lur->iv;
    __int64 step = loop->lur->step->ival;
    Tuple *sum = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                      Tuple::MakeIntConst(iv->type, n * step), Tuple::InsertAfter, where);
    sum->line = LineOf(stride);
    Tuple *dst = sum->dst;
    Tuple *move = Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), dst, Tuple::InsertAfter, sum);
    move->line = LineOf(sum);
    for (tagSEC *sec = loop->secondary; sec; sec = sec->next) {
        if (LurCanRenameSecondaryIV(sec)) {
            iv = sec->iv;
            step = sec->step->ival;
            sum = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                       Tuple::MakeIntConst(iv->type, n * step), Tuple::InsertBefore,
                                       move->prev);
            sum->line = LineOf(move);
            dst = sum->dst;
            Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), dst, Tuple::InsertAfter, sum)->line =
                sum->line;
        }
    }
    return move;
}
