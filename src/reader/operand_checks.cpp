#include "symbol.h"
#include "tuple.h"
#include <string.h>

struct tagSYMBOL {
    int field_0;
    const char *name;
    char field_8[0x18];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind, storage;
    char field_36[0x32];
    int elementSize;
};

// @ 0x101a9ba0 forced 0,13,14,1,2,3,4,7,9,10,12,8,11/5,6
int RdrArgIsStringLiteral(Tuple *arg, unsigned width)
{
    if (arg->kind != 3 || !(arg->sym->flags_b & 0x80))
        return 0;
    tagSYMBOL *sym = arg->sym->symbol;
    if (!sym || sym->kind != 1)
        return 0;
    if (sym->storage != 0x25 && (sym->storage || (sym->flags & 0x480) != 0x480))
        return 0;
    if (!width)
        return 1;
    return sym->elementSize != 2 ? width == 1 : width == 2;
}

// @ 0x101ad240 forced 0,8,9/1,2,3,4,5,6,7; speed off; reg src ecx
int RdrIsVolatileAssignToken(Tuple *expr)
{
    if (expr->opcode != 0x511)
        return 0;
    Tuple *src = expr->src;
    if (src->kind != 2 || !(src->operandFlags & 0x100))
        return 0;
    const char *name = src->sym->equiv->symbol->name;
    return name && strstr(name, "$TypeTok$") == name;
}
