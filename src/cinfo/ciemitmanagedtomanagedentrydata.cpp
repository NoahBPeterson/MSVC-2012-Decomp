// Emits the data symbol that describes a managed-to-managed entry, with the method's signature in the metadata.
#include "fesymbol.h"
#include "context.h"
struct tagCILMETASCOPE {
    int field_0;
};
struct tagCALLGRAPHNODE {
    int field_0;
    struct tagSYMBOL *sym;          // 0x04
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // 0x2f4
    char field_2f8[0xa0];
    unsigned char field_398;        // 0x398
};
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
enum INIT_TYPE { INIT_ENTRY = 0x14 };
tagSYMBOL *CiCreateUnmanagedEntryDataSymbol(tagSYMBOL *, INIT_TYPE);
void IMetaGetMethodSigFromToken(tagCILMETASCOPE *, unsigned long, const unsigned char **, unsigned long *);
unsigned long IMetaGetManagedSignature(const unsigned char *, unsigned long, unsigned char *);
unsigned long IMetaMakeGlobal(tagCILMETASCOPE *, const char *, unsigned char *, int, int);
char *getmem(unsigned, unsigned);
// @ 0x100ee530 forced frame align pad
void CiEmitManagedToManagedEntryData(tagSYMBOL *sym, tagSYMBOL *entry)
{
    if (!(sym->bits & 0x8000) || (sym->bits & 0x400) || !(sym->flags & 0x1000000) || (sym->flags & 0x400000))
        return;
    tagSYMBOL *data = CiCreateUnmanagedEntryDataSymbol(sym, INIT_ENTRY);
    entry->field_96 = data;
    const unsigned char *sig;
    unsigned long length;
    IMetaGetMethodSigFromToken(&tlsContext.module->scope, sym->token_9e, &sig, &length);
    unsigned char *buffer = (unsigned char *)getmem(8, length + 2);
    // Field signature prefix: a field of a managed function type.
    unsigned char prefix[] = { 0x06, 0x1b };
    buffer[0] = prefix[0];
    buffer[1] = prefix[1];
    unsigned long size = IMetaGetManagedSignature(sig, length, buffer + 2);
    data->field_4d = IMetaMakeGlobal(&tlsContext.module->scope, data->name, buffer, size + 2, (data->bits & 0x1e0) == 0x80);
    data->flags |= 0x200000;
}
