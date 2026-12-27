// build: ltcg
// Replaces a use of a renamed variable by its new name and loads the new name in front of it.
#include "context.h"
enum tagMEMPOOL { MEMPOOL_0 };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    void set_ssa_DefNo(unsigned value);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
enum SSA_CONTEXT { SSA_CONTEXT_2 = 2 };
void SsaOptPushDef(Tuple *t, SSA_CONTEXT context, Tuple *name, int hash);
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
};
extern const int Vex_Opcodes[];

// The body from src/tupleGetSet/operands.cpp: it leaves ecx alone.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}
// Invented: a second caller, so the link does not fold value == 0 into set_ssa_DefNo.
void SetDefNoElsewhere(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

// The body from src/tuple/builder_symbols.cpp: it leaves ecx alone.
__declspec(noinline) unsigned long MapOpcode(unsigned long opcode)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}
// Invented: a second caller, so the link does not fold opcode == 0x510 into MapOpcode.
unsigned long MapOpcodeElsewhere(unsigned long opcode)
{
    return MapOpcode(opcode);
}
// @ 0x10158400 forced frame align pad
Tuple *SsaRewriteRval(Tuple *t, Tuple *old, Tuple *name, int hash)
{
    Tuple *use = Tuple::Copy(name, MEMPOOL_0);
    use->set_ssa_DefNo(0);
    use->field_14 &= ~3;
    use->prev = name;
    Tuple::ReplaceAndUnlinkSrc(t, old, use);
    unsigned long opcode = 0x510;
    if (t->opcode == 0x512) {
        t->opcode = MapOpcode(0x510);
        opcode = 0x512;
    }
    Tuple *load = Tuple::MakeUnary(opcode, name->type, name, old, Tuple::InsertBefore, t);
    old->prev = load;
    SsaOptPushDef(load, SSA_CONTEXT_2, name, hash);
    return name;
}
