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

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10188e10 exact
tagIMMEDHASH *__fastcall GrgAddToImmedHashTable(tagSYM *sym, unsigned int index)
{
    tagIMMEDHASH *node = (tagIMMEDHASH *)getmem(8, 0x28);
    node->next = tlsContext.immediates[index];
    tlsContext.immediates[index] = node;
    node->sym = sym;
    return node;
}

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
// The null input path loads from absolute 0x20. Its reachability is unknown.
extern unsigned int g_20;
