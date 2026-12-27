// build: ltcg
// SsaRewriteRval and SsaRewriteNonPhiLval. The whole-program link knows that Tuple::set_ssa_DefNo and MapOpcode leave ecx alone, so the
// callers keep the copied tuple and the opcode there over the calls. The two bodies are the real ones
// (tupleGetSet/operands.cpp, tuple/builder_symbols.cpp).
#include "context.h"
class Tuple;
struct tagBLOCK;
enum tagMEMPOOL { MEMPOOL_0 };
enum SSA_CONTEXT { SSA_CONTEXT_2 = 2 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    int field_c;                    // 0x0c
    TupleType type;                 // 0x10
    int field_14;                   // 0x14: the SSA definition number above two flag bits
    Tuple *ud_link;                 // 0x18

    void set_ssa_DefNo(unsigned value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *src, Tuple *with);
    static Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *dst, Tuple *with);
    static void InsertAfter(Tuple *t, Tuple *where);
    static void InsertBefore(Tuple *t, Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagMOD { char field_0[0x364]; unsigned char vex; };
extern const int Vex_Opcodes[];
int SsaRewriteAndStoreForward(Tuple *t, Tuple *dst, Tuple *def, int hash, Tuple **out);
void SsaOptPushDef(Tuple *t, SSA_CONTEXT context, Tuple *def, int hash);

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}

__declspec(noinline) unsigned long MapOpcode(unsigned long opcode)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}

// Other callers, so that the link does not fold the constants of SsaRewriteRval into the callees.
unsigned long SetDefNoElsewhere(Tuple *t, unsigned value, unsigned long opcode)
{
    t->set_ssa_DefNo(value);
    return MapOpcode(opcode);
}

// @ 0x101acf80 exact
Tuple *SsaRewriteNonPhiLval(Tuple *t, Tuple *dst, Tuple *def, int hash, Tuple **out)
{
    if (SsaRewriteAndStoreForward(t, dst, def, hash, out))
        return def;
    SsaOptPushDef(t, SSA_CONTEXT_2, def, hash);
    Tuple::ReplaceAndUnlinkDst(t, dst, def);
    Tuple *copy = Tuple::Copy(def, MEMPOOL_0);
    copy->set_ssa_DefNo(0);
    copy->field_14 &= ~3;
    copy->ud_link = def;
    dst->ud_link = Tuple::MakeUnary(0x510, dst->type, dst, copy, Tuple::InsertAfter, t);
    return def;
}
