// lur.obj: LurSimplePreprocessDo - a do-loop dividing or remaining by a loop-invariant
// positive constant IV has its type retyped to unsigned.

struct tagBLOCK;
struct tagLOOP;
struct tagLUR;
class Tuple;

enum TyBaseType { TyInteger = 2 };
// Init does not read its alignment; the original leaves in that place the mask it has just used for the width.
enum TyFEAlign { TyFEAlignNone = 0xfff };

class TupleType {
    void Init(TyBaseType base, unsigned short width, TyFEAlign align);

public:
    union {
        unsigned bits;
        struct { unsigned short width : 12; };              // the original reads the width as 16 bits
        struct { unsigned : 12; unsigned base : 5; };
    };
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(TyBaseType base, unsigned short width) { Init(base, width, TyFEAlignNone); }
    __forceinline void SetType(TupleType t) { bits = (bits & 0xfffe0000) | (t.bits & 0x1ffff); }
};

#pragma pack(push, 1)
class Tuple {
public:
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    unsigned opcode;             // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    char field_e[2];        // 0x0e
    TupleType type;         // 0x10
    char field_14[0x14];    // 0x14
    __int64 ival;           // 0x28
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
};
struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    char field_4[0x18];     // 0x04
    Tuple *first;           // 0x1c
    Tuple *end;             // 0x20
};
struct tagLUR {
    char field_0[0x38];     // 0x00
    Tuple *init;            // 0x38
    char field_3c[4];       // 0x3c
    Tuple *limit;           // 0x40
    Tuple *step;            // 0x44
    Tuple *iv;              // 0x48
};
struct tagLOOP {
    char field_0[0x14];     // 0x00
    tagBLOCK *header;       // 0x14
    tagBLOCK *latch;        // 0x18
    char field_1c[0x24];    // 0x1c
    tagLUR *lur;            // 0x40
    char field_44[8];       // 0x44
    unsigned char flags_4c; // 0x4c
};
#pragma pack(pop)

static __forceinline Tuple *NextOf(Tuple *t)
{
    return *(Tuple *volatile *)&t->next;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind <= 0x1f);
    return kind;
}
static __forceinline int IsPositive(Tuple *t)
{
    if (KindOf(NextOf(t)) != 7)
        return 0;
    return NextOf(t)->ival > 0;
}

// The instruction and its operands get the type.
static __forceinline void Retype(Tuple *t, TupleType type)
{
    t->type.SetType(type);
    t->dst->type.SetType(type);
    t->src->type.SetType(type);
    t->src->next->type.SetType(type);
}

// @ 0x10086d00 forced 0,1,2,3,4,5,6,7,8,9,17,10,44,20,21,40,41,42,43,18,19,22,31,32,33,23,24,25,30,34,35,11,12,13,14,15,16~,26,27,28,29,39/36,37,38; frame align pad; reg lp ebx; prio lp first; reg iv#1 esi; reg k0#1 edi; reg b edi; reg t esi; reg lur edx; reg t594 ecx; reg t593 ecx; reg t584 ecx; reg t585 ecx
void __fastcall LurSimplePreprocessDo(tagLOOP *lp)
{
    tagLUR *lur = lp->lur;
    TupleType ty;
    Tuple *iv;
    tagBLOCK *b;
    Tuple *t;

    if (lur == 0)
        return;
    if (!(lp->flags_4c & 2))
        return;
    iv = lur->iv;
    if (iv->type.base != 1)
        return;
    if (!(lur->init->kind == 7 && lur->init->ival >= 0 && lur->step->ival > 0)) {
        if (lur->limit->kind != 7)
            return;
        if (lur->limit->ival < 0)
            return;
        if (lur->step->ival >= 0)
            return;
    }
    ty = TupleType(TyInteger, iv->type.width);
    for (b = lp->header; b != (tagBLOCK *)lp->latch->next; b = b->next) {
        for (t = b->first->next; t != b->end; t = t->next) {
            if ((t->flags & 1) == 0)
                continue;
            if (t->opcode < 0x534)
                continue;
            if (t->opcode <= 0x535) {
                if (t->type.base != 1)
                    continue;
                if (iv->type.width != t->type.width)
                    continue;
                if ((Tuple::CmpLeafs(t->src, iv) == 0 && IsPositive(t->src)) ||
                    (Tuple::CmpLeafs(t->src->next, iv) == 0 && t->src->kind == 7 && t->src->ival > 0))
                    Retype(t, ty);
            } else if (t->opcode == 0x537) {
                if (t->type.base != 1)
                    continue;
                if (iv->type.width != t->type.width)
                    continue;
                if (Tuple::CmpLeafs(t->src->next, iv) == 0 && t->src->kind == 7 && t->src->ival > 0)
                    Retype(t, ty);
            }
        }
    }
}
