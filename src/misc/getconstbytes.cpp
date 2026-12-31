// Extracts the raw bytes pointer and length from a string literal tuple.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(bytes)

#pragma pack(push, 1)
struct tagSTRDATA {
    char pad_00[0x0c];
    unsigned short len;          // 0x0c
    const unsigned char *bytes;  // 0x0e
};
#pragma pack(pop)

struct tagSTRINFO {
    int field_00;          // 0x00
    tagSTRDATA *data;      // 0x04
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0x37];
    tagSTRINFO *str;       // 0x37
};
#pragma pack(pop)

struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
    char pad_08[0x03];
    unsigned char flags;   // 0x0b
};


int __fastcall IsStringLiteral(tagSYMBOL *sym);
