// Lowering: the return value goes into its register.
class TupleType {
public:
    unsigned bits;                 // bits 0..11: the size in bytes, bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    char field_0[0x20];
    unsigned long number;          // 0x20
    char field_24[0x40];
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    char field_d[3];
    TupleType type;                // 0x10
    char field_14[8];
    unsigned operandFlags;         // 0x1c
    char field_20[0x10];
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34

    static Tuple *MakePhysReg(unsigned long number, TupleType type);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void InsertAfter(Tuple *, Tuple *);
};

tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);
unsigned long LoMOVorLEA(Tuple *t);

// The three 8-byte vector types that live in the MMX registers.
extern const TupleType g_103e8184, g_103e8188, g_103e818c;

struct ThreadState {
    char field_0[0x113ec];
    tagSYM *registers;             // 0x113f4 of the thread's block: the register symbols, by number
    char field_113f0[0x2bc];
    unsigned long returnRegister;  // 0x116b4 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;

static __forceinline tagSYM *Registers()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->registers;
}

static __forceinline void SetReturnRegister(unsigned long number)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    state->returnRegister = number;
}

static __forceinline bool IsXmmType(const TupleType &type)
{
    return type.BaseType() == 12 && type.Size() <= 16 || type.BaseType() == 13 && type.Size() <= 16
        || type.BaseType() == 14 && type.Size() <= 16;
}

static __forceinline bool IsMmxType(const TupleType &type)
{
    return type.bits == g_103e8184.bits || type.bits == g_103e8188.bits || type.bits == g_103e818c.bits;
}

// @ 0x1018d940 forced 0,2,4,7,8,9,10,12,15,14,17,18,19,20,24,25,21,23,13,11,16,22/1,3,5,6; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _state$1#2 ecx; reg _state$1#1 ecx
Tuple *LoReturn(Tuple *t)
{
    TupleType type = t->type;
    unsigned long number;
    if (IsXmmType(t->type))
        number = 0x90;
    else if (IsMmxType(t->type))
        number = 0x70;
    else if (t->type.BaseType() == 15)
        number = 1;
    else if (t->type.BaseType() == 5)
        number = RegGetSubReg(&Registers()[0x140], (t->type.bits & 0xfff) * 8, 0)->number;
    else
        number = RegGetSubReg(&Registers()[1], (t->type.bits & 0xfff) * 8, 0)->number;
    SetReturnRegister(number);

    Tuple *move = Tuple::MakeUnary(LoMOVorLEA(t->src), type, Tuple::MakePhysReg(number, type), t->src,
                                   Tuple::InsertAfter, t);
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        Tuple::AppendDst(move, dst);
    for (Tuple *src = t->src->next; src; src = src->next) {
        if (!(src->operandFlags & 0x80))
            Tuple::AppendSrc(move, src);
    }
    Tuple::Remove(t, 1);
    return move;
}
