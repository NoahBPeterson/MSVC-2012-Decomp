// build: ltcg
// Creating the global registers: rebuild the per-symbol data and the lists of new globals.
#include <stddef.h>
#include "context.h"

struct tagBV {
    void *head;                                 // 0x00
    signed char pool;                           // 0x04
};

struct tagSYM;

struct SymGrInfo {
    char pad_0[0xc];
    tagSYM *globreg;                            // 0x0c
    int field_10;
    int field_14;                               // 0x14
};

struct LifetimeNode {
    LifetimeNode *next;                         // 0x00
    tagBV *bv;                                  // 0x04
};

struct SymCandInfo {
    char pad_0[0xc];
    LifetimeNode *lifetimes;                    // 0x0c
};

struct tagSYM {
    void *field_0;
    unsigned *typePtr;                          // 0x04
    unsigned char kind;                         // 0x08
    char pad_9[0x17];
    unsigned long bit;                          // 0x20
    char pad_24[0x14];
    void *info;                                 // 0x38
    char pad_3c[0x28];                          // sizeof(tagSYM) == 0x64
};

struct ImmedHashNode {
    ImmedHashNode *next;                        // 0x00
    tagSYM *sym;                                // 0x04
};

struct SymChunk {
    SymChunk *next;                             // 0x00
    tagSYM *end;                                // 0x04
    int field_8;
    // tagSYM entries follow at +0x0c
};

struct tagBESYMTAB {
    char pad_0[0x10];
    SymChunk *head;                             // 0x10
};

extern const int RegClass[];
void __fastcall ColRemoveGlobregFromHashTable(tagSYM *sym, int flag);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall GrgNewGlobreg(tagSYM *sym);
unsigned long __fastcall SbvNext(tagBV *bv);

// Stand-in for bitvect.obj's SbvFreeList (0x100d7150): under /LTCG c2 sees that it preserves ecx (bv) while
// clobbering eax and edx.
extern volatile int g_sbv_eax;
extern volatile int g_sbv_edx;
__declspec(noinline) void __fastcall SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        g_sbv_edx = g_sbv_eax / g_sbv_edx;
        bv->head = 0;
    }
}

static __forceinline void BvFreePbvInline(tagBV *bv)
{
    if (bv) {
        SbvFreeList(bv);
        int pool = bv->pool;
        bv->head = tlsContext.freeVectors[pool];
        tlsContext.freeVectors[pool] = bv;
    }
}

// @ 0x100e18c0 forced 0,1,8,9,2,4,5,6,7,25,26,27,10,24,11,23,12,13,14,15,16,17,18,19,20,21,22/3
void __fastcall CreateGlobregs(tagSYM **result)
{
    char *state = (char *)&tlsContext;
    for (unsigned off = offsetof(CContext, immediates);
         off < offsetof(CContext, immediates) + sizeof(tlsContext.immediates);
         off += sizeof(ImmedHashNode *)) {
        for (ImmedHashNode *node = *(ImmedHashNode **)(state + off); node; node = node->next) {
            tagSYM *sym = node->sym;
            if (tlsContext.profileMode == 2 && sym->kind != 0xd)
                continue;
            SymGrInfo *grInfo = (SymGrInfo *)sym->info;
            if (grInfo->field_14 < 1) {
                tagSYM *glob = grInfo->globreg;
                int cls = RegClass[(*glob->typePtr >> 12) & 0x1f];
                grInfo->globreg = 0;
                ColRemoveGlobregFromHashTable(glob, 0);
                SbvClrBit(tlsContext.globregsOfClass[cls], glob->bit);
            }
        }
    }

    for (SymChunk *chunk = tlsContext.symtab->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = (tagSYM *)((char *)chunk + 0xc); sym < chunk->end; sym = (tagSYM *)((char *)sym + 0x64)) {
            if (sym->kind == 0x10)
                continue;
            SymCandInfo *cand = (SymCandInfo *)sym->info;
            if (!cand)
                continue;
            for (LifetimeNode *life = cand->lifetimes; life; life = life->next) {
                tagSYM *glob = GrgNewGlobreg(sym);
                for (unsigned long bit = SbvNext(life->bv); bit != (unsigned long)-1; bit = SbvNext(0))
                    result[bit] = glob;
                BvFreePbvInline(life->bv);
            }
        }
    }
}

__declspec(noinline) int CreateGlobregsTailSep(int x)
{
    return x + 1;
}
