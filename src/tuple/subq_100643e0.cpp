// Tuple::MakeIndir (tuple.obj): an indirect memory operand from the free list at TLS+0x7fc,
// with the alignment byte of its type.
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned, unsigned);
extern const int Vex_Opcodes[];

struct tagSYM {
    char field_0[0x24];
};
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
};
extern __declspec(thread) tagMOD *tls_850;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[8];
    unsigned operandFlags;
    unsigned short line, field_22;
    tagSYM *sym;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned int,
                            unsigned char);
};

extern __declspec(thread) Tuple *tls_7fc;

class IndirTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_28;
    tagSYM *indirectSym;
    Tuple *base, *index;
    long displacement;
    unsigned char alignment;
    IndirTuple() : Tuple(6) {}
};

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

__forceinline unsigned long mappedOpcode(unsigned long op)
{
    // The assertion between the read and its test keeps the load an instruction of its own.
    unsigned char vex = tls_850->vex;
    __assume(tls_850 != 0);
    if (vex && op - 1 <= 0x4f3)
        op = Vex_Opcodes[op];
    return op;
}

// Alignment is encoded as one plus the exponent.
__forceinline unsigned char encodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}

__forceinline unsigned char restrictAlignment(unsigned char alignment, TupleType type)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) &&
        (1i64 << (unsigned char)(alignment - 1)) > 8)
        return encodeAlignment(8);
    return alignment;
}

// @ 0x100643e0 forced 0,1,3,6,7,8,10,11,12,13,14,15,18,19,26,27,2,9,20,21,22,23,24,25,16/4,5,17
Tuple *Tuple::MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                        unsigned int n, unsigned char cc)
{
    IndirTuple *t = allocateTuple<IndirTuple>(tls_7fc);
    t->opcode = mappedOpcode(op);
    t->type = type;
    t->indirectSym = sym;
    t->displacement = off;
    t->field_28 = n;
    if (a) {
        a = UseLeaf(a);
        a->operandFlags |= 0x80;
        t->base = a;
    }
    if (b) {
        b = UseLeaf(b);
        b->operandFlags |= 0x80;
        t->index = b;
    }
    if (cc == 0xff) {
        cc = restrictAlignment(type.size() ? encodeAlignment(type.size() * 2 - 1)
                                          : encodeAlignment(8),
                               type);
    }
    t->alignment = cc;
    return t;
}
