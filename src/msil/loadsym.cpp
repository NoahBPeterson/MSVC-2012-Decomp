// MSIL load symbol: turn a symbol operand into a register load.
#include "fleet/tuple_s026.h"

struct SymRef {
    TupleType *typePtr;        // +0
    char pad4[6];              // +4
    unsigned char gcFlags;     // +0xa
    char pad_b[1];             // +0xb
    void *classList;           // +0xc
};

struct ClassEntry {
    char pad[4];
    void *classInfo;           // +4
};

struct SymbolClass {
    char pad[0x3b];
    unsigned char cls;         // +0x3b
};
