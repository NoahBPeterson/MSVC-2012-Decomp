// build: ltcg
// vect_opcode.obj: how the vectorizer's table of opcodes is filled.

#include "startup_table.h"
#include <string.h>

enum ISA_AVAILABILITY { ISA_NONE = 0 };

class VectorOpcodeTable {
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
    static const opcode_data_t opcode_data[0xb7];   // the entries the table is filled from

    // A table: by key, the first of the entries of that key. The entries of a key follow each other.
    const opcode_data_t *byKey[0x16e8 / 4];
public:
    VectorOpcodeTable();
};

// Starts empty, and then holds, by key, the first entry of that key among the entries.
// @ 0x10199c60 forced 0,1,3,4,2
VectorOpcodeTable::VectorOpcodeTable()
{
    memset(this, 0, sizeof(VectorOpcodeTable));
    const opcode_data_t *e = opcode_data;
    for (int n = 0xb7; n != 0; n--, e++) {
        if (byKey[e->key] == 0)
            byKey[e->key] = e;
    }
}

// The vectorizer's table proper, and the only object of the class: defined
// here so the whole-program link sees that the constructor is for it, as it did in the original.
// @ 0x102951b0 exact
extern const VectorOpcodeTable vectorOpcodeTable;
const VectorOpcodeTable vectorOpcodeTable;
