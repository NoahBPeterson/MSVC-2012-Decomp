// build: ltcg
// RdrEmitPostList: puts the top of the reader's stack, copied if it has to be, and its post list into the code
// (reader.obj).

struct tagSYMBOL;
class ValidateNoWorkerWrite;

template <class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// ---- shared back-end types ----

struct tagSYM;
struct tagSYMTAB;

class TupleType {
public:
    unsigned bits;                                  // 0x00: bits 0..11 the size, 12..16 the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    explicit TupleType(unsigned value) : bits(value) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                         // 0x22
    tagSYM *sym;                                    // 0x24
    tagSYM *reg;                                    // 0x28
    void *field_2c;                                 // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c

    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    static Tuple *__fastcall MakeTmpVar(TupleType);
    static Tuple *__fastcall MakeTmpReg(TupleType);
    static Tuple *__fastcall MakeUserVar(tagSYMBOL *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static void __fastcall InsertListAfter(Tuple *, Tuple *);
    static void __fastcall InsertListAfter(Tuple *, Tuple *, Tuple *);
    static int __fastcall HasVolatile(Tuple *);
};

struct tagSYM {
    char field_0[8];                                // 0x00
    unsigned char field_8;                          // 0x08
    char field_9[2];                                // 0x09
    unsigned char field_b;                          // 0x0b
    char field_c[0xc];                              // 0x0c
    Tuple *definition;                              // 0x18
    char field_1c[4];                               // 0x1c
    int field_20;                                  // 0x20
};

struct tagNODE {
    int opcode;                                     // 0x00
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // 0x00
    char field_4[4];                                // 0x04
    Tuple *tail;                                    // 0x08
    char field_c[0x0c];                             // 0x0c
    tagTUPSTACK *postList;                          // 0x18
};

struct tagSYMTAB {
    char field_0[0x18];                             // 0x00
    tagSYMTAB *field_18;                            // 0x18
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

extern TupleType g_103ea4cc, g_103ea4bc;

// The compiler's per-thread state, at its offsets in the thread's block.
struct ThreadState {
    char field_0[0xdcd0];                           // 0x0000
    tagSYMTAB *field_dcd0;                          // 0xdcd0
    char field_dcd4[0xdce0 - 0xdcd4];               // 0xdcd4
    int field_dce0;                                 // 0xdce0
    char field_dce4[0xdcf4 - 0xdce4];               // 0xdce4
    int field_dcf4;                                 // 0xdcf4
    char field_dcf8[0xdd44 - 0xdcf8];               // 0xdcf8
    int field_dd44;                                 // 0xdd44
    char field_dd48[0x123f4 - 0xdd48];              // 0xdd48
    int field_123f4;                                // 0x123f4
};
__declspec(thread) ThreadState tls_0;

tagSYMBOL *__fastcall newnametab(tagSYMTAB *, unsigned int, long, unsigned short, tagMEMPOOL, int,
                                unsigned long, unsigned char);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void __fastcall RdrAppendPostList(tagTUPSTACK *);
void __fastcall RdrMoveCmpToBranch(Tuple *, tagTUPSTACK *);

// A stand-in for the real body (0x1008c880), which is in subq_1008c880.cpp. All that the link has to see is that the
// pointer is not kept, so that the caller's variable is dead afterwards and its stack slot is used again.
__declspec(noinline) unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **stack)
{
    *stack = (*stack)->next;
    return 1;
}

static __forceinline unsigned BaseTypeOf(unsigned bits) { return (bits >> 12) & 0x1f; }

static __forceinline unsigned WideSizeOf(unsigned bits) { unsigned size = bits & 0xfff; __assume(bits != 0); return size; }

// Is the size, not 0, one that a register can hold: 1, 2, 4 or 8 bytes?
static __forceinline int IsRegisterSize(unsigned bits, unsigned size, unsigned short limit)
{
    if ((unsigned short)size > limit)
        return 0;
    unsigned value = WideSizeOf(bits);
    if (value & (value - 1))
        return 0;
    if (tls_0.field_123f4 != 0)
        return 0;
    return 1;
}

static __forceinline unsigned KindBits(Tuple *t, unsigned kinds)
{
    unsigned mask = (1 << t->kind) & kinds;
    __assume(t != 0);
    return mask;
}

// @ 0x1016c9d0 forced 0,1,2,4,5,6,7,8,9,10,11,12,13,14,15,20,21,22,44,45,46,51,52,3,47,48,49,50/16,17,18,19,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43; reg _s$1 ebx; reg _t$1 edi; prio _copy$1 last; prio _block$1 last; cse L33#1 off; cse L33#2 off; reg _bits$1 esi; cse L36#1 off; cse L47#1 off; frame align pad; cjoin _block$1$3050 _top$2766; cjoin _copy$1$3053 _top$2766; reg t675 esi; reg t715 eax; order 25 10 < 9
void __fastcall RdrEmitPostList(tagTUPSTACK **stack, tagNODE *node)
{
    tagTUPSTACK *top = *stack;
    tagTUPSTACK *s = top;
    int flag = 0;
    if (!tls_0.field_dce0 && (node->opcode == 0x38 || node->opcode == 0x39)) {
        RdrGetCondCode(&top);
        s = top;
        flag = 1;
    }
    Tuple *t = RdrTopStackDst(s, flag, g_103ea4cc);
    if (tls_0.field_dce0 || node->opcode == 0xbd || node->opcode == 0x41 || node->opcode == 0x3b ||
        node->opcode == 0x3e || node->opcode == 0x40) {
        if (!(KindBits(t, 6) && t->sym->field_8 == 3) || t->sym->definition != 0) {
            if (t->type.BaseType() == 6 || t->type.BaseType() == 7) {
                Tuple *block = Tuple::MakeUserVar(newnametab(tls_0.field_dcd0->field_18, 6, t->type.size(), 1,
                                                            MEMPOOL_ZERO, 4, 0, 0));
                unsigned long opcode = tls_0.field_dd44 ? 0x525 : (Tuple::HasVolatile(t) ? 0x527 : 0x525);
                s->tail = Tuple::MakeMbUnary(opcode, t->type, block, t,
                                             Tuple::MakeIntConst(g_103ea4bc, t->type.size()),
                                             Tuple::InsertListAfter, s->tail);
                t = block;
            } else {
                Tuple *copy = Tuple::MakeTmpVar(t->type);
                copy->sym->field_b |= 4;
                s->tail = Tuple::MakeUnary(0x510, t->type, copy, t, Tuple::InsertListAfter, s->tail);
                t = copy;
            }
        }
    }
    if (!(KindBits(t, 6) && t->sym->field_8 == 3)) {
        unsigned bits = t->type.bits;
        if (BaseTypeOf(bits) == 6 || BaseTypeOf(bits) == 7) {
            unsigned base = BaseTypeOf(bits);
            unsigned size;
            Tuple *block;
            if ((base == 6 || base == 7) && (size = bits & 0xfff) != 0 && IsRegisterSize(bits, size, 8)) {
                block = Tuple::MakeTmpReg(TupleType(bits));
            } else {
                size = bits & 0xfff;
                block = Tuple::MakeUserVar(newnametab(tls_0.field_dcd0->field_18, 6, (unsigned short)size, 1,
                                                      MEMPOOL_ZERO, 4, 0, 0));
            }
            Tuple *move = Tuple::MakeMbUnary(0x525, TupleType(bits), block, t,
                                             Tuple::MakeIntConst(g_103ea4bc, t->type.size()),
                                             Tuple::InsertListAfter, s->tail);
            t = move->dst;
            if ((base == 6 || base == 7) && (unsigned short)size != 0 && IsRegisterSize(bits, size, 8))
                t->sym->definition = move;
            s->tail = move;
        } else {
            Tuple *move = Tuple::MakeTmpUnary(0x510, TupleType(bits), t, Tuple::InsertListAfter, s->tail);
            s->tail = move;
            t = move->dst;
        }
    }
    RdrAppendPostList(s);
    if ((1 << t->kind) & 6) {
        Tuple *definition = t->sym->definition;
        if (definition && definition->opcode == 0x53d && (!tls_0.field_dcf4 || FWvmSafe.value)) {
            RdrMoveCmpToBranch(definition, s);
            return;
        }
    }
    Tuple::InsertListAfter(s->tail, t, 0);
    s->tail = t;
}
