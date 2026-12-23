// The code before an unrolled reduction loop (lur.obj): every partial result starts as zero, in front of the loop.
struct s_realt { int words[3]; };
extern s_realt Flzero;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    unsigned char field_14[0x30 - 0x14];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeFloatConst(TupleType type, s_realt *value);
    static void InsertBefore(Tuple *where, Tuple *t);
};

// A reduction of the loop.
struct Reduction {
    unsigned char field_0[4];
    Tuple *instr;                   // 0x04
    unsigned char field_8[4];
    Reduction *next;                // 0x0c
};

struct tagLUR {
    unsigned char field_0[0x58];
    Reduction *reductions;          // 0x58
};

struct tagBLOCK;
struct tagLOOP {
    unsigned char field_0[0x10];
    tagBLOCK *landingPad;           // 0x10
    unsigned char field_14[0x40 - 0x14];
    tagLUR *lur;                    // 0x40
};

struct tagBLOCK {
    unsigned char field_0[0x20];
    Tuple *last;                    // 0x20
};

// A partial result of a reduction, one for each copy of the loop's body.
struct PartialResult {
    Tuple *tuple;                   // 0x00
    char field_4[4];                // 0x04
    PartialResult *next;            // 0x08
};

// The thread's state from offset 8 on.
struct LurThreadState {
    char field_0[0xf054];
    PartialResult *partials[1];     // 0xf054: the partial results, by the reduction's place in the loop's list
};
extern __declspec(thread) LurThreadState tls_8;

// The assumption makes c2 read the type again for the constant.
static __forceinline unsigned TypeBits(Tuple *t)
{
    __assume(t != 0);
    return t->type.bits;
}

// @ 0x101b2b10 forced 0,1,2,3,4,6,7,8,9,10/5; frame align pad
void __fastcall LurInitialReductionCode(tagLOOP *loop)
{
    int i = 0;
    for (Reduction *r = loop->lur->reductions; r; i++, r = r->next) {
        LurThreadState *state = &tls_8;
        Tuple *instr = r->instr;
        for (PartialResult *p = state->partials[i]; p; p = p->next) {
            Tuple *dst = instr->dst;
            Tuple *zero = (TypeBits(instr->dst) & 0x1f000) == 0x5000 ? Tuple::MakeFloatConst(dst->type, &Flzero)
                                                                     : Tuple::MakeIntConst(dst->type, 0);
            dst = instr->dst;
            Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(p->tuple, MEMPOOL_DEFAULT), zero,
                             Tuple::InsertBefore, loop->landingPad->last);
        }
    }
}
