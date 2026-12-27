// Structures used by mod.obj: symbols, modules, and the two symbol tables.
#include "context.h"
#include "access.h"
#pragma once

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
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *nextL2;
    char *name;                         // 0x4
    tagMOD *module;                     // 0x8
    tagSYMBOL *segment;                 // 0xc
    int field_10[3];
    int type;                           // 0x1c: 4 means a pointer-to-member
    int flags;                          // 0x20
    int field_24;
    union { int signatureIndex; unsigned long key; }; // 0x28
    int field_2c[2];                    // 0x2c
    unsigned char kind;                 // 0x34: 1 managed, 4 native
    unsigned char field_35;
    unsigned char flags36;
    unsigned char field_37[4];
    unsigned int typeInfo;              // 0x3b (not aligned)
    unsigned char flags3f;              // 0x3f
    unsigned char field_40[2];          // 0x40
    unsigned char flags42;              // 0x42
    unsigned char field_43[8];
    unsigned char storageClass;         // 0x4b
    unsigned char field_4c[8];
    union {
        tagCORSIG *corSigPtr54;         // 0x54: used by native symbols
        tagGLOBALREF *globalRef54;      // 0x54: used by managed global refs
        struct {
            unsigned char byte54;
            tagCORSIG *managedSignature; // 0x55 (not aligned)
        } split;
    } managed;
    unsigned char field_59[3];
    union {
        unsigned char flags5c;
        unsigned referenceFlags;
        unsigned long weakKey;
    };
    unsigned char field_60[0xc];
    int field_6c;                       // 0x6c
    char field_70[0x10];
    tagSYMBOL *eeNext;
    tagSYMBOL **eeLink;
};
#pragma pack(pop)

struct tagSSRMAP;
struct tagMOD {
    int field_0;
    void *field_4;
    int field_8;
    tagSSRMAP **ssrMap;
    char field_10[8];
    tagSYMLIST *toBeEmitted;            // 0x18
    tagSYMLIST *emitTail;
    char field_20[0x230 - 0x20];
    int field_230;
    int field_234;
    int field_238;
    int field_23c;
    int field_240;
    int field_244;
    int field_248;
    int field_24c;
    int field_250[3];
    int field_25c;
    int field_260;
    int field_264;
    int field_268;
    int field_26c;
    int field_270;
    int field_274;
    int field_278;
    int field_27c;
    int field_280;
    int field_284;
    int field_288;
    int field_28c;
    int field_290;
    int field_294;
    int field_298;
    int field_29c;
    int field_2a0;
    int field_2a4;
    int field_2a8;
    char field_2ac[0x32c - 0x2ac];
    tagCORSIG **corSigTable;            // 0x32c
    char field_330[0x398 - 0x330];
    unsigned int flags398;              // 0x398
    char field_39c[0x14];
};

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
