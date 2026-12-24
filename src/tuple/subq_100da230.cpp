// build: /O2
// Tuple::MakeUnary: a unary OpTuple taken from the free list, with its
// operands attached, inserted, and finished (line stamp, GC pointer marks).

struct tagSYM;
struct tagMOD;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    union {
        unsigned bits;
        struct { unsigned short size : 12, base : 4; };
    };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned operandFlags;
    union {
        struct { unsigned short line, field_22; };
        unsigned field_20;
    };
    tagSYM *sym;
    unsigned field_28;
    unsigned field_2c;
    Tuple *src, *dst;

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *AppendMemRefReg(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    void set_isGcPtrRef(unsigned char);
};

class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_38;
    unsigned char predicate;
    __forceinline OpTuple() : Tuple(12) {}
};

struct tagSYM {
    char field_0[0xa];
    unsigned char gcFlags;          // +0xa
};

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;              // +0x364
};

struct ThreadState {
    char field_0[0x7fc];
    Tuple *freeOps;                 // 0x7fc
    char field_800[0x50];
    tagMOD *module;                 // 0x850
    char field_854[0xdcbc - 0x854];
    unsigned short line;            // 0xdcbc
};
extern __declspec(thread) ThreadState tls_0;
extern const int Vex_Opcodes[];

char *getmem(unsigned, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

template<class T> __forceinline T *allocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(0, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

static __forceinline unsigned char UsesVex(tagMOD *module)
{
    unsigned char vex = module->vex;
    __assume(module != 0);
    return vex;
}

static __forceinline unsigned long mappedOpcode(unsigned long op)
{
    if (UsesVex(tls_0.module) && op - 1 <= 0x4f3)
        return Vex_Opcodes[op];
    return op;
}

// Whether the kind is one of a set, as the mask itself: returned this way, c2 keeps the full-width `and` (docs/codegen.md).
static __forceinline int KindMask(unsigned kind, int kinds)
{
    int mask = (1u << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Tuple::UseLeaf: a leaf that is in use already is copied.
static __forceinline Tuple *UseLeafInline(Tuple *leaf)
{
    if (KindMask(leaf->kind, 0xffe)) {
        if (leaf->operandFlags & 0x40)
            leaf = Tuple::Copy(leaf, MP_HEAP);
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}

// Pulls the base and index registers of every memory reference in an operand list into the instruction's sources.
static __forceinline void AppendMemRefRegs(Tuple *t, Tuple *operands)
{
    for (Tuple *p = operands; p; p = p->next) {
        if (KindMask(p->kind, 0x60) && !(p->operandFlags & 0x8000)) {
            Tuple *base = p->src;
            if (base && base->kind != 7) {
                base->operandFlags &= ~0x40;
                Tuple::AppendMemRefReg(t, base);
            }
            Tuple *index = p->dst;
            if (index) {
                index->operandFlags &= ~0x40;
                Tuple::AppendMemRefReg(t, index);
            }
        }
    }
}

static __forceinline void CopyPtrRef(Tuple *t, Tuple *src)
{
    if (KindMask(src->kind, 6) && (src->sym->gcFlags & 0x40))
        t->set_isGcPtrRef(1);
}

static __forceinline unsigned short CurrentLine(ThreadState *state)
{
    unsigned short line = state->line;
    __assume(state != 0);
    return line;
}

// @ 0x100da230 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,18,19,20,26,27,28,29,30,33,34,35,36,37,38,39,40,46,31,32,41,53,45,42,43,44,52,47,48,49,50,51,13,14,15,16,17,54,21,22,23,24,25,55,58,57,56/59,60,61,62,63,64,65,66; frame align on; counts entry=328162 fill L10#1=276574/51588 L14#2=3000/45588 L19#1=15448/312714 L20#1=47454/265260 L39#1=91901/3000 L44#1=153/94748 L45#1=91748/3000 v@2=1:237,2:0,3:206075,4:90000,6:4911,7:26949,8:0,10:0,12:0; reg t1055 esi; lines docs/forced/100da230.txt
Tuple *Tuple::MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert fn, Tuple *where)
{
    OpTuple *t = allocateTuple<OpTuple>(tls_0.freeOps);
    t->flags |= 1;
    t->opcode = mappedOpcode(op);
    t->type = type;
    a = UseLeafInline(a);
    t->dst = a;
    b = UseLeafInline(b);
    t->src = b;
    if (op == 0x510) {
        // A move with matching operand sizes takes the source's line and tag.
        // The reference makes c2 load the destination's size first.
        const TupleType &source = b->type;
        if (a->type.size == source.size && !a->field_20)
            a->field_20 = b->field_20;
    }
    AppendMemRefRegs(t, t->src);
    AppendMemRefRegs(t, t->dst);
    if (fn) {
        if (fn == InsertAfter) {
            t->next = where->next;
            where->next = t;
            t->prev = where;
            t->next->prev = t;
        } else {
            fn(where, t);
        }
    }
    t->line = CurrentLine(&tls_0);
    switch (t->opcode) {
    case 0x32:
    case 0x53d:
        if (((1u << t->src->kind) & 6) && (t->src->sym->gcFlags & 0x40))
            t->set_isGcPtrRef(1);
        break;
    case 0x510:
    case 0x512:
        CopyPtrRef(t, t->src);
        if (t->src->flags & 0x80)
            t->set_isGcPtrRef(1);
        // Fall through to propagate the reference to the destination.
    case 0x545:
    case 0x553:
        if (KindMask(t->dst->kind, 6)) {
            if (t->flags & 0x80)
                t->dst->sym->gcFlags |= 0x40;
            if (t->dst->sym->gcFlags & 0x40)
                t->set_isGcPtrRef(1);
        }
    }
    return t;
}
