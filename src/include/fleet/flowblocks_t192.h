// src/include/flowblocks.h as fleet session t192 wrote it; its files build with this one
#pragma once
#include "func.h"
#include "block.h"
#include "tuple.h"

struct tagNATURALLOOP;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    char field_10[0x14];
    int field_24;
};



