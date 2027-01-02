#include "context.h"
#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
class Tuple;
struct WvmOptions {
    char field_0[0x394];
    unsigned flags;
    unsigned char mode;
};
void WvmAttachTypeSigSym(tagSYMBOL *);
