// build: ltcg
// Reverts a zero initialization: a memset intrinsic that zeroes a symbol's
// range becomes one assignment per element (reader.obj).
struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct s_realt {
    double value;
    short field_8;
    short precision;
};
extern s_realt Flzero;

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    tagBLOCK *block;                                // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    tagSYM *sym;                                    // 0x24
    union {
        __int64 value;                              // 0x28
        struct {
            int field_28;
            int field_2c;
        };
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[0x10];                            // 0x38
    unsigned short field_48;                        // 0x48
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeSymSimple(tagSYM *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
};

struct tagSYM {
    char field_0[0xc];                              // 0x00
    tagSYM *field_c;                                // 0x0c
    char field_10[8];                               // 0x10
    Tuple *value;                                   // 0x18
    char field_1c[0xc];                             // 0x1c
    int field_28;                                   // 0x28
};

tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

__forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    return mask ? mask : 0;
}

__forceinline int IsRegLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 0x18;
    return mask ? mask : 0;
}

__forceinline bool IsIntrin(Tuple *t, unsigned short number)
{
    unsigned short intrin = t->field_48;
    __assume(intrin < 0x1000);
    return intrin == number;
}

// The whole-program link knows Remove ignores its second argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Keeps the last operand's `next` from being reused after the test of it.
static __forceinline Tuple *Next(Tuple *t) { Tuple *n = t->next; __assume(t != 0); return n; }

// @ 0x101a6810 forced 0,1,2,3,25,26,4,5,6,7,8,9,10,11,12/13,14,15,16,17,18,19,20,21,22,23,24; reg _intrin$1 ecx; reg _src$1 ebx; reg _t$1 ebx; reg _base$1#1 edi; reg _arg$1 edx; reg t490 eax; reg t488 eax
Tuple *__fastcall RdrRevertZeroInit(Tuple *t, tagSYM *base, TupleType type, int offset, int end)
{
    int size = type.bits & 0xfff;
    Tuple *dst = t->dst;
    if (!IsSymLeaf(dst))
        return 0;
    if (!dst->sym->value)
        return 0;
    Tuple *use = Tuple::FindUse(t, 0);
    if (!use)
        return 0;
    if (use->opcode != 0x553)
        return 0;
    if (!IsIntrin(use, 0xad))
        return 0;
    Tuple *src = use->src;
    Tuple *arg = src->sym->value->src;
    if (!IsRegLeaf(arg))
        return 0;
    if (arg->sym->field_c != base)
        return 0;
    if (arg->sym->field_28 != offset)
        return 0;
    Tuple *val = Next(src)->sym->value->src;
    if (val->kind != 7 || val->value != 0)
        return 0;
    // Volatile, because the original loads src->next again here.
    Tuple *v3 = (*(Tuple *volatile *)&src->next)->next->sym->value;
    val = v3->src;
    if (val->kind != 7 || val->value != end - offset)
        return 0;

    Tuple *last;
    for (; offset < end; offset += size) {
        TupleType element = type;
        // The cast leaves the size in ecx before it is passed in edx, as in the original.
        int bytes = element.bits & 0xfff;
        __assume(bytes >= 0);
        tagSYM *equiv = SymMakeEquiv(base, element, (unsigned long)(unsigned short)bytes, offset);
        Tuple *zero;
        if ((1 << type.BaseType()) & 0x1e)
            zero = Tuple::MakeIntConst(type, 0);
        else
            zero = Tuple::MakeFloatConst(type, &Flzero);
        last = Tuple::MakeUnary(0x510, type, Tuple::MakeSymSimple(equiv), zero, Tuple::InsertBefore, t);
    }
    if (Next(use->src->next->next)) {
        Tuple::Remove(use->src->next->next->next->sym->value, 0);
        Tuple::Remove(use->src->next->next->sym->value, 0);
    } else
        Tuple::Remove(v3, 0);
    Tuple::Remove(use->src->next->sym->value, 0);
    Tuple::Remove(use->src->sym->value, 0);
    Tuple::Remove(use, 0);
    return last;
}
