// Widen converts fed by a load: replicate the pure tree of the load's base, rebuild the
// converted value and hang the new tuples after it (vect_cg.obj).
#include <utility>

struct tagSYM;
struct tagBLOCK;
enum tagMEMPOOL { POOL_0 = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };          // 0x24
    union { int field_28; tagSYM *reg; tagBLOCK *start; };   // 0x28
    union { int field_2c; tagSYM *indirect; };           // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    typedef void (*Insert)(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *a, Insert insert, Tuple *where);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b,
                            unsigned alias, unsigned char scale);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
};
Tuple *__fastcall SduReplicatePureTree(tagSYM *sym, Tuple **first, Tuple **last);

// Give the tuples from `first` to `last` the field_14 of `from`.
static __forceinline void SetRange(Tuple *first, Tuple *last, Tuple *from)
{
    for (Tuple *p = first; p != last->next; p = p->next)
        p->field_14 = from->field_14;
}

// @ 0x10177450 forced 0,2,1,3; copyprop L9#1 off; spill unary; reg unary#2 edx; slot _t$1$19277 -16; slot ___$ReturnUdt$1$19278 -12
std::pair<Tuple *, Tuple *> __fastcall VECT_WidenConverts_FeedLd(Tuple *t, int n)
{
    Tuple *list, *out;
    Tuple *base = t->src->src;
    SduReplicatePureTree(base->sym, &list, &out);
    Tuple::InsertListAfter(t, list, 0);
    Tuple *tmp = out->dst;
    // A variable with an assertion on it: with the copy of the 8 kept, the original divides (idiv) instead of shifting.
    int width = 8;
    __assume(width > 0);
    Tuple *value = Tuple::MakeIntConst(tmp->type, n / width);
    Tuple *binary = Tuple::MakeTmpBinary(0x52c, tmp->type, tmp, value, Tuple::InsertAfter, out);
    Tuple *copy = Tuple::Copy(binary->dst, POOL_0);
    Tuple::ChangeLeafType(copy, base->type);
    Tuple *indir = Tuple::MakeIndir(0x4fe, t->src->type, 0, 0, copy, 0, t->src->field_28, 0xff);
    Tuple *unary = Tuple::MakeTmpUnary(0x512, t->type, indir, Tuple::InsertAfter, binary);
    SetRange(list, out, t);
    binary->field_14 = t->field_14;
    unary->field_14 = t->field_14;
    return std::pair<Tuple *, Tuple *>(t->dst, unary->dst);
}
