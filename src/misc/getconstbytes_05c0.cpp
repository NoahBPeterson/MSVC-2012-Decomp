// build: ltcg
// Gives the bytes and length of a string literal leaf.
#include "accessors.h"
CHECKED_READ(kind)
#pragma pack(push, 1)
struct tagSTRDATA {
    char field_0[0xc];
    unsigned short length;
    const unsigned char *bytes;
};
#pragma pack(pop)
struct tagSTRINFO {
    int field_0;
    tagSTRDATA *data;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind, subkind;
    char field_36;
    tagSTRINFO *str;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[3];
    unsigned char flags;
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[0x17];
    tagSYM *sym;
};
// Whether the symbol is a string literal (misc/queries.cpp), here so the linked build sees that it leaves edx alone.
__declspec(noinline) int IsStringLiteral(tagSYMBOL *sym)
{
    return sym->kind == 1 && (sym->subkind == 0x25 ||
        (!sym->subkind && (sym->flags & 0x480) == 0x480));
}
// @ 0x101505c0 forced 0,9,10,1,2,3,4,5,6,7,8
bool GetConstBytes(Tuple *t, const unsigned char **bytes, unsigned int *length)
{
    unsigned char kind = t->kind;
    if (kind != 3 || (kind == 3 ? t->sym : 0)->flags >= 0 && !(t->sym->flags & 0x80))
        return false;
    tagSYM *sym = t->sym;
    tagSYMBOL *symbol = sym->symbol;
    if (!symbol || !IsStringLiteral(symbol))
        return false;
    tagSTRDATA *data = symbol->str->data;
    const unsigned char *raw = data->bytes;
    if (length)
        *length = data->length;
    if (bytes)
        *bytes = raw;
    return true;
}
