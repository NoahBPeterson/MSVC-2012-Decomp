// Lowering: picking the instruction opcode for a move.
class TupleType {
public:
    unsigned bits;                 // bits 0..11: the size in bytes, bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

extern const int Vex_Opcodes[];

struct MachineOptions {
    char field_0[0x364];
    unsigned char useVex;          // 0x364
};
struct ThreadState {
    char field_0[0x848];
    MachineOptions *options;       // 0x850 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;

static __forceinline unsigned long MapVex(unsigned long op)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->options->useVex)
        op = Vex_Opcodes[op];
    return op;
}

// @ 0x10147070 forced 0,1,2,3,4,5,29,25,26,28,19,20,7,8,21,17,14,15,9,10,22,23,16,18,11,12,13,24/6,27; reg t169 eax
unsigned long LoMoveOpcode(TupleType type)
{
    unsigned long op;
    switch (type.BaseType()) {
    case 5:
        if (type.Size() == 4)
            op = 0x159;
        else
            op = 0x154;
        break;
    case 12:
        if ((type.bits & 0xfff) == 0x10)
            op = 0x13d;
        else if ((type.bits & 0xfff) == 8)
            op = 0x154;
        else if ((type.bits & 0xfff) == 4)
            op = 0x159;
        else
            return 0x327;
        break;
    case 13:
        if ((type.bits & 0xfff) == 0x10)
            op = 0x13c;
        else if ((type.bits & 0xfff) == 8)
            op = 0x154;
        else
            return 0x326;
        break;
    case 14:
        if ((type.bits & 0xfff) == 0x10)
            op = 0x142;
        else if ((type.bits & 0xfff) == 4)
            op = 0x13e;
        else if ((type.bits & 0xfff) == 8)
            op = 0x151;
        else
            return 0x32a;
        break;
    case 15:
        if (type.Size() != 4)
            op = 0x151;
        else
            op = 0x13e;
        return op;
    default:
        return 0x13b;
    }
    return MapVex(op);
}

// @ 0x10153950 forced 0,1,2,3,4,5,24,20,21,23,15,17,19,10,11,16,18,22/6,7,8,9,12,14,13; reg t151 eax
unsigned long LoUnalignedMoveOpcode(TupleType type)
{
    unsigned long op;
    switch (type.BaseType()) {
    case 5:
        if (type.Size() == 4)
            op = 0x159;
        else
            op = 0x154;
        break;
    case 12:
        if (type.Size() == 0x20)
            return 0x345;
        if ((type.bits & 0xfff) == 4)
            return 0x159;
        return (type.bits & 0xfff) != 8 ? 0x15f : 0x154;
    case 13:
        if ((type.bits & 0xfff) == 0x10)
            op = 0x15e;
        else if ((type.bits & 0xfff) == 8)
            op = 0x154;
        else
            return 0x344;
        break;
    case 14:
        if (type.Size() == 0x20)
            return 0x32b;
        op = 0x143;
        break;
    case 15:
        if (type.Size() != 4)
            op = 0x151;
        else
            op = 0x13e;
        return op;
    default:
        return 0x13b;
    }
    return MapVex(op);
}
