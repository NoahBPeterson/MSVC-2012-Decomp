// Printing public symbols in the emitted listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f5a90 forced frame align pad
void __fastcall WvmMdPrintPublicEntry(tagSYMBOL *symbol)
{
    tagMDOPTIONS *opts = tls_850;
    if (symbol->module == opts) {
        tls_98a0 += LiPrint(g_1003afc0);
        LiSetColumn(8);
        LiPrintFeSym(symbol);
        LiMdWvmUndnameComment(symbol, 1);
        tls_98a0 = 0;
        LiPrint(szNewline);
    }
}

// The header declares the dword at 0x3b; the original reads the word at 0x3d (its bit 0 marks an alias) and the
// key of the aliased symbol at 0x5c.
#define SYM_ALIAS_FLAGS(s) (*(unsigned short *)((char *)(s) + 0x3d))
#define SYM_ALIAS_KEY(s) (*(unsigned long *)((char *)(s) + 0x5c))
int __fastcall to_be_emitted(tagSYMBOL *symbol, int flag);         // 0x1011d450, emit.obj
int __fastcall SSMarkIsInstantiate(tagSYMBOL *symbol);             // 0x100f1930
extern char g_1003afc8[], g_1003afd4[];

// @ 0x101f5930 open 68% other: first whole body; the original tests the flag bits and the storage class as extracted values (shr/and, a compare with the register holding the kind) and the kind as an int, and keeps 12 bytes of frame; bit-fields, accessors and a switch did not give that
void __fastcall WvmMdPrintPublic(tagSYMBOL *symbol)
{
    if (symbol->module != tls_850)
        return;
    if (!(symbol->flags36 & 1) || (symbol->flags36 & 4))
        return;
    if (symbol->kind == 1 && ((symbol->flags3b >> 5) & 0xf) == 1) {
        tls_98a0 += LiPrint(g_1003afc0);
        LiSetColumn(8);
        LiPrintFeSym(symbol);
        if (symbol->name[0] == '?')
            LiUndnameComment(symbol, 1);
    } else if (symbol->kind == 4 && (SYM_ALIAS_FLAGS(symbol) & 1)) {
        tagSYMBOL *alias = symlook(SYM_ALIAS_KEY(symbol), (tagMOD *)symbol->module);
        to_be_emitted(alias, (alias->flags36 >> 5) & 1);
        SSMarkIsInstantiate(alias);
        tls_98a0 += LiPrint(g_1003afc8);
        LiSetColumn(8);
        tls_98a0 += LiPrint(g_1003afd4, list_namestring(symbol));
        tls_98a0 += LiPrint(g_10028320, list_namestring(alias));
        LiMdWvmUndnameComment(alias, !LiMdWvmUndnameComment(symbol, 1));
    } else
        return;
    tls_98a0 = 0;
    LiPrint(szNewline);
}
