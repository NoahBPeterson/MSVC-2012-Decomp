// Lowering: build the remainder of a division.
class TupleType {
public:
    unsigned bits;                 // bits 0..11: the size in bytes, bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { unsigned short s = bits; __assume(this != 0); return s & 0xfff; }
};

struct tagSYM { char field_0[0x64]; };

class Tuple {
public:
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

    static Tuple *MakeReg(unsigned long opcode, TupleType type, tagSYM *sym, tagSYM *reg);
};

int LoDivBody(Tuple *t, Tuple **out);
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);

struct ThreadState {
    char field_0[0x113ec];
    tagSYM *registers;             // 0x113f4 of the thread's block: the register symbols, by number
};
extern __declspec(thread) ThreadState tls_8;

static __forceinline tagSYM *Registers()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->registers;
}

// @ 0x1014d410 forced 0,2,4,5,6,1/3; reg s23 eax; reg _state$1#2 ecx
Tuple *LoRem(Tuple *t)
{
    Tuple *quotient;
    TupleType type = t->type;
    if (LoDivBody(t, &quotient))
        return quotient;

    // The remainder is left in edx, for a byte in ah.
    tagSYM *reg;
    if (type.Size() == 1)
        reg = &Registers()[49];
    else
        reg = RegGetSubReg(&Registers()[1], type.Size() * 8, 0);
    Tuple *dst = Tuple::MakeReg(0x4fb, type, reg, reg);
    dst->next = t->dst;
    t->dst = dst;
    dst->operandFlags |= 0x40;
    return t;
}
