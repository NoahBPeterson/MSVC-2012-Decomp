// build: /GS
// One symbol for each different type signature of a module.
#include "fleet/mdmiscw_wvm.h"
#include <string.h>
#include <malloc.h>
#include "context.h"

unsigned int IMetaEmitSig(tagCILMETASCOPE *scope, unsigned char *sig, unsigned int length);
tagSYMBOL *WvmHashLookupToken(unsigned long token);
void WvmHashStoreToken(unsigned long token, tagSYMBOL *sym);
tagSYMBOL *newname(unsigned type, long size, unsigned short, tagMEMPOOL pool, int, unsigned long flags);
int to_be_emitted(tagSYMBOL *sym);

struct TypeSigNode {
    TypeSigNode *next;
    tagSYMBOL *sym;
    unsigned length;
    char bytes[1];                                   // +0xc
};

// @ 0x101f75d0 exact
tagSYMBOL *WvmGetTypeSigHash(char *sig, unsigned length)
{
    unsigned hash = (unsigned char)length;
    for (unsigned i = 0; i < length; i++)
        hash = (hash >> 7 | (hash & 0x7f) << 1) ^ sig[i];
    hash &= 63;
    if (!tlsContext.module->typeSigs)
        tlsContext.module->typeSigs = (TypeSigNode **)getmem(4, 64 * sizeof(TypeSigNode *));
    TypeSigNode *prev = (TypeSigNode *)&tlsContext.module->typeSigs[hash];
    TypeSigNode *first = tlsContext.module->typeSigs[hash];
    for (TypeSigNode *node = first; node; prev = node, node = node->next) {
        if (length == node->length && !memcmp(sig, node->bytes, length)) {
            if (node != first) {
                prev->next = node->next;
                node->next = first;
                tlsContext.module->typeSigs[hash] = node;
            }
            return node->sym;
        }
    }
    unsigned char *blob = (unsigned char *)_alloca(length + 1);
    blob[0] = 6;                                     // the signature of a field
    memcpy(blob + 1, sig, length);
    unsigned token = IMetaEmitSig((tagCILMETASCOPE *)tlsContext.module->metaScope, blob, length + 1);
    tagSYMBOL *sym = WvmHashLookupToken(token);
    if (!sym) {
        sym = newname(3, 4, 2, (tagMEMPOOL)4, 1, 0x1200000);
        sym->token4d = token;
        sym->name = "";
        to_be_emitted(sym);
        WvmHashStoreToken(token, sym);
    }
    TypeSigNode *node = (TypeSigNode *)getmem(4, length + 0xc);
    node->next = first;
    node->length = length;
    node->sym = sym;
    memcpy(node->bytes, sig, length);
    tlsContext.module->typeSigs[hash] = node;
    return sym;
}
