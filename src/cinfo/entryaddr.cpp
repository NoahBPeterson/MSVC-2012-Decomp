// Emit a global metadata field for the managed-to-native entry address.
#include "module.h"
#include "context.h"
#include "fesymbol.h"
enum INIT_TYPE { INIT_2 = 2 };

struct EntrySymbols {
    tagSYMBOL *nativeEntry;
    tagSYMBOL *addressData;
};

tagSYMBOL *CiCreateUnmanagedEntryDataSymbol(tagSYMBOL *sym, INIT_TYPE type);
unsigned long IMetaMakeGlobal(tagCILMETASCOPE *scope, const char *name,
                              unsigned char *sig, int size, int isPrivate);

// @ 0x100eef40 forced frame align pad
void CiEmitManagedToNativeEntryAddrData(tagSYMBOL *sym, tagSYMBOL *entry)
{
    // Field signature for a pointer to a pointer to a 32-bit integer.
    unsigned char signature[] = { 0x06, 0x0f, 0x0f, 0x08 };
    tagSYMBOL *data = CiCreateUnmanagedEntryDataSymbol(sym, INIT_2);
    ((EntrySymbols *)sym->field_54)->addressData = data;
    unsigned long token = IMetaMakeGlobal(&tlsContext.module->scope, data->name, signature,
                                           sizeof signature, (data->flags_3b & 0x1e0) == 0x80);
    data->flags |= 0x200000;
    data->token = token;
}
