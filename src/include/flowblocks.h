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
};



