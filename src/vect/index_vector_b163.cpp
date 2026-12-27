// Is there an instruction for a vector of the loop's induction variable?
#include "statements_b163.h"

class VectorOpcodeTable {
public:
    bool exists(unsigned long key, TupleType type, int width, ISA_AVAILABILITY &isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
extern const TupleType g_103f38bc;
extern TupleType g_103f38c0;
extern TupleType g_103f38a8;
extern TupleType g_103f38a0;

// The assumptions keep this test apart from the one in SymMask().
static __forceinline bool HasDefinition(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(kind < 32);
    int mask = (1 << kind) & 6;
    __assume(mask <= 6);
    return mask && leaf->sym->def;
}

// Each use loads the member again.
static __forceinline Tuple *IvAgain(DoLoop *info) { return *(Tuple *volatile *)&info->iv; }
static __forceinline Tuple *PrevAgain(Tuple *t) { return *(Tuple *volatile *)&t->prev; }

// @ 0x101a3e20 forced conv ?exists@VectorOpcodeTable@@QBE_NKVTupleType@@HAAW4ISA_AVAILABILITY@@@Z dead=0
bool __fastcall sub_101a3e20(Tuple *leaf, Tuple *loop, int width, ISA_AVAILABILITY &isa)
{
    DoLoop *info = (DoLoop *)loop->field_3c;
    Tuple *def;
    int found = 1;                 // an int, of which the low byte is returned: the original clears the whole register
    if (!((leaf == IvAgain(info) ||
           (SymMask(leaf) && !HasDefinition(leaf) && (def = leaf->prev) != 0 && PrevAgain(def) &&
            KindOf(PrevAgain(def)) == 0x1f && def == LoopOf(PrevAgain(def))->iv && IvAgain(info) == def)) &&
          vectorOpcodeTable.exists(0x56b, leaf->type, width, isa) &&
          (TupleType::EquivType(leaf->type, g_103f38a0) || TupleType::EquivType(leaf->type, g_103f38a8) ||
           TupleType::EquivType(leaf->type, g_103f38bc) || TupleType::EquivType(leaf->type, g_103f38c0))))
        found = 0;
    return (bool &)found;
}
