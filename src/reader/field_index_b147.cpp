// build: ltcg
// Adds a field offset or an array index to the address on top of the reader's stack.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYMBOL;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    explicit TupleType(unsigned value) : bits(value) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char : 7;
    unsigned char addressTaken : 1;                 // a guess: set when the symbol is used at offset 0
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char typeSig : 5;                      // which part of a type the constant stands for
    unsigned char : 3;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int field_20;
    tagSYM *sym;
    union { __int64 value; long offset; };
    Tuple *src;
    Tuple *dst;
    static void Free(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                   void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *list;
    Tuple *tail;
};
struct Constant {
    char field_0[0x18];
    __int64 value;
};
struct TypeInfo {
    char field_0[8];
    Constant *size;
    int field_c;
    TypeInfo *element;
};
struct tagNODE {
    char field_0[0xc];
    unsigned short flags;
    TypeInfo *info;
    char field_14[0x14];
    tagSYMBOL *sizeSymbol;
    char field_2c[8];
    tagNODE *child;
};
struct ReaderState {
    char field_0[0xdca0 - 8];
    TupleType pointerType;
    char field_dca4[0x123f4 - 0xdca4];
    int field_123ec;                                // counted from this struct, which starts 8 bytes in
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
    char field_123f8[0x123fc - 0x123f8];
};
__declspec(thread) ThreadState tls_0;
static __forceinline __int64 ValueOf(Constant *c)
{
    __int64 value = c->value;
    __assume(c != 0);
    return value;
}
extern const unsigned long SymAddressOpcode[];
extern TupleType g_103ea4b0, g_103ea4bc;
Tuple *RdrUnextract(tagTUPSTACK *, unsigned char *, unsigned char *);
void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);
void RdrSetUnionAccess(Tuple *);
void RdrTopStackMerge(tagTUPSTACK **, Tuple **, Tuple **, int);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
TupleType type_aryth(TupleType, TupleType);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

// The real body (0x100bd910): it keeps its second argument in edx, and RdrOpField goes on using it.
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

// Takes the entry below the top of the stack out and puts it on top.
static __forceinline tagTUPSTACK *SwapTop(tagTUPSTACK *top)
{
    tagTUPSTACK *below = top->next;
    top->next = below->next;
    below->next = top;
    return below;
}
static __forceinline int IsLeaf(Tuple *t)
{
    int mask = 1 << t->kind & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
// What the flag means is a guess: when it is set, no constant is marked as part of a type signature.
static __forceinline int NoTypeSigs()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state->field_123ec;
}

// Invented bodies, not the real ones (0x10148f10, 0x10176540), and an invented caller that keeps their arguments from
// being folded. As the real ones they do not keep the address of the caller's stack pointer. The link sees that, and
// leaves the pointer in a register over the calls that follow.
void Opaque(tagTUPSTACK *, Tuple **, Tuple **, unsigned long, int);
__declspec(noinline) void RdrBinaryOp(tagTUPSTACK **stack, unsigned long opcode, int flag)
{
    tagTUPSTACK *top = *stack;
    *stack = top->next;
    Opaque(top, 0, 0, opcode, flag);
}
__declspec(noinline) void RdrTopStackMerge(tagTUPSTACK **stack, Tuple **left, Tuple **right, int flag)
{
    tagTUPSTACK *top = *stack;
    *left = top->tail;
    *stack = top->next;
    *right = top->next->tail;
    Opaque(top, 0, 0, 0, flag);
}

void OtherCaller(tagTUPSTACK **stack, Tuple **left, Tuple **right, unsigned long opcode, int flag)
{
    RdrBinaryOp(stack, opcode, flag);
    RdrTopStackMerge(stack, left, right, flag);
}

// @ 0x100b86e0 forced 0,2,3,5,6,11,12,13,14,17,18,21,22,23,7,10,1,20,19,15,16,4/8,9; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@111GP6IX11@Z1@Z dead=0,5; frame align pad; prio _sym$1 first; prio _offset$1 first; prio _left$1 first; reg _sym$1 esi; reg _offset$1 edi; reg _left$1 ebx; reg _value$1 esi; reg _value$2 edx; prio t591 first; reg t591 esi; prio s677 first; reg s677 edi
void RdrOpField(tagTUPSTACK **stack, tagNODE *node)
{
    tagTUPSTACK *address = SwapTop(*stack);
    Tuple *t = address->tail;
    if (!IsLeaf(t))
        t = t->dst;
    if (t->type.BaseType() == 6 || t->type.BaseType() == 7) {
        unsigned char size, align;
        t = RdrUnextract(address, &align, &size);
    }
    Tuple *base, *field;
    tagTUPSTACK *below = address->next, *top = below;
    address->next = below->next;
    below->next = address;
    _ReadWriteBarrier();                            // the original links the entry before it reads the tail
    if (below->tail->opcode == 0x4f7) {
        if (t->kind == 3) {
            RdrTopStackMerge(&top, &base, &field, 0);
            tagSYM *sym = base->sym;
            Tuple::Free(base);
            long offset = field->offset;
            Tuple::Free(field);
            if (tls_0.state.field_123ec && offset == 0)
                sym->addressTaken = 1;
            sym = SymMakeEquiv(sym, TupleType(0x6000), 0, offset);
            Tuple *result = Tuple::MakeDataAddr(SymAddressOpcode[sym->kind], sym);
            result->type = tls_0.state.pointerType;
            Tuple::InsertListAfter(top->tail, result, 0);
            top->tail = result;
        } else {
            RdrBinaryOp(&top, 0x52c, 0);
            if (!NoTypeSigs()) {
                TypeInfo *info = node->child->info;
                Tuple *add = top->tail;
                if (info && add->opcode == 0x52c) {
                    __int64 value = ValueOf(info->size);
                    Tuple *leaf = add->src;
                    if (leaf->kind != 7 || leaf->value != value)
                        leaf = leaf->next;
                    leaf->typeSig = 0x1e;
                }
            }
        }
    } else {
        RdrTopStackMerge(&top, &base, &field, 0);
        Tuple *left = Tuple::MakeTmpUnary(0x50d, base->type, base, Tuple::InsertListAfter, top->tail);
        Tuple *right = Tuple::MakeTmpUnary(0x50d, field->type, field, Tuple::InsertListAfter, left);
        Tuple *sum = Tuple::MakeTmpIntrinsic(0x553, g_103ea4b0, left->dst, right->dst, 0, 0, 0xba5,
                                              Tuple::InsertListAfter, right);
        top->tail = sum;
    }
    if (node->flags & 0x4000)
        RdrSetUnionAccess(top->tail);
    *stack = top;
}

static __forceinline Tuple *FindPrevOpcode(Tuple *t, unsigned long opcode)
{
    for (t = t->prev; t; t = t->prev)
        if (t->opcode == opcode)
            return t;
    return 0;
}

// @ 0x10176030 forced 0,1,2,3,4,7,5,9,13,19,10,11,12,14,16,17,18,6,8/15; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@111GP6IX11@Z1@Z dead=0,5; frame align pad; reg _leaf$1 ecx; corder _top < _base
void RdrOpIndex(tagTUPSTACK **stack, tagNODE *node)
{
    Tuple *base, *index;
    tagTUPSTACK *top = *stack;
    if (!(top->next->tail->flags & 0x80)) {
        RdrBinaryOp(&top, 0x52c, 0);
        if (!NoTypeSigs()) {
            TypeInfo *element = node->child->info->element;
            bool isAdd = top->tail->opcode == 0x52c;
            __assume(isAdd == 0 || isAdd == 1);
            if (element && isAdd) {
                __int64 value = ValueOf(element->size);
                Tuple *leaf = FindPrevOpcode(top->tail, 0x52e)->src;
                if (leaf->kind == 7 && leaf->value == value)
                    leaf->typeSig = 0x1f;
                else
                    leaf->next->typeSig = 0x1f;
            }
        }
    } else {
        RdrTopStackMerge(&top, &base, &index, 0);
        TupleType type;
        type = type_aryth(base->type, index->type);
        RdrAddCvts(&base, type, &top->tail);
        if (!TupleType::EquivType(index->type, g_103ea4bc))
            RdrAddCvts(&index, g_103ea4bc, &top->tail);
        Tuple *t = Tuple::MakeTmpUnary(0x50d, base->type, base, Tuple::InsertListAfter, top->tail);
        base = t->dst;
        t = Tuple::MakeTmpUnary(0x50d, index->type, index, Tuple::InsertListAfter, t);
        index = t->dst;
        Tuple *size = 0;
        tagSYMBOL *sizeSymbol = node->sizeSymbol;
        if (sizeSymbol) {
            Tuple *var = Tuple::MakeUserVar(sizeSymbol);
            t = Tuple::MakeTmpUnary(0x50d, var->type, var, Tuple::InsertListAfter, t);
            size = t->dst;
        }
        top->tail = Tuple::MakeTmpIntrinsic(0x553, g_103ea4b0, base, index, size, 0, 0xba7,
                                              Tuple::InsertListAfter, t);
    }
    *stack = top;
}
