#pragma once
#include "symbol.h"

struct tagSYMBOL {
    char field_0[0x1c];
    unsigned size;
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[10];
    unsigned char storage;

    __forceinline bool IsAutomatic() const { return kind == 1 && (storage & 0xe) == 2; }
};

struct StackLocation {
    char field_0[0x18];
    int offset;
};

