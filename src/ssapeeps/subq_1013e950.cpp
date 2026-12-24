// Replaces the memory operand leaf of t by a register that provably holds the same value.
#include <intrin.h>
struct tagBLOCK;
struct tagSYM {
    char field_0[8];
    unsigned char storage;          // 0x08: 1 is a register
    char field_9[0x17];
    unsigned reg;                   // 0x20: register number
    unsigned field_24;              // 0x24
    long offset;                    // 0x28
};
enum tagMEMPOOL { MEMPOOL_0 };

class TupleType {
public:
    unsigned bits;                  // bits 0..11: the size; bits 12..16: the base type

    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14: the SSA definition number above two flag bits
    Tuple *ud_link;                 // 0x18
    unsigned flags;                 // 0x1c
    char field_20[4];
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    void set_ssa_DefNo(unsigned value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

// The state of the thread.
struct ThreadState {
    char field_0[0x11cd0];
    Tuple **def_tuples;             // 0x11cd0: by definition number
};
extern __declspec(thread) ThreadState tls_0;

extern const unsigned long RegAttrib[];
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;

int MscCanReplaceMemWithReg(Tuple *t, Tuple *leaf, tagSYM *reg, int);
// Ignores its first argument.
int CleanSsaProveDef1Eq2(unsigned, unsigned width, unsigned def1, unsigned def2);
unsigned long MdmFixMovOpcode(Tuple *t, Tuple *dst, Tuple *src);
unsigned long MapOpcode(unsigned long opcode);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *with);

// The real body (ssapeepscommon/definitions.cpp): the caller then knows that the address of its local does not escape.
__declspec(noinline) Tuple *PpSsaFindDef(Tuple *use, Tuple **definition)
{
    Tuple *def = use->ud_link;
    *definition = def;
    if (def) {
        int tag = def->field_14 & 3;
        __assume(tag <= 3);
        if ((unsigned char)tag == 2)
            return def->ud_link;
    }
    return 0;
}

// The assertion keeps the original's second shift: without it c2 shifts once for both masks.
static __forceinline unsigned char KindOf(Tuple *leaf)
{
    __assume(leaf != 0);
    return leaf->kind;
}

// Whether the kind is one of those in the mask. The mask is kept in a local: the original tests it with an `and`.
static __forceinline int KindIn(Tuple *leaf, int kinds)
{
    int mask = (1 << KindOf(leaf)) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Whether the leaf takes part in SSA and has a definition. A register with attribute 4 never does.
static __forceinline int IsDefined(Tuple *leaf)
{
    if (!KindIn(leaf, 6) && !KindIn(leaf, 0x60))
        return 0;
    if (KindOf(leaf) == 1 && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->reg] & 4))
        return 0;
    if (!leaf->ud_link)
        return 0;
    return 1;
}

// Whether a value of the type fits an XMM register as it is. One expression: with an `if` for each kind c2 merges the
// three size tests.
static __forceinline int TypeFits(const TupleType &type, unsigned base)
{
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368) || (base == 0xc && type.Size() <= 0x10) ||
        (base == 0xd && type.Size() <= 0x10) || (base == 0xe && type.Size() <= 0x10);
}

// @ 0x1013e950 forced 0,3,4,5,6,1,2,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,37,35,36/38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55; lines docs/forced/1013e950.txt
int CleanSsaMdSubstMem(Tuple *t, tagBLOCK *, Tuple *leaf, unsigned *defs)
{
    if (leaf->flags & 0x100)
        return 0;
    if (!MscCanReplaceMemWithReg(t, leaf, 0, 1))
        return 0;
    if (!IsDefined(leaf))
        return 0;
    Tuple *instr;
    unsigned number;
    {                                       // def shares its stack slot with reg below
        Tuple *def;
        instr = PpSsaFindDef(leaf, &def);
        number = def->field_14 >> 2;
    }
    if (tls_0.def_tuples[number]->sym->offset != leaf->sym->offset)
        return 0;
    for (int i = 0; i < 0x21; i++) {
        unsigned other = defs[i];
        if (other == 0xffffffff || other == 0)
            continue;
        if (!CleanSsaProveDef1Eq2(other, leaf->type.Size(), other, number))
            continue;
        Tuple *reg = tls_0.def_tuples[other];
        unsigned leafBase = leaf->type.BaseType();
        int leafIsFloat = leafBase == 5;
        unsigned regBase = reg->type.BaseType();
        if (leafIsFloat != (regBase == 5) || TypeFits(leaf->type, leafBase) != TypeFits(reg->type, regBase)) {
            unsigned long opcode = MdmFixMovOpcode(t, leaf, instr);
            if (opcode == 0x4f6)
                return 0;
            t->opcode = MapOpcode(opcode);
        }
        Tuple *copy = Tuple::Copy(reg, MEMPOOL_0);
        copy->field_14 &= ~3;
        copy->set_ssa_DefNo(0);
        copy->ud_link = tls_0.def_tuples[other];
        PpSsaTupReplaceSrc(t, leaf, copy);
        return 1;
    }
    return 0;
}
