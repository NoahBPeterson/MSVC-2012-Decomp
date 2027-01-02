// 32 symbols that are allocated together.
#pragma once
#include "symbol.h"

struct tagSYMPOOL {
    tagSYMPOOL *next;                      // 0x0
    tagSYM *free;                          // 0x4: the first symbol that is not in use yet
    tagSYM *end;                           // 0x8
    tagSYM symbols[32];                    // 0xc
};
