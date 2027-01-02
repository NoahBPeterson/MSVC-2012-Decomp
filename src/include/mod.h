// Structures used by mod.obj: symbols, modules, and the two symbol tables.
#include "context.h"
#include "access.h"
#pragma once
#include "fesymbol.h"
#include "module.h"

struct tagSYMBOL;
struct tagMOD;
struct tagCORSIG;
struct tagHASHBUCKET;

// The reference at symbol+0x54 points to a holder whose first member is the
// definition a managed global-ref symbol resolves to.
struct tagGLOBALREF {
    tagSYMBOL *definition;
};

// A singly linked list of symbols, allocated from pool 0x11.
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};

// A bucket of the name -> symbol hash table. The key is the hash of the name.
struct tagHASHBUCKET {
    tagHASHBUCKET *next;
    unsigned long hash;
    tagSYMBOL *symbol;
};

// The buckets of L2NameSymtab, indexed by hash % 0x33d91.
struct tagL2NAMESYMTAB {
    tagHASHBUCKET *buckets[1];
};

// An entry in a module's table of CLR signatures.
struct tagCORSIG {
    tagCORSIG *next;
    int signatureIndex;
    tagCORSIG *field_8;
    tagCORSIG *field_c;
};

// Fields of a symbol that the functions here touch. The gaps are fields whose
// meaning is not yet known. Several fields are not naturally aligned, so the
// whole record is packed.

struct tagSSRMAP;

extern tagL2NAMESYMTAB L2NameSymtab;

extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81a0;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81ac;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81b0;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81a8;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e81b4;

unsigned long __fastcall ModHashName(const char *name);
tagSYMBOL *__fastcall ModFindL2Ssr(tagSYMBOL *sym, unsigned long hash, int flags);
int __fastcall ModDontMergeSymbol(tagSYMBOL *sym);
tagCORSIG *__fastcall ModGetCorSigInTable(tagSYMBOL *sym, int index, tagMOD *mod);
void __fastcall ModAddCorSigToMod(tagSYMBOL *sym, tagCORSIG *cs, tagCORSIG *cs2, tagMOD *mod);

template <class T> T *__fastcall MscListNew(int pool, T **free);

char *__fastcall getmem(unsigned pool, unsigned size);
