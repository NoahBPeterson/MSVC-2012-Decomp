// Functions of ptinl.obj and imeta.obj.
// build: /EHs-c- /GS
#include "tuple.h"

struct tagARC;
struct tagBLOCK;
struct tagBV;
struct tagSYM;

struct FlowGraph {
    tagBLOCK *first;                // 00
};

struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;               // 08
};

struct tagARC {
    tagARC *nextOutgoing;           // 00
    tagARC *nextIncoming;           // 04
    tagBLOCK *source;               // 08
    tagBLOCK *sink;                 // 0c
};

struct tagBLOCK {
    tagBLOCK *next;                 // 00
    tagBLOCK *prev;                 // 04
    tagARC *incoming;               // 08
    tagARC *outgoing;               // 0c
    char field_10[8];
    unsigned flags;                 // 18
    Tuple *first;                   // 1c
    Tuple *last;                    // 20
    char field_24[0x20];
    tagBV *field_44;                // 44
};

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 08
    char field_9[3];
    tagSYM *equiv;                  // 0c
    char field_10[0x10];
    unsigned field_20;              // 20: the bit of this register in a set
};

// A bit vector: a pool byte after the bit count.
struct tagBV {
    int field_0;
    unsigned char field_4;          // 04: the pool it was allocated from
};

enum { Entry = 1 };
enum tagMEMPOOL { BvPool = 9 };

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvOr(tagBV *to, tagBV *with);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
void __fastcall SbvCopy(tagBV *to, tagBV *from);
void __fastcall PtInlSetLocalMemSet(Tuple *t, tagBV *set);

// For each remainder entry, collects the registers its instructions reach, then
// propagates the sets along the edges until nothing changes.
// @ 0x1017d850 forced 0,18,21,22,1,2,3,9,10,11,12,23,24,19,25,26,27,20,28,29,30,33,34,4,5,6,7,14,15,16,17,35,37,38,39,36,40,42,43,41,44,59,60,46,47,52,53,54,48,49,50,51,58,73,74,66,13,63,64,45,31,32,61,62,65,55,56,57,71,72,67,68,69,70/8; counts entry=1000 fill L69#1=1000/1 L46#1=3/1; speed off
void __fastcall PtInlComputeReachingAddresses(tagFUNC *func)
{
    tagBLOCK *block;
    for (block = func->graph->first; block; block = block->next) {
        if (!(block->flags & Entry))
            continue;
        tagBV *reaches = BvAllocPbv(BvPool);
        reaches->field_4 = BvPool;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                unsigned char leafKind = leaf->kind;
                __assume(leaf != 0);
                if (leafKind != 3)
                    continue;
                tagSYM *sym = leaf->sym;
                unsigned char kind = sym->kind;
                if (kind == 4 || kind == 3 || kind == 5 || kind == 6)
                    SbvSetBit(reaches, sym->equiv->field_20);
            }
        }
        block->field_44 = reaches;
    }

    tagBV *set = BvAllocPbv(BvPool);
    set->field_4 = BvPool;
    int changed;
    do {
        changed = 0;
        for (block = func->graph->first; block; block = block->next) {
            if (!(block->flags & Entry))
                continue;
            SbvFreeList(set);
            for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming) {
                if (block->flags & Entry)
                    SbvOr(set, block->field_44);
            }
            SbvOr(set, block->field_44);
            if (!SbvCmp(set, block->field_44)) {
                SbvCopy(block->field_44, set);
                changed = 1;
            }
        }
    } while (changed);

    for (block = func->graph->first; block; block = block->next) {
        if (!(block->flags & Entry))
            continue;
        SbvFreeList(set);
        for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming) {
            tagBLOCK *pred = arc->source;
            if (pred->flags & Entry)
                SbvOr(set, pred->field_44);
        }
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            unsigned char kind = t->kind;
            t->field_2c = 0;
            if (kind == 0xe || kind == 0x12) {
                PtInlSetLocalMemSet(t, set);
            }
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                unsigned char leafKind = leaf->kind;
                if (leafKind == 3) {
                    tagSYM *sym = leaf->sym->equiv;
                    if (sym->kind == 4 || sym->kind == 3 || sym->kind == 5 || sym->kind == 6)
                        SbvSetBit(set, sym->field_20);
                } else if (leafKind > 4 && leafKind <= 6) {
                    PtInlSetLocalMemSet(t, set);
                }
            }
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                if (leaf->kind >= 5 && leaf->kind <= 6)
                    PtInlSetLocalMemSet(t, set);
            }
        }
    }
    SbvFree(set);
}

// ---------------------------------------------------------------------------
// imeta.obj: the strong assembly name of a metadata scope.
struct _GUID {
    unsigned long a;
    unsigned short b, c;
    unsigned char d[8];
};

struct ASSEMBLYMETADATA {
    unsigned short usMajorVersion;  // 00
    unsigned short usMinorVersion;  // 02
    unsigned short usBuildNumber;   // 04
    unsigned short usRevisionNumber; // 06
    unsigned short *szLocale;       // 08
    unsigned long cbLocale;         // 0c
    unsigned long *rProcessor;      // 10
    unsigned long ulProcessor;      // 14
    void *rOS;                      // 18
    unsigned long ulOS;             // 1c
};

struct IMetaAssemblyImport {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetAssemblyProps(unsigned assembly, const void **publicKey, unsigned *publicKeyLen,
                                            unsigned *hashAlgId, unsigned short *name, unsigned nameLen,
                                            unsigned *nameOut, ASSEMBLYMETADATA *meta, unsigned *flags) = 0;
    virtual long __stdcall GetAssemblyRefProps(unsigned ref, const void **publicKey, unsigned *publicKeyLen,
                                               unsigned short *name, unsigned nameLen, unsigned *nameOut,
                                               ASSEMBLYMETADATA *meta, const void **hashValue,
                                               unsigned *hashValueLen, unsigned *refFlags) = 0;
};

struct tagCILMETASCOPE {
    char field_0[0x20];
    IMetaAssemblyImport *assembly;  // 20
};

extern unsigned short *g_103f9994;   // the buffer for the locale of the assembly
extern unsigned g_103f9998;          // its capacity, in wide characters
extern unsigned short g_1001a880[];  // "neutral"
extern unsigned short g_1001a890[];  // the format with a public key token
extern unsigned short g_1001a900[];  // the format with a public key
extern unsigned short g_1003a8c8[];  // ", ProcessorArchitecture=..."

namespace LegacyActivationShim {
unsigned int __fastcall StrongNameTokenFromPublicKey(unsigned char *, unsigned long,
                                                     unsigned char **, unsigned long *);
void __fastcall StrongNameFreeBuffer(unsigned char *);
}

char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall sub_1013d6d0(void *buffer, unsigned long size, unsigned short *out);
extern "C" __declspec(dllimport) int __cdecl _snwprintf_s(unsigned short *, unsigned, unsigned,
                                                         const unsigned short *, ...);
extern "C" __declspec(dllimport) int __cdecl wcsncpy_s(unsigned short *, unsigned, const unsigned short *, unsigned);
extern "C" __declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned, const unsigned short *);


