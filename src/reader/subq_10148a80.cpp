// build: /O2 /Oy
// RdrExtract (reader.obj): turns the address on top of the reader's stack into the memory operand it points to, with a
// type, a size and an alignment.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned pool, unsigned size);

class TupleType {
public:
    unsigned bits;                                      // bits 0..11: the size
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType() {}
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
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
extern __declspec(thread) tagMOD *tls_850;

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void(__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char allocationFlags;                      // 0x0e
    unsigned char condition;
    TupleType type;                                     // 0x10
    char field_14[4];
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    unsigned short line, field_22;
    tagSYM *sym;                                        // 0x24
    int intValue;                                       // 0x28, of a constant
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *Copy(Tuple *t, int pool);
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
extern __declspec(thread) Tuple *tls_7fc;

class IndirTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    long displacement;                                  // 0x38
    unsigned char alignment;                            // 0x3c
    __forceinline IndirTuple() : Tuple(6) {}
};

struct tagTUPSTACK {
    tagTUPSTACK *next;
    void *held;
    Tuple *top;                                         // 0x08
    unsigned char flags;                                // 0x0c
};
struct ReaderState {
    char field_8[0x123ec];
    int field_123f4;
};
extern __declspec(thread) ReaderState tls_8;
extern TupleType g_103ea4cc;
extern TupleType g_103ea4b0;

Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *__fastcall RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *__fastcall RdrBitExtract(tagTUPSTACK *, TupleType, unsigned short, unsigned char);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
unsigned char __fastcall MscRestrictAlign(TupleType, unsigned char);

static __forceinline unsigned char Read_kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The kind tests keep their mask in a local: the original has `and`, not `test`.
static __forceinline int KindIn(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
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
    Tuple *p = tls_7fc;
    if (p) {
        tls_7fc = p->next;
        memset(p, 0, sizeof(IndirTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(IndirTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    IndirTuple *t = ::new(p) IndirTuple;
    t->opcode = 0x4fe;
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
        alignment = MscRestrictAlign(type, type.size() ? EncodeAlignment(type.size() * 2 - 1) : EncodeAlignment(8));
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

static __forceinline void RdrAppendTupleInline(Tuple *&top, Tuple *list)
{
    Tuple *where = top;
    Tuple *next = where->next;
    where->next = list;
    list->prev = where;
    if (next) {
        Tuple *last = list;
        for (Tuple *t = last->next; t; t = t->next)
            last = t;
        last->next = next;
        next->prev = last;
    }
    top = list;
}

// @ 0x10148a80 open 87% regalloc: whole body; 92% without the align(8) but with frame align on and a guessed profile forced (counts entry=1000 fill switch@L14=3:600,1:200,2:150,6:44,7:5,4:1 L5#1=1000/5 L12#1=990/10 L22#1=10/250 L22#2=200/50 L25#1=30/20 L25#2=15/5 L25#3=1/4 L25#4=1/4 L25#5=1/4 L29#1=1/3 L43#1=590/10 L43#2=8/2 L43#3=0/2 L44#1=1/599 L49#1=1/598 L65#1=5/0 L77#1=900/100 L79#1=950/50 L81#1=900/100 L83#1=90/10 L87#1=1/9), which gives the original frame, the cold calls and most blocks. Left: the original keeps &stack->top in a stack slot where ours adds 8 to stack at each use, tests kind 3 before the switch, and has v in ecx, stack in esi, isGcPtrRef in ebx. Tried: a pointer or reference to top with __assume or a barrier, a volatile one (worse), each copyprop and cse site off, ltcg. Without the align(8), with speed on and frame align on, a local for v after RdrAddCvts (leaf = v, used by the switch) gives the original's sub esp, 0x1c, its slots for v, leaf and &stack->top, but the plain figure drops to 85%
Tuple *__fastcall RdrExtract(tagTUPSTACK *stack, TupleType type, unsigned long size, unsigned short flags,
                             unsigned char alignment)
{
    int isVolatile = flags & 0x800;
    unsigned short gcBit = (flags >> 12) & 1; int isGcPtrRef = gcBit;     // two steps: else a movzx of `flags` first

    if (stack->flags & 4)
        return RdrBitExtract(stack, type, flags, alignment);

    __declspec(align(8)) Tuple *v = RdrTopStackDst(stack, 0, g_103ea4cc);   // aligned for the `and esp, -8`
    Tuple *&top = stack->top;
    RdrAddCvts(&v, g_103ea4b0, &top);
    if (v->operandFlags & 0x40)
        v = Tuple::Copy(v, 0);
    switch (v->kind) {
    case 6: {
        Tuple *t = MakeTmpUnaryInline(0x510, v->type, v, Tuple::InsertListAfter, top);
        top = t;
        v = t->dst;
    }
        // fall through
    case 1:
        if (KindIn(v, 6) && v->sym->definition != 0) {
            Tuple *def = v->sym->definition;
            if (def->opcode == 0x52c && def->src->kind == 3 && Read_kind(def->src->next) == 7
                && def->src->next->intValue >= 0 && !(def->src->sym->flags & 0x40)) {
                Tuple::Free(v);
                v = Tuple::MakeSym(def->src->opcode, type,
                                   SymMakeEquiv(def->src->sym, type, size, def->src->next->intValue));
                if (top == def)
                    top = def->prev;
                Tuple::Unlink(def);
                Tuple::Free(def);
                break;
            }
        }
        // fall through
    case 2:
        v = MakeIndirInline(type, v, alignment);
        break;
    case 3: {
        ReaderState *state = &tls_8;
        __assume(state != 0);
        if (!state->field_123f4 || type.bits == v->sym->type.bits || !(v->sym->flags & 0x40)) {
            if (v->kind == 3)
                Tuple::SetKind(v, 2);
            else
                Tuple::SetKind(v, 6);
            v->type = type;
            if (v->kind == 2) {
                tagSYM *sym = v->sym;
                v->sym = SymMakeEquiv(sym->base, type, size, sym->offset - sym->base->offset);
            }
            break;
        }
    }
        // fall through
    case 4: {
        Tuple *t = Tuple::MakeTmpUnary(0x510, v->type, v, Tuple::InsertListAfter, top);
        v = Tuple::MakeIndir(0x4fe, type, 0, 0, t->dst, 0, 0, alignment);
        top = t;
        break;
    }
    case 7: {
        Tuple *t = Tuple::MakeTmpUnary(0x510, v->type, v, Tuple::InsertListAfter, top);
        if (alignment == 0xff) {
            alignment = EncodeAlignment(LOWEST_BIT(v->intValue | 8));
        }
        v = Tuple::MakeIndir(0x4fe, type, 0, 0, t->dst, 0, 0, alignment);
        top = t;
        break;
    }
    default:
        __assume(0);
    }

    RdrAppendTupleInline(top, v);
    if (isVolatile)
        v->operandFlags |= 0x100;
    if (isGcPtrRef) {
        Tuple *t = v;
        if (tls_850->field_398 & 2) {
            t->set_isGcPtrRef(1);
            if ((1 << t->kind) & 0xe)
                t->sym->flags |= 0x40;
        } else {
            t->allocationFlags |= 2;
            if ((1 << t->kind) & 0xe)
                t->sym->field_31 |= 1;
        }
    }
    return v;
}
