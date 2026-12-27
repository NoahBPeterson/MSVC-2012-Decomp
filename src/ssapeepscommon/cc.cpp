class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    union { Tuple *prev; Tuple *ud_link; }; // 0x18
    void *block;                    // 0x1c
    unsigned field_20;              // 0x20
    unsigned char field_24;         // 0x24
    unsigned char field_26;         // 0x25
    unsigned char field_27;         // 0x26
    unsigned char field_28;         // 0x27
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    void __thiscall set_ssa_DefNo(unsigned value);
    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *leaf);
};

extern TupleType g_103fa2d8;
unsigned __fastcall SsaAddForwardEdge();

// @ 0x1008ee60 forced frame align pad
void __fastcall PpAddCcDst(Tuple *inst)
{
    TupleType type = *(TupleType *)&g_103fa2d8.bits;
    Tuple *reg = Tuple::MakePhysReg(0x161, type);
    Tuple *dst = Tuple::AppendDst(inst, reg);
    unsigned edge = SsaAddForwardEdge();
    dst->set_ssa_DefNo(edge);
    dst->field_14 = (dst->field_14 & ~1u) | 2;
    dst->ud_link = inst;
}
