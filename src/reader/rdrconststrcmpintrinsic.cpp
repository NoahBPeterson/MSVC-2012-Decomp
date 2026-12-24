// build: ltcg
// Folds strcmp calls with two string literals, and memcmp calls whose count is a constant. RdrArgIsStringLiteral has its real body so that the compiler sees that it keeps edx.
struct tagFUNC;
class Tuple;
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
#pragma pack(push, 1)
struct tagSTRDATA {
    char field_0[0xe];
    char *text;
};
struct initil {
    int field_0;
    tagSTRDATA *next;
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind, storage;
    char field_36[1];
    initil *init;
    char field_3b[0x2d];
    int elementSize;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[3];
    unsigned char flags_b;
    tagSYM *real;
    int field_10[2];
    Tuple *def;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    __int64 value;
    Tuple *src;
    Tuple *dst;
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
int RdrStrcmpValue(char *, char *, unsigned);
int RdrMemcmpValue(char *, char *, unsigned);
unsigned RdrArgStringLength(Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);
void SduRemoveTree(Tuple *);
__declspec(noinline) int RdrArgIsStringLiteral(Tuple *arg, unsigned width)
{
    if (arg->kind != 3 || !(arg->sym->flags_b & 0x80))
        return 0;
    tagSYMBOL *sym = arg->sym->symbol;
    if (!sym || sym->kind != 1)
        return 0;
    if (sym->storage != 0x25 && (sym->storage || (sym->flags & 0x480) != 0x480))
        return 0;
    if (!width)
        return 1;
    return sym->elementSize != 2 ? width == 1 : width == 2;
}
static __forceinline char *Text(Tuple *arg)
{
    return arg->sym->symbol->init->next->text;
}
// @ 0x101a9b50 forced 0,6,7,1/2,3,4,5; frame align pad
Tuple *RdrConstStrcmpIntrinsic(tagFUNC *, Tuple *call, unsigned width)
{
    TupleType type = call->type;
    Tuple *next = call->src->next;
    Tuple *left = call->src->sym->def->src;
    Tuple *right = next->sym->def->src;
    if (!RdrArgIsStringLiteral(left, width) || !RdrArgIsStringLiteral(right, width))
        return call;
    char *first = Text(left);
    char *second = Text(right);
    Tuple *value = Tuple::MakeIntConst(type, RdrStrcmpValue(first, second, width));
    Tuple *move = Tuple::MakeUnary(0x510, type, call->dst, value, Tuple::InsertListAfter, call);
    if (1 << call->dst->kind & 6 && call->dst->sym->def)
        move->dst->sym->def = move;
    SduRemoveTree(call);
    return move;
}

// Reads the whole count; its high half ends in a stack slot nobody reads, as in the original.
static __forceinline __int64 Value(Tuple *t) { __assume(t != 0); return t->value; }
// The mask is kept in a local and returned by value: that keeps the original's `and eax, 6`.
static __forceinline int IsKindSymbol(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsSymbolLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline void ClearDef(Tuple *leaf)
{
    if (IsSymbolLeaf(leaf) && leaf->sym->def) {
        if (leaf->sym->real->field_10[0] == 0)
            leaf->sym->def = 0;
        else
            SymSetSyDef(leaf->sym, 0);
    }
}
// Keeps the destination read again after the test of its kind.
static __forceinline Tuple *Dst(Tuple *t) { Tuple *d = t->dst; __assume(t != 0); return d; }
// Folds a memcmp whose count is constant: 0 for no bytes, else the comparison of two literals that are long enough.
// @ 0x101a9ad0 open 91% regalloc: counts entry=1000 L10=1000/0 L22#2=0/1000 fill gives the original's block order and cold piece; with frame align pad, speed off, recalc k0#1 off, arg1 last, arg2#1 edi, arg2#2 eax, arg3 edx, next edi, last edx and call->src ecx besides, what is left is the order of the first loads and the place of one instruction: the zero for the second ClearDef is loaded before the test of arg2's kind here and after it in the original (c2 folds that zero with the default costs, benefit 6 against 6; no spelling of ClearDef or of the zero changed it)
Tuple *RdrConstMemcmpIntrinsic(tagFUNC *, Tuple *call)
{
    TupleType type = call->type;
    Tuple *next = call->src->next;
    Tuple *arg1 = call->src->sym->def->src;
    Tuple *last = next->next;
    Tuple *arg2 = next->sym->def->src;
    Tuple *arg3 = last->sym->def->src;
    if (arg3->kind != 7)
        return call;
    if ((int)Value(arg3) == 0) {
        Tuple *zero = Tuple::MakeIntConst(type, 0);
        Tuple *res = Tuple::MakeUnary(0x510, type, call->dst, zero, Tuple::InsertListAfter, call);
        unsigned char kind = call->dst->kind;
        __assume(kind < 32);  // the kind is read before the 1 is loaded for the shift
        if (IsKindSymbol(kind) && Dst(call)->sym->def)
            res->dst->sym->def = res;
        ClearDef(arg1);
        ClearDef(arg2);
        SduRemoveTree(call);
        return res;
    }
    if (!RdrArgIsStringLiteral(arg1, 0) || !RdrArgIsStringLiteral(arg2, 0))
        return call;
    unsigned length1 = RdrArgStringLength(arg1);
    unsigned length2 = RdrArgStringLength(arg2);
    if (length1 < (unsigned)arg3->value || length2 < (unsigned)arg3->value)
        return call;
    char *first = Text(arg1);
    char *second = Text(arg2);
    Tuple *value = Tuple::MakeIntConst(type, RdrMemcmpValue(first, second, (unsigned)arg3->value));
    Tuple *res = Tuple::MakeUnary(0x510, type, call->dst, value, Tuple::InsertBefore, call);
    if (1 << call->dst->kind & 6 && call->dst->sym->def)
        res->dst->sym->def = res;
    SduRemoveTree(call);
    return res;
}
