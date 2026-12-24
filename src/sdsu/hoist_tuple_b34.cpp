// build: ltcg
// Gives an instruction's result a temporary of its own (sdsu.obj).
struct tagSYM;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;                                  // 0x00: bits 0..11 the size, 12..16 the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    int field_c;                                    // 0x0c
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    int field_1c[2];                                // 0x1c
    tagSYM *sym;                                    // 0x24
    int field_28[3];                                // 0x28
    Tuple *dst;                                     // 0x34

    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static void InsertBefore(Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
};

struct tagSYM {
    char field_0[0xb];                              // 0x00
    unsigned char field_b;                          // 0x0b
};
struct tagSYMTAB {
    char field_0[0x18];                             // 0x00
    tagSYMTAB *field_18;                            // 0x18
};
enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);

// The compiler's per-thread state starts at offset 8 of the thread's block.
struct ThreadState {
    char field_0[0xdcc8];                           // 0x0000
    tagSYMTAB *field_dcc8;                          // 0xdcc8
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

// Defined here (the body of tuple/splice.cpp) so that the link knows it leaves its argument in ecx for the call of Free.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x1015d730 forced 0,1,2,4,5,6,8,7/3; frame align pad; reg _base$1 edx; reg _size$1 eax; reg t255 edx; reg t256 ecx; reg _use$1 ebx; prio _dst$1 last; reg t275 edi
void SduHoistTuple(Tuple *t)
{
    Tuple *dst = t->dst;
    TupleType type = t->type;
    Tuple *tmp = 0;
    unsigned base = type.BaseType();
    if (base == 6 || base == 7) {
        unsigned short size = type.size();
        __assume(size < 0x1000);                    // keeps the size a 16-bit value of its own
        ThreadState *state = &tls_0.state;
        __assume(state != 0);
        tmp = Tuple::MakeUserVar(newnametab(state->field_dcc8->field_18, 6, size, 1, MEMPOOL_ZERO, 4, 0, 0));
    } else {
        tmp = Tuple::MakeTmpVar(dst->type);
        tmp->sym->field_b |= 4;
    }
    Tuple *found;
    Tuple *use = Tuple::FindUse(t, &found);
    Tuple::ReplaceDst(t, dst, tmp);
    Tuple *leaf = Tuple::UseLeaf(tmp);
    Tuple *old = *(Tuple *volatile *)&found;        // volatile: the size below stays in ecx until it is an argument
    if (old) {
        leaf->sym = SymMakeEquiv(leaf->sym, old->type, old->type.size(), 0);
        leaf->type = old->type;
        if (use)
            Tuple::ReplaceSrc(use, old, leaf);
        else {
            Tuple::InsertBefore(old, leaf);
            Tuple::Unlink(old);
            Tuple::Free(old);
        }
    }
}
