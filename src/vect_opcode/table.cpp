// build: ltcg
// The vectorizer's table of opcodes: the code for a tuple type.
#include "tuple.h"

enum ISA_AVAILABILITY { ISA_NONE = 0 };

class VectorOpcodeTable {
public:
    unsigned short match(unsigned long key, TupleType type, TupleType type2, int x, ISA_AVAILABILITY isa) const;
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

// The code for the key, with the availability asked for. (The isa given is not passed on: the lookup is
// asked with a fresh one.)
// @ 0x101749a0 open 95%
unsigned short VectorOpcodeTable::match(unsigned long key, TupleType type, TupleType type2, int x, ISA_AVAILABILITY isa) const
{
    ISA_AVAILABILITY avail = ISA_NONE;
    return lookup(key, type, type2, x, avail);
}

// The code of the first entry of the key whose type information covers both types, whose value is x and
// which needs some instruction set; that instruction set is then left in isa when it is more than what isa
// held. 0 when there is no such entry.
// @ 0x10174d00 forced 0,1,5,6,2,3,4,7,8,9,10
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
