// Printing a local-slot symbol in the emitted listing.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int offset;                             // 0x18
    unsigned long argType;                  // 0x1c
    int flags;                              // 0x20
    char field_24[0x10];
    unsigned char kind;                     // 0x34
    unsigned char field_35;
    unsigned char used : 1;                 // 0x36
    char field_37[4];
    unsigned flags3b;                       // 0x3b: the low 5 bits are the base type
    unsigned char flags3f;                  // 0x3f: bits 1 to 3 are the storage
};
#pragma pack(pop)
struct tagCORSIG;
TupleType p2type(unsigned, unsigned long, unsigned short, unsigned short);
int __cdecl LiPrint(const char *, ...);
void LiSetColumn(int);
void LiMarkSymListed(tagSYMBOL *);
char *list_namestring(tagSYMBOL *);
char *WvmMdGetType(TupleType, long, int);
tagCORSIG *ModGetCorSig(tagSYMBOL *, int);
void WvmMdPrintSig(tagCORSIG *, unsigned long);
extern const char g_1003afdc[];
extern const char g_1003b12c[];
extern const char g_1003b134[];
extern const char g_1003b13c[];
extern const char szNewline[];
struct ThreadState { char pad_0[0x98a0]; int column; };
extern __declspec(thread) ThreadState tls_0;
// The type that a call returned.
__forceinline TupleType Copy(const TupleType &type) { return type; }
#include "accessors.h"
CHECKED_READ(flags3f)
CHECKED_READ(flags3b)
// The base type of a symbol.
__forceinline unsigned BaseOf(tagSYMBOL *symbol)
{
    unsigned base = symbol->flags3b & 0x1f;
    __assume(base <= 0x20);
    return base;
}
// @ 0x101f5eb0 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; frame align pad; reg _base$1 ecx
void WvmMdPrintSlotLocal(tagSYMBOL *symbol)
{
    unsigned char used = symbol->used;
    if (!used || symbol->kind != 1)
        return;
    int storage = Read_flags3f(symbol) >> 1 & 7;
    if (storage != 1)
        return;
    tls_0.column += LiPrint(g_1003afdc);
    LiSetColumn(8);
    TupleType type = Copy(p2type(symbol->flags3b & 0x1f, symbol->argType, 0, 0));
    long size;
    if (type.BaseType() == 6 || type.BaseType() == 7)
        size = symbol->argType;
    else
        size = type.bits & 0xfff;
    tls_0.column += LiPrint(g_1003b13c, WvmMdGetType(type, size, BaseOf(symbol) == 0xc));
    LiSetColumn(8);
    int offset = symbol->offset;
    tls_0.column += LiPrint(g_1003b12c, offset, list_namestring(symbol));
    if (symbol->flags & 0x2000000) {
        LiSetColumn(8);
        LiPrint(g_1003b134);
        WvmMdPrintSig(ModGetCorSig(symbol, 0), 0);
    }
    tls_0.column = 0;
    LiPrint(szNewline);
    LiMarkSymListed(symbol);
}
