// Emit a global metadata field for the managed-to-native entry address.
#include "context.h"
enum INIT_TYPE { INIT_2 = 2 };

struct tagSYMBOL;
struct EntrySymbols {
    tagSYMBOL *nativeEntry;
    tagSYMBOL *addressData;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned field_0;
    const char *name;
    char field_8[0x18];
    unsigned flags;
    char field_24[0x17];
    unsigned flags_3b;
    char field_3f[0xe];
    unsigned long token;
    char field_51[3];
    EntrySymbols *entries;
};
#pragma pack(pop)

struct tagCILMETASCOPE {
    char field_0[0x1c];
    void *emit;
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;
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
    sym->entries->addressData = data;
    unsigned long token = IMetaMakeGlobal(&tlsContext.module->scope, data->name, signature,
                                           sizeof signature, (data->flags_3b & 0x1e0) == 0x80);
    data->flags |= 0x200000;
    data->token = token;
}
