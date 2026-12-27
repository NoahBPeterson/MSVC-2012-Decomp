// build: ltcg /Zc:wchar_t-
// The hash table of global registers of the old allocator (color.obj).
#include <string.h>
#include "context.h"

// Sparse vector layout from bitvect/storage.h.
typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

struct tagSYM {
    char field_0[0x20];
    unsigned globalRegno;                               // 0x20
    tagBV *livebv;                                      // 0x24
    char field_28[0xc];
    tagSYM *classNext;                                  // 0x34
    char field_38[0x2c];
};                                                      // 0x64 bytes

void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
tagSYM *__fastcall RemoveFromList(tagSYM *sym, tagSYM *list);
// As in bitvect/storage.cpp, so LTCG sees which registers survive the call.
__declspec(noinline) void __fastcall SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}
void __fastcall BvFreePbv(tagBV *bv);

// LTCG keeps the saved vector in ecx. The assertion and list removal paths are cold in the original.
// @ 0x10197a70 forced 0,2,5,8,9,6,10,12,7,1/3,4,11
void __fastcall ColRemoveGlobregFromHashTable(tagSYM *sym, int removeFromList)
{
    unsigned regno = sym->globalRegno;

    tagBV *live = sym->livebv;
    if (live) {
        SbvFreeList(live);
        BvFreePbv(live);
    }
    if (removeFromList && tlsContext.uncolored)
        tlsContext.uncolored = RemoveFromList(sym, tlsContext.uncolored);

    tagSYM **link = &tlsContext.globregs[regno & 0x3ff];
    for (;;) {
        if (!*link)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\color.c", 0x1b06);
        if (*link == sym) {
            *link = sym->classNext;
            unsigned saved = sym->globalRegno;
            memset(sym, 0, sizeof(tagSYM));
            sym->classNext = tlsContext.freeGlobreg;
            tlsContext.freeGlobreg = sym;
            sym->globalRegno = saved;
            return;
        }
        link = &(*link)->classNext;
    }
}
