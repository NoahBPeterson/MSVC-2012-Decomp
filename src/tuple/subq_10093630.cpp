// Tuple::MakeBinary: a binary OpTuple taken from the free list, with its operands
// attached, inserted, and finished (line stamp).
// The same shape as Tuple::MakeUnary (src/tuple/subq_100da230.cpp).

struct tagSYM;
struct tagMOD;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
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
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
};

class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_38;
    unsigned char predicate;
    __forceinline OpTuple() : Tuple(12) {}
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
        op = Vex_Opcodes[op];
    return op;
}

static __forceinline int memRefKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Adds the base and index registers of the memory operands to the sources.
static __forceinline void AppendInstrMemRefRegs(Tuple *t)
{
    for (Tuple *p = t->src; p; p = p->next)
        if (memRefKindMask(p->kind) && !(p->operandFlags & 0x8000))
            Tuple::AppendSrcMemRefRegs(t, p);
    for (Tuple *p = t->dst; p; p = p->next)
        if (memRefKindMask(p->kind) && !(p->operandFlags & 0x8000))
            Tuple::AppendSrcMemRefRegs(t, p);
}

// @ 0x10093630 forced 0,1,2,3,4,9,10,5,6,7,8,14,11,12,13,15,18,19,23,20,21/16,17,22; frame align pad; speed off; counts entry=1000 bi@1.0=0:0:0 bi@2.0=0:0:0 fill
Tuple *Tuple::MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                         Insert fn, Tuple *where)
{
    OpTuple *t = allocateTuple<OpTuple>(tls_0.freeOps);
    t->flags |= 1;
    t->opcode = mappedOpcode(op);
    t->type = type;
    t->dst = UseLeaf(a);
    t->src = UseLeaf(b);
    t->src->next = UseLeaf(c);
    AppendInstrMemRefRegs(t);
    if (fn)
        fn(where, t);
    t->line = tls_0.line;
    return t;
}
