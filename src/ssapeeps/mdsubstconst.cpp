// build: ltcg
// CleanSsaMdSubstConst relies on what the whole-program link knows of its callees: Tuple::set_ssa_DefNo leaves ecx alone,
// and MdmCanReplaceImmedWithReg and PpSsaMdSubstWorthIt do not read their last argument. set_ssa_DefNo is the real body
// (tupleGetSet/operands.cpp); the other two are short stand-ins that read what the real ones read first.
struct tagBLOCK;
struct tagSYM { char field_0[0x14]; };
enum tagMEMPOOL { MEMPOOL_0 };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned type;                  // 0x10
    unsigned field_14;              // 0x14: the SSA definition number above two flag bits
    Tuple *ud_link;                 // 0x18
    unsigned field_1c;              // 0x1c
    char pad_20[8];
    tagSYM *reg;                    // 0x28
    char pad_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    void set_ssa_DefNo(unsigned value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

// The state of the thread; its start is where the link of this file puts it.
struct ThreadState {
    char field_30[0x113f4 - 0x30];
    tagSYM *registers;              // 0x113f4
    char field_113f8[0x11cd0 - 0x113f8];
    Tuple **def_tuples;             // 0x11cd0: by definition number
    char field_11cd4[0x123e8 - 0x11cd4];
    unsigned *def_values;           // 0x123e8: by definition number
};
extern __declspec(thread) ThreadState tls_30;

int CleanSsaProveDef1EqLeaf(unsigned def1, unsigned type, unsigned def2, Tuple *leaf);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *with);

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}

__declspec(noinline) int MdmCanReplaceImmedWithReg(Tuple *t, Tuple *imm, tagSYM *)
{
    unsigned op = t->opcode;
    if (op == 0 || op >= 0x4f5 || (imm->field_1c & 0x80))
        return 0;
    if (op == 0x2c0)
        return t->dst->kind != 1 || t->dst->reg != tls_30.registers + 25;
    return 1;
}

__declspec(noinline) int PpSsaMdSubstWorthIt(Tuple *t, Tuple *)
{
    return t->dst != 0 && ((1 << t->dst->kind) & 0x66) != 0;
}

// Another caller, so that the link does not fold the constant into the callee.
void SetDefNoElsewhere(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

// @ 0x1013f7e0 forced 0,1,7,8,10,11,2,3,6,4,5,9
int CleanSsaMdSubstConst(Tuple *t, tagBLOCK *, Tuple *src, unsigned *defs)
{
    for (int i = 0; i < 0x21; i++) {
        unsigned def = defs[i];
        if (def == 0xffffffff || def == 0)
            continue;
        unsigned short type = (unsigned short)src->type & 0xfff;
        if (!CleanSsaProveDef1EqLeaf(tls_30.def_values[def], type, def, src))
            continue;
        Tuple *reg = tls_30.def_tuples[def];
        if (MdmCanReplaceImmedWithReg(t, src, (tagSYM *)reg) && PpSsaMdSubstWorthIt(t, src)) {
            Tuple *copy = Tuple::Copy(reg, MEMPOOL_0);
            copy->field_14 &= ~3;
            copy->set_ssa_DefNo(0);
            copy->ud_link = reg;
            PpSsaTupReplaceSrc(t, src, copy);
            return 1;
        }
    }
    return 0;
}
