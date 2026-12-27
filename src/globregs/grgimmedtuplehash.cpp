// Immediate-value hash table of the global-register pass.
#include "accessors.h"
#include "context.h"

CHECKED_READ(sym)

struct tagSYM;
struct tagIMMEDHASH {
    tagIMMEDHASH *next;                             // 0x0
    tagSYM *sym;                                    // 0x4
    char pad_8[0x20];                               // 0x8
};

// The flags at +0x3b are read as an unaligned dword.
class Tuple;
#pragma pack(push, 1)
struct HashSym {
    char pad_0[0x20];
    unsigned int field_20;                          // 0x20
    char pad_24[8];
    Tuple *field_2c;                                // 0x2c
    char pad_30[4];
    unsigned char byte_34;                          // 0x34
    char pad_35[6];
    unsigned int bits_3b;                           // 0x3b
    char pad_3f[0x21];
    unsigned short word_60;                         // 0x60
};
#pragma pack(pop)
class Tuple {
public:
    void *vtable;                                   // 0x0
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    char pad_d[0x17];
    HashSym *sym;                                   // 0x24
    unsigned int field_28;                          // 0x28
};
// @ 0x10188db0 forced 0,1,4,5,15,6,7,9,8,10,11,12,13,14,2,3; spill s19
unsigned __fastcall GrgImmedTupleHash(Tuple *t, tagSYM *)
{
    unsigned int v;
    if (t) {
        unsigned char kind = t->kind;
        if (kind == 1) {
            Tuple *ref = Read_sym(t)->field_2c;
            if (ref)
                t = ref;
        }
        // Kinds 3 and 1 load the same field via distinct branches.
        kind = t->kind;
        if (kind == 7)
            v = t->field_28;
        else if (kind == 3)
            v = Read_sym(t)->field_20;
        else if (kind == 1)
            v = Read_sym(t)->field_20;
        else if (Read_sym(t)->byte_34 == 4 && (Read_sym(t)->bits_3b & 0x8000))
            v = Read_sym(t)->word_60;
        else
            v = 0;
    } else {
        // A null input reads through a null symbol.
        v = ((HashSym *)0)->field_20;
    }
    return v & 0x3f;
}
