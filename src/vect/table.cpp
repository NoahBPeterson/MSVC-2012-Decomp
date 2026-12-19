// build: ltcg
// The vectorizer's table of opcodes: whether there is code for a tuple type.
#include "tuple.h"

enum ISA_AVAILABILITY { ISA_NONE = 0 };

class VectorOpcodeTable {
public:
    bool exists(unsigned long key, TupleType type, int x, ISA_AVAILABILITY &isa) const;
    bool exists(unsigned long key, TupleType type, TupleType type2, int x, ISA_AVAILABILITY &isa) const;
private:
    // What one opcode key stands for: its code, the type information each of the two types must have, the
    // value it is written for, and the instruction set it needs (none: 0).
    struct opcode_data_t {
        unsigned long key;                          // +0
        unsigned short code;                        // +4
        unsigned short pad_6;
        int type;                                   // +8: the information `type` must have
        int type2;                                  // +0xc: the information `type2` must have
        int x;                                      // +0x10
        ISA_AVAILABILITY isa;                       // +0x14
    };

    // A table: by key, the first of the entries of that key. The entries of a key follow each other.
    opcode_data_t *byKey[1];

    enum vdtypeinfo_t { VD_0 };
    static bool MatchType(TupleType type, vdtypeinfo_t info);
    unsigned short lookup(unsigned long key, TupleType type, TupleType type2, int x, ISA_AVAILABILITY &isa) const;
};

// The vectorizer's table proper.
extern const VectorOpcodeTable vectorOpcodeTable;

// Is there code for the key with this tuple type?
// @ 0x10174ca0 exact
bool VectorOpcodeTable::exists(unsigned long key, TupleType type, int x, ISA_AVAILABILITY &isa) const
{
    return exists(key, type, type, x, isa);
}

// The same with the type given twice: what the table finds for it decides, and the code 0 says there is
// none.
// @ 0x10174cd0 open 90%
bool VectorOpcodeTable::exists(unsigned long key, TupleType type, TupleType type2, int x, ISA_AVAILABILITY &isa) const
{
    unsigned short none = 0;
    return lookup(key, type, type2, x, isa) != none;
}

// The lookup, whose marker is in src/vect_opcode/table.cpp: this file is built on its own, and the
// whole-program link must see the lookup's body here as well, as the original's did: the callers then use
// ecx as a scratch register instead of keeping `this` in it for the call.
unsigned short VectorOpcodeTable::lookup(unsigned long key, TupleType type, TupleType type2, int x, ISA_AVAILABILITY &isa) const
{
    unsigned short code = 0;
    opcode_data_t *e = vectorOpcodeTable.byKey[key];
    if (e != 0) {
        do {
            if (MatchType(type2, (vdtypeinfo_t)e->type2) && MatchType(type, (vdtypeinfo_t)e->type) && e->x == x && e->isa != ISA_NONE) {
                code = e->code;
                isa = isa > e->isa ? isa : e->isa;
                break;
            }
            e++;
        } while (e->key == key);
    }
    return code;
}
