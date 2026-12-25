// build: ltcg
// RdrExtract (reader.obj): turns the address on top of the reader's stack into the memory operand it points to, with a
// type, a size and an alignment.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned pool, unsigned size);

enum tagMEMPOOL { MP_HEAP = 0 };
enum { OP_INDIR = 0x4fe, OP_ASSIGN = 0x510, OP_ADD = 0x52c };
enum { KIND_REG = 1, KIND_MEM = 2, KIND_ADDRESS = 3, KIND_4 = 4, KIND_INDIR = 6, KIND_CONST = 7 };

class TupleType {
public:
    unsigned bits;                                      // bits 0..11: the size
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    // By value: the original reads the other type into a register and compares that with this one in memory.
    __forceinline bool operator==(TupleType other) const { return bits == other.bits; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};

class Tuple;
struct tagSYM {
    TupleType type;                                     // 0x00
    char field_4[6];
    unsigned char flags;                                // 0x0a
    unsigned char field_b;
    tagSYM *base;                                       // 0x0c
    char field_10[8];
    Tuple *definition;                                  // 0x18
    char field_1c[0xc];
    long offset;                                        // 0x28
    char field_2c[5];
    unsigned char field_31;                             // 0x31
};
struct tagMOD {
    char field_0[0x398];
    unsigned char field_398;
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char allocationFlags;                      // 0x0e  1: from the heap; 2: a reference to a collected object
    unsigned char condition;
    TupleType type;                                     // 0x10
    char field_14[4];
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c  0x40: shared, copy before a change; 0x100: volatile
    unsigned short line, field_22;
    tagSYM *sym;                                        // 0x24
    int intValue;                                       // 0x28, of a constant
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *UseLeaf(Tuple *);
    static void SetKind(Tuple *, unsigned char);
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned int n, unsigned char alignment);
    void set_isGcPtrRef(unsigned char v);
};

class IndirTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    long displacement;                                  // 0x38
    unsigned char alignment;                            // 0x3c
    __forceinline IndirTuple() : Tuple(KIND_INDIR) {}
};

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head;
    Tuple *top;                                         // 0x08, the last tuple of the list
    unsigned char flags;                                // 0x0c  4: a bit field, not taken out yet
};
struct ReaderState {                                    // the offsets count from the start of the thread's block
    char field_8[0x7fc - 8];
    Tuple *freeIndirTuples;                             // 0x7fc
    char field_800[0x850 - 0x800];
    tagMOD *module;                                     // 0x850
    char field_854[0x123f4 - 0x854];
    int wvm;                                            // 0x123f4
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103ea4cc;
extern TupleType g_103ea4b0;

Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *RdrBitExtract(tagTUPSTACK *, TupleType, unsigned short, unsigned char);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
unsigned char MscRestrictAlign(TupleType, unsigned char);

// The matched body of 0x100b8a80 (src/tuple/splice.cpp), kept as a call: the link sees that it leaves ecx alone, and the
// call of Free after it goes on using that.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// Accessors of our own (guesses). A plain sym->definition is read once here, and the original reads it twice: the
// assertion after the read keeps the two apart.
static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    Tuple *definition = sym->definition;
    __assume(sym != 0);
    return definition;
}
// The next three give each use a value of its own: the kind goes through a register to its compare, the constant is
// read twice, and the list walk keeps its test at the top.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    return kind;
}
static __forceinline int IntValueOf(Tuple *t)
{
    return t->intValue;
}
static __forceinline bool HasNext(Tuple *t)
{
    return t->next != 0;
}
// The mask stays in a local: the original has `and`, not `test`.
static __forceinline int KindIn(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    return mask;
}

#define LOWEST_BIT(x) (~((x) - 1) & (x))

// Alignment is encoded as one plus the exponent.
static __forceinline unsigned char EncodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}

// Tuple::MakeIndir (0x100643e0) for a base alone, inlined at the most frequent of its calls.
static __forceinline Tuple *MakeIndirInline(TupleType type, Tuple *base, unsigned char alignment)
{
    Tuple *p = tls_0.state.freeIndirTuples;
    if (p) {
        tls_0.state.freeIndirTuples = p->next;
        memset(p, 0, sizeof(IndirTuple));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(IndirTuple));
    }
    p->allocationFlags |= 1;
    IndirTuple *t = ::new(p) IndirTuple;
    t->opcode = OP_INDIR;
    t->type = type;
    t->field_2c = 0;
    t->displacement = 0;
    t->intValue = 0;
    if (base) {
        base = Tuple::UseLeaf(base);
        base->operandFlags |= 0x80;
        t->src = base;
    }
    if (alignment == 0xff)
        alignment = MscRestrictAlign(type, type.Size() ? EncodeAlignment(type.Size() * 2 - 1) : EncodeAlignment(8));
    t->alignment = alignment;
    return t;
}

// Tuple::MakeTmpUnary (0x100c0170), inlined.
static __forceinline Tuple *MakeTmpUnaryInline(unsigned long op, TupleType type, Tuple *src, Tuple::Insert insert, Tuple *where)
{
    Tuple *dst = Tuple::MakeTmpReg(type);
    Tuple *t = Tuple::MakeUnary(op, type, dst, src, insert, where);
    dst->sym->definition = t;
    return t;
}

// Puts a list after the top of the stack; its first tuple is the new top.
static __forceinline void AppendTuple(tagTUPSTACK *stack, Tuple *list)
{
    Tuple *where = stack->top;
    Tuple *next = where->next;
    where->next = list;
    list->prev = where;
    if (next) {
        Tuple *last = list;
        while (HasNext(last))
            last = last->next;
        last->next = next;
        next->prev = last;
    }
    stack->top = list;
}

// @ 0x10148a80 forced 0,1,2,3,4,5,6,7,8,9,10,11,13,15,16,17,21,22,23,24,35,25,34,27,28,29,33,47,48,49,50,67,26,45,36,37,38,57,58,59,60,30,31,39,40,41,32,14,46,51,65,66,54,55,42,56,18/61,62,63,43,44,52,53,64,19,20,12; frame align on; counts entry=1000 fill vflags@1=2 v@1=2:200,4:150,6:600,8:1,10:44,12:5 @5=990 @6=10 @33=990 @34=10 @53=30 @54=1 @89=0 @90=1 @97=1 @98=30 @117=0 @118=1 @121=30 @122=1 @169=99 @170=1 @185=0 @186=1 @189=1 @190=99 @201=0 @202=1 @233=0 @234=1 @237=99 @238=1 @241=1 @242=0 @253=1 @254=0; reg s1476 ecx; reg t1207 eax; reg t1209 eax; reg _address$1 edi; reg t1246 esi
Tuple *RdrExtract(tagTUPSTACK *stack, TupleType type, unsigned long size, unsigned short flags, unsigned char alignment)
{
    int isVolatile = flags & 0x800;
    int isGcPtrRef = (flags & 0x1000) != 0;

    if (stack->flags & 4)
        return RdrBitExtract(stack, type, flags, alignment);

    Tuple *v = RdrTopStackDst(stack, 0, g_103ea4cc);
    RdrAddCvts(&v, g_103ea4b0, &stack->top);
    if (v->operandFlags & 0x40)
        v = Tuple::Copy(v, MP_HEAP);
    // The case of the constant comes first: its place in the source decides how `&stack->top` is had again at its end.
    switch (v->kind) {
    case KIND_CONST: {
        Tuple *address = Tuple::MakeTmpUnary(OP_ASSIGN, v->type, v, Tuple::InsertListAfter, stack->top);
        if (alignment == 0xff)
            alignment = EncodeAlignment(LOWEST_BIT(IntValueOf(v) | 8));
        v = Tuple::MakeIndir(OP_INDIR, type, 0, 0, address->dst, 0, 0, alignment);
        stack->top = address;
        break;
    }
    case KIND_INDIR: {
        Tuple *t = MakeTmpUnaryInline(OP_ASSIGN, v->type, v, Tuple::InsertListAfter, stack->top);
        stack->top = t;
        v = t->dst;
    }
        // fall through
    case KIND_REG:
        if (KindIn(v, 1 << KIND_REG | 1 << KIND_MEM) && DefinitionOf(v->sym) != 0) {
            // The address of a symbol plus a constant is a piece of that symbol.
            Tuple *def = DefinitionOf(v->sym);
            if (def->opcode == OP_ADD && def->src->kind == KIND_ADDRESS && KindOf(def->src->next) == KIND_CONST
                && def->src->next->intValue >= 0 && !(def->src->sym->flags & 0x40)) {
                Tuple::Free(v);
                v = Tuple::MakeSym(def->src->opcode, type,
                                   SymMakeEquiv(def->src->sym, type, size, def->src->next->intValue));
                if (stack->top == def)
                    stack->top = def->prev;
                Tuple::Unlink(def);
                Tuple::Free(def);
                break;
            }
        }
        // fall through
    case KIND_MEM:
        v = MakeIndirInline(type, v, alignment);
        break;
    case KIND_ADDRESS: {
        ReaderState *state = &tls_0.state;              // through a pointer: the original adds the 8 first
        if (!state->wvm || type == v->sym->type || !(v->sym->flags & 0x40)) {
            if (v->kind == KIND_ADDRESS)
                Tuple::SetKind(v, KIND_MEM);
            else
                Tuple::SetKind(v, KIND_INDIR);
            v->type = type;
            if (v->kind == KIND_MEM) {
                tagSYM *sym = v->sym;
                v->sym = SymMakeEquiv(sym->base, type, size, sym->offset - sym->base->offset);
            }
            break;
        }
    }
        // fall through
    case KIND_4: {
        Tuple *t = Tuple::MakeTmpUnary(OP_ASSIGN, v->type, v, Tuple::InsertListAfter, stack->top);
        v = Tuple::MakeIndir(OP_INDIR, type, 0, 0, t->dst, 0, 0, alignment);
        stack->top = t;
        break;
    }
    default:
        __assume(0);
    }

    AppendTuple(stack, v);
    if (isVolatile)
        v->operandFlags |= 0x100;
    if (isGcPtrRef) {
        Tuple *t = v;
        if (tls_0.state.module->field_398 & 2) {
            t->set_isGcPtrRef(1);
            if ((1 << t->kind) & (1 << KIND_REG | 1 << KIND_MEM | 1 << KIND_ADDRESS))
                t->sym->flags |= 0x40;
        } else {
            t->allocationFlags |= 2;
            if ((1 << t->kind) & (1 << KIND_REG | 1 << KIND_MEM | 1 << KIND_ADDRESS))
                t->sym->field_31 |= 1;
        }
    }
    return v;
}
