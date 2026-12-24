enum TyBaseType { TY_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0, TY_ALIGN_8 = 8 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static __forceinline TupleType Make(TyBaseType base, unsigned short size)
    {
        TupleType type;
        type.Init(base, size, TY_ALIGN_DEFAULT);
        return TupleType(type);                         // a copy, which can live in a register
    }
private:
    void __thiscall Init(TyBaseType, unsigned short, TyFEAlign);
};

// The record holding the register number.
struct RegInfo {
    char field_0[0x20];
    unsigned number;                // +0x20
};

struct tagSYM {
    char field_0[8];
    unsigned char opcode;           // +8
    char pad[3];
    RegInfo *info;                  // +0xc
    char field_10[0x54];            // +0x10
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;    // 0x0c
    char field_d[3];
    TupleType type;                 // 0x10
    char field_14[0x14];
    tagSYM *reg;                    // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

unsigned long MapOpcode(unsigned long op);
tagSYM *RegGetSubReg(tagSYM *base, int bits, int offset);
Tuple *SzoRetypeLeaf(Tuple *t, TupleType type, int flag);

struct CompilerState {
    char field_0[0x113ec];
    tagSYM *registers;              // 0x113f4 of the thread's block: the register symbols, by number
};
extern __declspec(thread) CompilerState tls_8;

// The assertion after the read keeps the number a value of its own, read before the table's address.
static __forceinline unsigned NumberOf(tagSYM *reg)
{
    unsigned number = reg->info->number;
    __assume(reg != 0);
    return number;
}

// The symbol of a register, by its number.
static __forceinline tagSYM *RegisterSymbol(unsigned number)
{
    CompilerState *state = &tls_8;
    __assume(state != 0);
    return &state->registers[number];
}

// Changes a move into an eight-byte sign or zero extension from the four-byte register.
// @ 0x101add10 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad
void PpSsaExtendMov(Tuple *t)
{
    t->opcode = MapOpcode(0x161);
    TupleType type = TupleType::Make((TyBaseType)((t->type.bits >> 12) & 0x1f), 8);
    Tuple *dst = t->dst;
    unsigned number = NumberOf(dst->reg);
    t->type = type;
    dst->reg = RegGetSubReg(RegisterSymbol(number), 0x40, 0);
    SzoRetypeLeaf(t->dst, type, 0);
}
