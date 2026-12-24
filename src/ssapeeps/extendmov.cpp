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

// Changes a move into an eight-byte sign or zero extension from the four-byte register.
// @ 0x101add10 open 84% regalloc: the original keeps t in [ebp-4] and gives ebx to dst, edi to the register symbol; Init ignores its last argument (conv dead=3)
void PpSsaExtendMov(Tuple *t)
{
    Tuple *dst;
    TupleType type;
    t->opcode = MapOpcode(0x161);
    type = TupleType::Make((TyBaseType)((t->type.bits >> 12) & 0x1f), 8);
    dst = t->dst;
    t->type = type;
    CompilerState *state = &tls_8;
    __assume(state != 0);
    dst->reg = RegGetSubReg(&state->registers[dst->reg->info->number], 0x40, 0);
    SzoRetypeLeaf(t->dst, type, 0);
}
