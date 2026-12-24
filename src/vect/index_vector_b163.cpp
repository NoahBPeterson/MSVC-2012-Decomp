// Is there an instruction for a vector of the loop's induction variable?
#include "statements_b163.h"

class VectorOpcodeTable {
public:
    bool exists(unsigned long key, TupleType type, int width, ISA_AVAILABILITY &isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
extern const TupleType g_103f38a0, g_103f38a8, g_103f38bc, g_103f38c0;

// @ 0x101a3e20 open
bool __fastcall sub_101a3e20(Tuple *leaf, Tuple *loop, int width, ISA_AVAILABILITY &isa)
{
    DoLoop *info = (DoLoop *)loop->field_3c;
    if (leaf != IvOf(info)) {
        if (!SymMask(leaf) || HasDef(leaf))
            return false;
        Tuple *def = leaf->prev;
        if (!def || !PrevOf(def) || KindOf(PrevOf(def)) != 0x1f || def != LoopOf(PrevOf(def))->iv || IvOf(info) != def)
            return false;
    }
    return vectorOpcodeTable.exists(0x56b, leaf->type, width, isa) &&
           (TupleType::EquivType(leaf->type, g_103f38a0) || TupleType::EquivType(leaf->type, g_103f38a8) ||
            TupleType::EquivType(leaf->type, g_103f38bc) || TupleType::EquivType(leaf->type, g_103f38c0));
}
