#include "imeta_internal.h"

IMDInternalImport *sub_1013ca50(tagCILMETASCOPE *scope, unsigned long module);

// @ 0x1013d380 exact
unsigned long IMetaGetTypeDefFlags(tagCILMETASCOPE *scope, unsigned long module, unsigned token)
{
    IMDInternalImport *importer = sub_1013ca50(scope, module);
    unsigned long flags = 0;
    importer->GetTypeDefProps(token, 0, 0, 0, &flags, 0);
    return flags;
}

// @ 0x100eedc0 exact
void IMetaGetMethodSigFromToken(tagCILMETASCOPE *scope, unsigned long token,
                               const unsigned char **signature, unsigned long *size)
{
    scope->p18->GetMethodProps(token, 0, 0, 0, 0, 0, signature, size, 0, 0);
}

// @ 0x101b1a20 exact
void IMetaGetImplFlags(tagCILMETASCOPE *scope, int token, unsigned long *flags)
{
    unsigned long rva;
    scope->p18->GetRVA(token, &rva, flags);
}

// @ 0x101b2270 exact
void IMetaSetImplFlags(tagCILMETASCOPE *scope, int token, unsigned long flags)
{
    MetadataEmit *emit = scope->p1c;
    emit->methods->SetMethodImplFlags(emit, token, flags);
}

struct tagCORSIG {
    unsigned size;
    unsigned char data[1];
};
unsigned long IMetaSkipSigModifier(const unsigned char *, unsigned long);
extern const unsigned g_tkCorEncodeToken[];
unsigned long CorSigUncompressData(const unsigned char *, unsigned long *);

// @ 0x100eefb0 exact
int IMetaIsPtrOrByRef(tagCORSIG *sig)
{
    const unsigned char *data = sig->data;
    data += IMetaSkipSigModifier(data, sig->size);
    return *data == 0xf || *data == 0x10;
}

// The low two bits select the token table; the rest encode the row number.
// @ 0x100eec80 exact
unsigned long CorSigUncompressToken(const unsigned char *sig, unsigned *token)
{
    unsigned long encoded;
    unsigned long size = CorSigUncompressData(sig, &encoded);
    *token = (encoded >> 2) | g_tkCorEncodeToken[encoded & 3];
    return size;
}
