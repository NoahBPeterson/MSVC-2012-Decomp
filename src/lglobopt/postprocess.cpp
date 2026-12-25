// Converting a floating-point tuple's register operand after global optimisation.
struct tagSYM { char pad_0[0x20]; unsigned field_20; };
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    int opcode;                                        // 0x08
    unsigned char kind, flags, field_e, condition;     // 0x0c
    unsigned int type;                                 // 0x10: low 12 bits are the operand type
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    tagBLOCK *block;                                   // 0x1c
    unsigned short line, field_22;                     // 0x20
    int field_24;                                      // 0x24
    int field_28;                                      // 0x28: a register operand's symbol
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34

    static Tuple *__fastcall MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static Tuple *__fastcall UseLeaf(Tuple *);
    static Tuple *__fastcall InsertSrc2(Tuple *, Tuple *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
};

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
extern TupleType g_103fa2bc, g_103fa2b8;

// The symbol of a register operand. The assertion is invented: with it, the operand is loaded into the original's
// register.
static __forceinline tagSYM *RegOf(Tuple *t)
{
    tagSYM *reg = (tagSYM *)t->field_28;
    __assume(reg != 0);
    return reg;
}

// @ 0x1019ee90 exact
void __fastcall LgoPostProcess(Tuple *t)
{
    TupleType *ptype = &g_103fa2bc;
    if (((unsigned short)t->dst->type & 0xfff) != 8)
        ptype = &g_103fa2b8;
    TupleType type = *ptype;
    Tuple *phys = Tuple::MakePhysReg(
        MscGetCorrespondingXMMRegister(RegOf(t->dst), 0)->field_20,
        type);
    Tuple::MakeBinary(0x2b7, type, phys, phys, phys, Tuple::InsertBefore, t);
    Tuple::InsertSrc2(t, Tuple::UseLeaf(phys));
}
