// The code after a loop whose reductions were split over its unrolled copies (lur.obj): the partial results are added up,
// and the sum is moved into the reduction's own destination.

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertAfter(Tuple *where, Tuple *t);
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

struct tagLOOP {
    unsigned char field_0[0x40];
    tagLUR *lur;                    // 0x40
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

// @ 0x101b1120 forced frame align pad
void __fastcall LurFinalReductionCode(tagLOOP *loop, Tuple *where)
{
    int i = 0;
    for (Reduction *r = loop->lur->reductions; r; i++, r = r->next) {
        LurThreadState *state = &tls_8;
        Tuple *dst = r->instr->dst;
        PartialResult *p = state->partials[i];
        Tuple *sum = Tuple::MakeTmpBinary(0x52c, dst->type, Tuple::Copy(dst, MEMPOOL_DEFAULT),
                                          Tuple::Copy(p->tuple, MEMPOOL_DEFAULT), Tuple::InsertAfter, where);
        for (p = p->next; p; p = p->next) {
            Tuple *partialSum = sum->dst;
            sum = Tuple::MakeTmpBinary(0x52c, dst->type, Tuple::Copy(partialSum, MEMPOOL_DEFAULT),
                                       Tuple::Copy(p->tuple, MEMPOOL_DEFAULT), Tuple::InsertAfter, sum);
        }
        Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(dst, MEMPOOL_DEFAULT),
                         Tuple::Copy(sum->dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, sum);
    }
}
