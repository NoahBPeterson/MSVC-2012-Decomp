// build: ltcg
// RdrArgument (reader.obj): makes the tuple for an argument of a call from the value on top of the reader's stack.
struct tagSYMBOL {
    char field_0[0x40];
    unsigned char field_40 : 4;
    unsigned char alignCode : 4;                        // 0x40
    unsigned char field_41;
    unsigned char field_42;                             // 0x42, 0x20: the alignment was raised
};
enum tagMEMPOOL { MP_HEAP = 0 };
enum TyBaseType { TY_FLOAT = 5, TY_STRUCT = 6, TY_VECTOR = 7 };
enum TyFEAlign { FEALIGN_0 = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, FEALIGN_0); }
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    // The narrow type keeps the test of the size apart from the size itself.
    __forceinline unsigned short ShortSize() const { return (unsigned short)bits & 0xfff; }
    __forceinline bool operator==(const TupleType &other) const { return bits == other.bits; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};
class Tuple;
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char kind;                                 // 0x08, 3: a temporary
    unsigned char field_9[2];
    unsigned char field_b;                              // 0x0b, 4 and 0x10: flags
    tagSYM *base;                                       // 0x0c
    int field_10[2];
    Tuple *definition;                                  // 0x18
    int field_1c[2];
    int size;                                           // 0x24
    int field_28[2];
    unsigned char align;                                // 0x30, the power of two + 1
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char allocationFlags;                      // 0x0e, 1: from the heap
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    int operandFlags;
    int field_20;
    union { tagSYM *sym; unsigned short untyped; };     // 0x24
    tagSYM *reg;                                        // 0x28

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *FindDstSym(Tuple *, tagSYM *);
    static void FreeList(Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                   void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
};
class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline RegTuple() : Tuple(1) {}
};
class OpTuple : public Tuple {
public:
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    unsigned char align;                                // 0x3c, of a memory operand
    unsigned char field_3d[0xb];
    unsigned short intrinsic;                           // 0x48
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *list;                                        // 0x04
    Tuple *tail;                                        // 0x08
    int field_c[2];
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};
struct CalleeInfo {
    int field_0[6];
    unsigned short number;                              // 0x18
};
struct tagNODE {
    int op;                                             // 0x00
    union {
        unsigned typeBits;                              // 0x04
        tagNODE *left;
    };
    union { tagNODE *right; CalleeInfo *callee; };      // 0x08
    union { unsigned short flags; tagNODE *symbolNode; };   // 0x0c, 0x2000: has an alignment
    unsigned size;                                      // 0x10
    int field_14[7];
    unsigned char align;                                // 0x30
    tagNODE *call;                                      // 0x34
    __forceinline TupleType &Type() { return *(TupleType *)&typeBits; }
};
struct OptionBlock {
    char field_0[0x5c];
    unsigned flags;                                     // 0x5c
};
struct ReaderState {                                    // names count from the start of the thread's block
    char field_8[0x7ac - 8];
    Tuple *freeRegTuples;                               // 0x7ac
    char field_7b0[0xdca0 - 0x7b0];
    TupleType pointerType;                              // 0xdca0
    char field_dca4[0xdd24 - 0xdca4];
    OptionBlock *options;                               // 0xdd24
    char field_dd28[0x108c4 - 0xdd28];
    unsigned size;                                      // 0x108c4, of the value on top of the stack
    char field_108c8[0x123f4 - 0x108c8];
    int managed;                                        // 0x123f4
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103ea4cc;                            // no type
extern TupleType g_103ea4bc;                            // the type of an int constant

int InDPStubProcessing();
tagSYM *SymAlloc(unsigned char kind);
char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrFreeTupStack(tagTUPSTACK *);
void RdrHoistTupStack(tagTUPSTACK *);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *RdrUnextract(tagTUPSTACK *, unsigned char *, unsigned char *);

// These have their bodies here (tupleType/init.cpp, p2dpc/stubprocessing.cpp and others hold the real ones):
// the link sees which registers they leave alone, and that Init does not read the alignment.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
__declspec(noinline) int InDPStubProcessing()
{
    OptionBlock *options = tls_0.state.options;
    if (options && (options->flags & 0x8000000))
        return 1;
    return 0;
}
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

// The mask is kept in a local for the original's `and` (docs/codegen.md).
template<int Use> static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
template<int Use> static __forceinline bool IsAggregate(TupleType type) { return type.BaseType() == TY_STRUCT || type.BaseType() == TY_VECTOR; }
template<int Use> static __forceinline bool IsPointer(TupleType type) { return type.BaseType() == 3 || type.BaseType() == 4; }

static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}
static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    __assume(t != 0);
    return ((OpTuple *)t)->intrinsic;
}
static __forceinline OpTuple *DefinitionOf(tagSYM *sym)
{
    __assume(sym != 0);
    return (OpTuple *)sym->definition;
}

static __forceinline unsigned char EncodeAlign(unsigned long size)
{
    unsigned bits = 0;
    while (size >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}

// Tuple::MakeTmpReg, inlined.
static __forceinline Tuple *MakeTmpReg(TupleType type)
{
    tagSYM *sym = SymAlloc(3);
    sym->type = type;
    sym->size = type.Size();
    sym->kind = 3;
    sym->base = sym;
    sym->align = type.ShortSize() ? EncodeAlign(type.Size() * 2 - 1) : EncodeAlign(8);
    Tuple *p = tls_0.state.freeRegTuples;
    if (p) {
        tls_0.state.freeRegTuples = p->next;
        memset(p, 0, sizeof(RegTuple));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(RegTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    RegTuple *t = (RegTuple *)p;
    t->RegTuple::RegTuple();
    t->opcode = 0x4fb;
    t->type = type;
    t->sym = sym;
    t->reg = sym;
    return t;
}

// Tuple::MakeTmpUnary, inlined.
static __forceinline Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src, void (*insert)(Tuple *, Tuple *),
                                         Tuple *where)
{
    Tuple *tmp = MakeTmpReg(type);
    Tuple *t = Tuple::MakeUnary(op, type, tmp, src, insert, where);
    tmp->sym->definition = t;
    return t;
}

static __forceinline Tuple *MakeTemporary(TupleType type)
{
    Tuple *tmp = Tuple::MakeTmpVar(type);
    tmp->sym->field_b |= 4;
    return tmp;
}

static __forceinline void Append(tagTUPSTACK *stack, Tuple *list)
{
    Tuple::InsertListAfter(stack->tail, list, 0);
    stack->tail = list;
}

template<class T> static __forceinline void SetAlignCode(T *symbol, unsigned code)
{
    symbol->alignCode = code;
}

static __forceinline Tuple *DstOf(Tuple *t)
{
    __assume(t != 0);
    return ((OpTuple *)t)->dst;
}
static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// The type of an argument that comes without one: what C passes for a value of this type.
static __forceinline void Promote(TupleType &type, TupleType valueType, tagNODE *node)
{
    unsigned base = valueType.BaseType();
    if (base == 3 || base == 4 || ((1 << base) & 0x1e)) {
        type = TupleType((TyBaseType)base, valueType.ShortSize() > 4 ? valueType.Size() : 4);
    } else if (base == TY_FLOAT) {
        if (InDPStubProcessing()) {
            tagNODE *callee = node->call->left;
            if (callee && callee->op == 0x40) {
                unsigned short number = callee->symbolNode->callee->number;
                if (number == 0x985 || number == 0x964) {
                    type = TupleType(TY_FLOAT, valueType.Size());
                    return;
                }
            }
        }
        type = TupleType(TY_FLOAT, valueType.ShortSize() > 8 ? valueType.Size() : 8);
    } else {
        if (base == TY_STRUCT || base == TY_VECTOR)
            node->size = State()->size;
        type = valueType;
    }
}

// In short: the real one is in unextract_b147.cpp. What counts here is that the link sees it keep neither address.
__declspec(noinline) Tuple *RdrUnextract(tagTUPSTACK *stack, unsigned char *align, unsigned char *symbolAlign)
{
    OpTuple *address = (OpTuple *)RdrTopStackDst(stack, 0, g_103ea4cc);
    *align = address->align;
    *symbolAlign = address->align;
    Tuple::InsertListAfter(stack->tail, address, 0);
    return address;
}
// Invented: a second caller, so that the link does not fold the constant arguments into the bodies above.
unsigned SetTypeAndInsert(Tuple *where, Tuple *list, Tuple *tail, TyBaseType base, unsigned short size)
{
    Tuple::InsertListAfter(where, list, tail);
    return TupleType(base, size).bits;
}

// @ 0x100a8730 forced 0,1,2,3,4,5,6,7,8,9,10,17,18,11,12,13,14,15,16,48,28,29,30,31,32,33,34,35,42,25,26,27,19,20,21,52,22,23,24,38,39,40,41,53,54,55,56,57,58,43,44,49,51,36,45,46,37,47,50~,60/61,62,63,64,65,59,66,67,69,68,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104; lines docs/forced/100a8730.txt
void RdrArgument(tagTUPSTACK *stack, tagNODE *node)
{
    unsigned char align = 0;
    unsigned char symbolAlign = 0;
    Tuple *value = RdrTopStackDst(stack, 0, g_103ea4cc);
    Tuple *top = value;
    TupleType type = node->Type();
    TupleType valueType = top->type;
    if (type == g_103ea4cc)
        Promote(type, valueType, node);
    if (!tls_0.state.managed || !(tls_0.state.options->flags & 0x10000)) {
        if (IsAggregate<0>(valueType) && IsPointer<0>(type)) {
            node->size = valueType.Size();
            type = valueType;
        }
    }
    if (IsAggregate<1>(type) && IsPointer<1>(valueType))
        type = valueType;
    if (IsAggregate<2>(type)) {
        tls_0.state.size = node->size;
        if (stack->postlist) {
            Tuple::InsertListAfter(stack->tail, value, 0);
            stack->tail = top;
            RdrUnextract(stack, &align, &symbolAlign);
            value = RdrTopStackDst(stack, 0, g_103ea4cc);
            Tuple *tmp = MakeTemporary(tls_0.state.pointerType);
            stack->tail = Tuple::MakeUnary(0x510, tls_0.state.pointerType, tmp, value, Tuple::InsertListAfter, stack->tail);
            RdrExtract(stack, type, tls_0.state.size, 0, align);
            value = RdrTopStackDst(stack, 0, g_103ea4cc);
            top = value;
        }
        if (IsKind<0>(top, 6)) {
            // Nothing is left to copy when the value comes from a call that made the copy itself.
            if (top->sym->definition && KindOf(DefinitionOf(top->sym)) == 0x12 &&
                (IntrinsicOf(DefinitionOf(top->sym)) == 0xde || IntrinsicOf(DefinitionOf(top->sym)) == 0xdf) && tls_0.state.size >= 0x1000)
                tls_0.state.size = 0;
        }
        if (tls_0.state.size >= 0x1000) {
            // Too large for the stack at once: the callee's copy is made by a call.
            Tuple *copy = 0;
            tagTUPSTACK *held;
            Tuple *address;
            if (tls_0.state.managed) {
                address = RdrTopStackDst(stack, 0, g_103ea4cc);
                address = Tuple::MakeTmpMbUnary(0x524, address->type, address, Tuple::MakeIntConst(g_103ea4bc, 0),
                                                Tuple::InsertListAfter, stack->tail);
                stack->tail = address;
            } else {
                held = 0;
                if (stack->prelist)
                    for (held = stack->prelist; held; held = held->next) {
                    OpTuple *call = (OpTuple *)held->tail;
                    if (call->kind == 0x12 && IntrinsicOf(call) == 0xde && call->dst->sym == top->sym) {
                        copy = Tuple::Copy(((OpTuple *)call->src->next->sym->definition)->src, MP_HEAP);
                        break;
                    }
                }
                Append(stack, value);
                RdrUnextract(stack, &align, &symbolAlign);
                address = RdrTopStackDst(stack, 0, g_103ea4cc);
                address = Tuple::MakeTmpUnary(0x50d, tls_0.state.pointerType, address, Tuple::InsertListAfter, stack->tail);
                stack->tail = address;
            }
            value = Tuple::MakeIntConst(g_103ea4bc, tls_0.state.size);
            value = Tuple::MakeTmpUnary(0x50d, g_103ea4bc, value, Tuple::InsertListAfter, stack->tail);
            stack->tail = value;
            Tuple *call;
            if (copy)
                call = Tuple::MakeIntrinsic(0x517, tls_0.state.pointerType, copy, DstOf(address),
                                            ((OpTuple *)value)->dst, 0, 0, 0xba0, Tuple::InsertListAfter, value);
            else
                call = Tuple::MakeTmpIntrinsic(0x517, tls_0.state.pointerType, DstOf(address),
                                               ((OpTuple *)value)->dst, 0, 0, 0xba0, Tuple::InsertListAfter, value);
            stack->tail = call;
            if (copy) {
                Tuple::FreeList(held->list->next);
                RdrFreeTupStack(held);
                stack->prelist = 0;
                RdrHoistTupStack(stack);
            }
            stack->tail = Tuple::MakeTmpUnary(0x50d, tls_0.state.pointerType, ((OpTuple *)call)->dst, Tuple::InsertListAfter,
                                              stack->tail);
        } else {
            if (node->flags & 0x2000) {
                symbolAlign = node->align;
                if (IsKind<1>(top, 0xc)) {
                    tagSYM *sym = top->sym;
                    if (!(sym->field_b & 0x10) && sym->align < symbolAlign) {
                        sym->align = symbolAlign;
                        sym->field_b |= 0x10;
                        if (sym->symbol) {
                            sym->symbol->field_42 |= 0x20;
                            SetAlignCode(sym->symbol, (unsigned char)(symbolAlign - 1));
                        }
                    }
                } else if (top->kind == 6)
                    ((OpTuple *)top)->align = symbolAlign;
            }
            Tuple *size = Tuple::MakeIntConst(g_103ea4bc, tls_0.state.size);
            stack->tail = Tuple::MakeTmpMbUnary(0x524, type, value, size, Tuple::InsertListAfter, stack->tail);
        }
    } else {
        RdrAddCvts(&value, type, &stack->tail);
        top = value;
        if (stack->postlist) {
            // Something runs after the value is taken: keep it in a temporary.
            if (!tls_0.state.managed && IsKind<2>(top, 6) && top->sym->definition) {
                value = Tuple::FindDstSym(stack->tail, top->sym);
                Tuple *tmp = MakeTemporary(value->type);
                Tuple::ReplaceDst(stack->tail, value, tmp);
                top = Tuple::ChangeLeafType(Tuple::Copy(tmp, MP_HEAP), type);
            } else if (IsKind<3>(top, 6) && top->sym->kind == 3 && !top->sym->definition) {
                top->sym->field_b |= 4;
            } else {
                top = MakeTemporary(type);
                stack->tail = Tuple::MakeUnary(0x510, type, top, value, Tuple::InsertListAfter, stack->tail);
            }
            value = top;
        }
        stack->tail = MakeTmpUnary(0x50d, type, top, Tuple::InsertListAfter, stack->tail);
    }
    if (node->Type() == g_103ea4cc)
        stack->tail->untyped = 1;
    else
        stack->tail->untyped = 0;
}
