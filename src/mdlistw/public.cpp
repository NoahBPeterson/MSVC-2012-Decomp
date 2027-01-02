// Printing public symbols in the emitted listing.
#include "fleet/mdlistw_s058.h"
#include "context.h"

// @ 0x101f5a90 forced frame align pad
void __fastcall WvmMdPrintPublicEntry(tagSYMBOL *symbol)
{
    tagMDOPTIONS *opts = ((tagMDOPTIONS *&)tlsContext.module);
    if ((tagMDOPTIONS *)symbol->module == opts) {
        tlsContext.column += LiPrint(".global");
        LiSetColumn(8);
        LiPrintFeSym(symbol);
        LiMdWvmUndnameComment(symbol, 1);
        tlsContext.column = 0;
        LiPrint(szNewline);
    }
}

// The bits of a symbol that decide how it is listed; the header has them as whole bytes.
#pragma pack(push, 1)
struct SymbolBits {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
    unsigned char field_35;
    unsigned char used : 1;                         // 0x36
    unsigned char : 1;
    unsigned char imported : 1;
    unsigned char : 2;
    unsigned char bit5 : 1;
    char field_37[4];
    unsigned baseType : 5;                          // 0x3b
    unsigned storageClass : 4;
    unsigned : 23;
};
struct AliasBits {
    char field_0[0x3d];
    unsigned short isAlias : 1;                     // 0x3d
    unsigned short : 15;
    char field_3f[0x5c - 0x3f];
    unsigned long key;                              // 0x5c: the key of the symbol it stands for
};
#pragma pack(pop)
// The assertion after the read keeps each bit a value of its own.
#define SYMBOL_BIT(result, type, field) \
    static __forceinline result Get_##field(tagSYMBOL *symbol) \
    { \
        result value = ((type *)symbol)->field; \
        __assume(symbol != 0); \
        return value; \
    }
SYMBOL_BIT(unsigned, SymbolBits, kind)
SYMBOL_BIT(unsigned char, SymbolBits, used)
SYMBOL_BIT(unsigned char, SymbolBits, imported)
SYMBOL_BIT(unsigned, SymbolBits, storageClass)
SYMBOL_BIT(unsigned, AliasBits, isAlias)

int __fastcall to_be_emitted(tagSYMBOL *symbol, int flag);         // 0x1011d450, emit.obj
int __fastcall SSMarkIsInstantiate(tagSYMBOL *symbol);             // 0x100f1930

// @ 0x101f5930 forced frame align on; reg t336 esi
void __fastcall WvmMdPrintPublic(tagSYMBOL *symbol)
{
    if ((tagMDOPTIONS *)symbol->module != ((tagMDOPTIONS *&)tlsContext.module))
        return;
    if (!Get_used(symbol) || Get_imported(symbol))
        return;
    if (Get_kind(symbol) == 1 && Get_storageClass(symbol) == 1) {
        tlsContext.column += LiPrint(".global");
        LiSetColumn(8);
        LiPrintFeSym(symbol);
        if (symbol->name[0] == '?')
            LiUndnameComment(symbol, 1);
    } else if (Get_kind(symbol) == 4 && Get_isAlias(symbol)) {
        tagSYMBOL *alias = symlook(((AliasBits *)symbol)->key, (tagMOD *)symbol->module);
        to_be_emitted(alias, (alias->flags36 >> 5) & 1);
        SSMarkIsInstantiate(alias);
        tlsContext.column += LiPrint(".weakextern");
        LiSetColumn(8);
        tlsContext.column += LiPrint("%s, ", list_namestring(symbol));
        tlsContext.column += LiPrint("%s", list_namestring(alias));
        int multi = 1;
        if (LiMdWvmUndnameComment(symbol, 1))
            multi = 0;
        LiMdWvmUndnameComment(alias, multi);
    } else
        return;
    tlsContext.column = 0;
    LiPrint(szNewline);
}
