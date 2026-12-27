// storecombine.obj: swapping a store's src2 with its src1's definition.
#include "accessors.h"
#include "context.h"

CHECKED_READ(kind)
CHECKED_READ(regSym)
CHECKED_READ(bits)

extern const long long Opcode_dope[];
extern const unsigned long RegAttrib[];

class TupleType {
public:
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    union {
        unsigned bits;
        unsigned short low;         // the size, in the low 12 bits
    };
};

// The symbol of a register operand.
struct RegSym {
    char field_0[8];
    unsigned char kind;             // 0x08: 1 for a register
    char field_9[0x17];
    int reg;                        // 0x20, an index into RegAttrib
};

class Tuple {
public:
    static Tuple *UnlinkSrc(Tuple *t, Tuple *op);
    static Tuple *AppendSrc(Tuple *t, Tuple *op);

    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    char field_d[3];
    TupleType type;                 // 0x10
    unsigned bits;                  // 0x14: a number in the bits above the low two
    Tuple *prev;                    // 0x18
    char field_1c[0xc];
    RegSym *regSym;                 // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct SsaDefUses {
    int uses;
    int field_4;
    int field_8;
};

Tuple *PpSsaFindDef(Tuple *t, Tuple **def);
Tuple *PpSsaDefInRange(Tuple *def, Tuple *limit, Tuple *op);
int MscIsTupCopy(Tuple *t, int);
void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);
int MscIsMisAligned(Tuple *t, int size);
unsigned long LoMoveOpcode(TupleType type);
unsigned long MapOpcode(unsigned long opcode);

static __forceinline bool IsRegister(Tuple *t)
{
    return Read_kind(t) == 1 && Read_regSym(t) && Read_kind(Read_regSym(t)) == 1;
}

// The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int KindMask(Tuple *t, int kinds)
{
    int mask = (1 << Read_kind(t)) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10220330 forced frame align pad; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; cse L44#2 off; reg t501 edx
int PpSsaCanSwapSrc2WithSrc1Def(Tuple *t, int perform)
{
    if (!(Opcode_dope[t->opcode] & 0x1000))
        return 0;
    Tuple *src1 = t->src;
    Tuple *src2 = src1->next;
    if (!IsRegister(src1))
        return 0;
    if (!KindMask(src1, 6) && !KindMask(src1, 0x60))
        return 0;
    if (IsRegister(src1) && (RegAttrib[src1->regSym->reg] & 4))
        return 0;
    if (!src1->prev)
        return 0;

    Tuple *use;
    Tuple *def = PpSsaFindDef(src1, &use);
    if (!def)
        return 0;
    CContext *tls = &tlsContext;
    if (tls->uses[use->bits >> 2].uses != 1)
        return 0;
    if (!MscIsTupCopy(def, 0))
        return 0;
    if (PpSsaDefInRange(def, t->prev, def->src))
        return 0;
    if (PpSsaDefInRange(def, t->prev, src2))
        return 0;
    if (perform) {
        SsaRemoveAllUses(def);
        SsaRemoveAllUses(t);
        Tuple *second = t->src->next;
        Tuple::UnlinkSrc(t, second);
        Tuple *copied = def->src;
        Tuple::UnlinkSrc(def, copied);
        Tuple::AppendSrc(def, second);
        Tuple::AppendSrc(t, copied);
        SsaAddAllUses(def);
        SsaAddAllUses(t);

        Tuple *moved = def->src;
        if (!IsRegister(moved)) {
            unsigned long opcode;
            if (moved->type.Size() >= 0x10)
                opcode = MscIsMisAligned(moved, moved->type.low & 0xfff) ? 0x15f : 0x13d;
            else
                opcode = LoMoveOpcode(moved->type);
            def->opcode = MapOpcode(opcode);
        }
    }
    return 1;
}
