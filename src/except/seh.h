// Exception-handling symbol tables (except.obj).
#pragma once
#include "symbol.h"


struct sehSymFilterDef {
    tagSYM *sym;
    sehSymFilterDef *next;
};

struct sehSymFilterDefTab { sehSymFilterDef *buckets[16]; };
