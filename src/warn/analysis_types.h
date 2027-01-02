#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"

struct tagBV;
struct tagNATURALLOOP;

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct FunctionInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};

static __forceinline bool overlaps(tagSYM *a, tagSYM *b)
{
    return b == a || (b->offset < a->size + a->offset && a->offset < b->size + b->offset);
}
