// build: ltcg /Ob1 /GS
// Symbols that the MSIL reader makes: methods the metadata defines, and a function's arguments and locals.
#include "module.h"
#include "func.h"
#include "fesymbol.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include "context.h"
#include "staticvalue.h"
#pragma function(memcpy, memcmp)
struct tagSYMTAB;
struct tagCILMETASCOPE;
struct tagSYMBOL;
class Tuple;
struct tagCORSIG {
    unsigned length;                                  // of the bytes that follow
};
enum tagSSR_TYPE { SSR_LOCAL = 1, SSR_METHOD = 4, SSR_FUNCTION = 14 };
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, MEMPOOL_4 = 4 };
enum PutSymFlags { PUTSYM_DEFAULT = 0 };
enum { SYMFLAG_HAS_TOKEN = 0x200000, SYMFLAG_DATA_TOKEN = 0x1000000, SYMFLAG_SIGNATURE = 0x2000000 };

// What the symbol of a managed function points to.
struct ManagedInfo {
    char field_0[8];
    tagCORSIG *signature;                             // of the type it returns
    int field_c;
    unsigned long token;
    char hasExplicitThis;
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
    AccessControlled() {}
    AccessControlled(T initial) : value(initial) {}
};
template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> ExtNumber;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern tagSYMTAB Symtab0;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103fa160;                      // the token of the entry point
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103fa164;                         // and its symbol


extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
int SSMarkIsInstantiate(tagSYMBOL *);
char *symnames(tagSYMBOL *, char *, int);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
long datalloc(tagSYMBOL *);
char *getmem(unsigned, unsigned);
void SsrSegmap(tagSYMBOL *, int);
tagSYMBOL *WvmHashLookupToken(unsigned long);
char *IMetaGetMethodInfo(tagCILMETASCOPE *, unsigned long, unsigned *, unsigned *, tagCORSIG **, unsigned *, char **, int);
char IMetaGetMethodType(tagCILMETASCOPE *, unsigned long);
char *IMetaGetName(tagCILMETASCOPE *, unsigned long, char **);
void WvmHashStoreToken(unsigned long, tagSYMBOL *);
void MSILCreateSymbolName(char *const, unsigned long, char *, char *, const unsigned char *, unsigned long);

// @ 0x101fcec0 forced shrinkwrap off; conv ?MSILCreateSymbolName@@YIXQADKPAD1PBEK@Z dead=1
void MSILCreateSsrExtEntry(char *className, char *name, unsigned flags, unsigned base, unsigned size, tagCORSIG *signature,
                           int callConv, unsigned long token, void *header, int hasThis, char hasExplicitThis,
                           const unsigned char *methodSig, unsigned long methodSigSize)
{
    static StaticValue<tagSYMBOL *> g_10304054;                  // the last function put on the list
    tagSYMBOL *sym = newsym(SSR_FUNCTION, MEMPOOL_4);
    sym->storage = 4;
    SSSetKey(sym, newkey());
    sym->base_3b = base;
    sym->level = 0;
    sym->size_44 = size;
    sym->flags = flags | SYMFLAG_HAS_TOKEN;
    if (signature) {
        ((ManagedInfo *)sym->extra)->signature = signature;
        sym->flags |= SYMFLAG_SIGNATURE;
    }
    sym->segment = (tagSYMBOL *)tlsContext.module->text;
    sym->section_3b = 5;
    sym->defined = 1;
    sym->field_5c = 0x10000;
    SSMarkIsInstantiate(sym);
    sym->field_62_u16 = callConv;
    sym->token_9e = token;
    ((ManagedInfo *)sym->extra)->token = token;
    sym->assignedID = (unsigned)header;
    ((ManagedInfo *)sym->extra)->hasExplicitThis = hasExplicitThis;
    sym->hasThis = hasThis;
    sym->field_88 = _InterlockedIncrement(&ExtNumber.value);
    MSILCreateSymbolName(tlsContext.nameBuffer, 0x101f, className, name, methodSig, methodSigSize);
    tlsContext.nameBuffer[0x101f] = 0;
    sym->name = symnames(sym, tlsContext.nameBuffer, 4);
    if (putsym(&Symtab0, sym, PUTSYM_DEFAULT) == sym) {
        SsrSegmap(sym, 0);
        WvmHashStoreToken(token, sym);
        if (g_10304054.value) {
            sym->nextEntry = g_10304054.value->nextEntry;
            g_10304054.value->nextEntry = sym;
        } else {
            sym->nextEntry = Eentry_list.value;
            Eentry_list.value = sym;
        }
        g_10304054.value = sym;
        if (token == g_103fa160.value)
            g_103fa164.value = sym;
    }
}

// @ 0x101fa600 forced frame align pad
unsigned MSILBuildLocalSyms(tagFUNC *func, unsigned *types, unsigned *sizes, tagCORSIG **signatures, int count,
                            int isLocal, char **names)
{
    unsigned total = 0;
    if (count > 0) {
        tagSYMBOL **symbols = (tagSYMBOL **)getmem(8, count * sizeof(tagSYMBOL *));
        if (isLocal) {
            func->locals = symbols;
            func->localCount = count;
        } else {
            func->arguments = symbols;
        }
        for (int i = 0; i < count; ++i) {
            tagSYMBOL *sym = newsym(SSR_LOCAL, MEMPOOL_DEFAULT);
            SSSetKey(sym, newkey());
            sym->level = 0;
            char buffer[20];
            char *name;
            if (isLocal) {
                sym->isArgument = 0;
                sym->field_3f_1 = 1;
                sym->field_63 = 2;
                if (names && names[i]) {
                    name = names[i];
                } else {
                    sprintf_s(buffer, sizeof(buffer), "Auto%d", i);
                    name = buffer;
                }
            } else {
                sym->isArgument = 1;
                sym->field_3f_1 = 1;
                sym->field_63 = 1;
                sprintf_s(buffer, sizeof(buffer), "Param%d", i);
                name = buffer;
            }
            sym->name = symnames(sym, name, 0);
            sym->base_3b = types[i];
            sym->localSize = sizes[i];
            sym->section_3b = 4;
            if (sym->base_3b == 5 && sym->localSize == 8)
                sym->alignmentLog2 = 3;
            else if (sym->localSize >= 4)
                sym->alignmentLog2 = 2;
            else if (sym->localSize == 2)
                sym->alignmentLog2 = 1;
            else
                sym->alignmentLog2 = 0;
            if (signatures[i]) {
                unsigned length = signatures[i]->length;
                sym->flags |= SYMFLAG_SIGNATURE;
                tagCORSIG *copy = (tagCORSIG *)getmem(0, length + sizeof(tagCORSIG));
                copy->length = length;
                memcpy(copy + 1, signatures[i] + 1, length);
                sym->signature = copy;
            }
            symbols[i] = putsym(func->symbols, sym, PUTSYM_DEFAULT);
            if (isLocal)
                datalloc(symbols[i]);
            total += sizes[i];
        }
    }
    return total;
}

// @ 0x101ff600 forced frame align pad
tagSYMBOL *MSILMakeTokenSym(tagCILMETASCOPE *scope, unsigned long token, int isMethod)
{
    tagSYMBOL *sym = WvmHashLookupToken(token);
    if (!sym) {
        char buffer[0x1130];
        char *name;
        char *className;
        char *prefix;                                 // the class name to put in front, or 0
        if (isMethod) {
            unsigned base, size, flags;
            tagCORSIG *signature;
            name = IMetaGetMethodInfo(scope, token, &base, &size, &signature, &flags, &className, 4);
            sym = newsym(SSR_METHOD, MEMPOOL_4);
            SSSetKey(sym, newkey());
            sym->level = 0;
            sym->base_3b = base;
            sym->size_44 = size;
            sym->flags = flags;
            if (signature) {
                ((ManagedInfo *)sym->extra)->signature = signature;
                sym->flags |= SYMFLAG_SIGNATURE;
            }
            sym->segment = (tagSYMBOL *)tlsContext.module->text;
            sym->section_3b = 4;
            ((ManagedInfo *)sym->extra)->token = token;
            ((ManagedInfo *)sym->extra)->hasExplicitThis = IMetaGetMethodType(scope, token);
            tagSYMBOL *found = putsym(&Symtab0, sym, PUTSYM_DEFAULT);
            if (found != sym)
                return found;
            SsrSegmap(sym, 0);
            prefix = className;
        } else {
            name = IMetaGetName(scope, token, &className);
            sym = newname(3, 8, 2, MEMPOOL_4, 1, 0);
            sym->level = 0;
            if (!name) {
                sprintf_s(buffer, sizeof(buffer), "U%x", sym->key);
                name = buffer;
                prefix = 0;
            } else {
                prefix = className;
            }
            sym->flags |= SYMFLAG_DATA_TOKEN;
            sym->dataToken = token;
        }
        sym->flags |= SYMFLAG_HAS_TOKEN;
        WvmHashStoreToken(token, sym);
        if (prefix && *prefix && memcmp(prefix, "GlobalFunction", 15) && memcmp(prefix, "<UNKNOWN>", 10)) {
            sprintf_s(buffer, sizeof(buffer), "%s::%s", prefix, name);
            name = buffer;
        }
        sym->name = symnames(sym, name, 4);
    }
    return sym;
}
