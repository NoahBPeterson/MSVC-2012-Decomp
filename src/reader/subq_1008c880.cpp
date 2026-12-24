// build: ltcg
// RdrGetCondCode: turns the top expression into a condition code (compares it
// with 0 when it is not a compare already), reader.obj.
#pragma warning(disable: 4091)

class Tuple;

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // +0
    void *held;                                     // +4
    Tuple *top;                                     // +8
    int flags;                                      // +0xc
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                             // +8
    unsigned char pad_9[3];
    int field_c;
    int field_10;
    int field_14;
    int def;                                        // +0x18
};

struct s_realt { float value; };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    bool operator==(const TupleType &other) const { return bits == other.bits; }
    static bool EquivType(const TupleType &a, const TupleType &b) { return a.bits == b.bits; }
};

struct tagBLOCK;
class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    union { Tuple *prev; Tuple *ud_link; };          // +0x18
    union { tagBLOCK *block; unsigned operandFlags; }; // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { int field_24; tagSYM *sym; };            // +0x24
    union { int field_28; tagSYM *reg; };            // +0x28
    union { int field_2c; tagSYM *indirectSym; };    // +0x2c
    Tuple *field_30;                                // +0x30
    Tuple *dst;                                     // +0x34

    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void SetManagedInfoFromTuple(Tuple *, Tuple *);
};

struct ComparisonFlags {
    unsigned : 14;
    unsigned condition : 4;
};

extern TupleType g_103ea4cc, g_103ea4bc, g_103e7364;
extern s_realt Flzero;
struct ReaderState {
    char field_8[0xdd28];
    int fromInlining;                               // +0xdd30 of the thread's block
};
struct ThreadState {
    int field_0[2];
    ReaderState reader;                             // +8
};
__declspec(thread) ThreadState tls_0;

static __forceinline ReaderState *CurrentState()
{
    ReaderState *state = &tls_0.reader;
    __assume(state != 0);
    return state;
}

// These keep the mask in a local: the original has an `and` where a plain test gives `test`.
static __forceinline int IsLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 0xffe;
    return mask;
}
static __forceinline int IsSymLeaf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);                            // keeps the kind in cl, and this shift apart from the other
    int mask = (1 << kind) & 6;
    return mask;
}

static __forceinline unsigned char Same(const TupleType &a, const TupleType &b)
{
    int same = a.bits == b.bits;
    return (unsigned char)same;
}
static __forceinline unsigned char Condition(Tuple *t)
{
    unsigned char condition = ((ComparisonFlags *)&t->operandFlags)->condition;
    __assume(t != 0);
    return condition;
}

// The real body (0x100bd910): it keeps its second argument in edx, and the caller below goes on using it.
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}
// Invented: a second caller, so that the link does not fold the constant 0 into InsertListAfter.
void SpliceWithTail(Tuple *where, Tuple *list, Tuple *tail) { Tuple::InsertListAfter(where, list, tail); }

void warning(unsigned, int, ...);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);

// @ 0x1008c880 forced 0,1,7,8,15,16,17,18,19,20,25,21,23,24,2,3,4,5,6,9,13,14,22/10,11,12; prio _a$1 last; reg _ty$1 edx; reg t443 ecx
unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **pstk)
{
    if (((*pstk)->flags & 0x40) == 0) {
        Tuple *t = (*pstk)->top;
        if (IsLeaf(t)
            && !(IsSymLeaf(t) && t->sym->kind == 3)
            && t->kind != 6 && t->prev != 0)
            t = t->prev;
        if ((t->flags & 1) && t->opcode == 0x510
            && (t->dst->kind != 1 || t->dst->reg == 0 || t->dst->sym->kind != 3 || t->dst->sym->def == 0)
            && CurrentState()->fromInlining == 0)
            warning(4, 0x2c2);
    }
    Tuple *t = (*pstk)->top;
    if (t->flags & 1)
        t = t->dst;
    if (t != 0 && IsLeaf(t) && Same(t->type, g_103e7364))
        return Condition(t);

    Tuple *a = RdrTopStackDst(*pstk, 0, g_103ea4cc);
    TupleType ty = a->type;
    Tuple *zero;
    if (ty.BaseType() == 5)
        zero = Tuple::MakeFloatConst(ty, &Flzero);
    else {
        zero = Tuple::MakeIntConst(g_103ea4bc, 0);
        Tuple::SetManagedInfoFromTuple(zero, a);
    }
    tagTUPSTACK *s = *pstk;
    Tuple::InsertListAfter(s->top, a, 0);
    s->top = a;
    RdrTupStackPush(pstk, zero);
    RdrBinaryOp(pstk, 0x53d, 0);
    ((ComparisonFlags *)&(*pstk)->top->dst->operandFlags)->condition = 1;
    return 1;
}
