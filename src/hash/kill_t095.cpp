// Kill lists: the sparse bit vectors that describe what a call or store may clobber.
#include "tuple.h"

struct tagSYM {
    char pad[0x1c];
    tagSYM *owner;               // 0x1c
    char pad2[0x24 - 0x20];
    void *field_24;
    unsigned field_28;
    char pad3[0x3c - 0x2c];
    void *field_3c;
    unsigned field_40;
    char pad5[0x48 - 0x44];
    void *field_48;
    void *field_4c;
};
struct tagPAS {
    char pad[8];
    void *field_8;
};
struct tagPASBVPAIR {
    void *first;
    void *second;
    void *third;
};
struct Node {
    Node *next;                  // 0
    char pad[4];
    tagSYM *sym;                 // 8
    void *pas;                   // 0xc
    char rest[0x3c - 0x10];
    void *kill;                  // 0x3c
};

extern __declspec(thread) unsigned char tls_0[0x129c0];
extern int BIT_masks[];
extern int BIT_clear_masks[];
extern int g_100013b4[];
extern int g_100011b4[];

struct tagBV;
struct tagSBVNEXTPOS {
    unsigned char bytes[12];
};
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvCopy(void *dst, void *src);
void *__fastcall SbvAlloc(void *bv);
void *__fastcall BvAllocPbv(unsigned n);
void *__fastcall SbvGetOrAddNode(void *bv, unsigned bit);
void *__fastcall ItfGetPas(unsigned n);
void __fastcall ItfFreePasBvPairs(void *pairs);
void __fastcall HshInsertKill(tagSYM *a, tagSYM *b);
void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *from);
void __fastcall HshUpdateKillVectors(tagSYM *sym);
void __fastcall HshInjectMassiveData(tagPASBVPAIR *pairs);
void *__fastcall getmem(unsigned size, unsigned pool);

// @ 0x10139940 exact
void __fastcall HshRebuildAllAliasIndirKillVector()
{
    tagBV *bv = *(tagBV **)&tls_0[0xe2a4];
    if (bv) {
        SbvFreeList(bv);
        tagSBVNEXTPOS pos;
        unsigned long idx = SbvNextEx(*(tagBV **)&tls_0[0xebfc], &pos);
        while (idx != (unsigned long)-1) {
            SbvOr(*(tagBV **)&tls_0[0xe2a4], ((tagBV **)*(void **)&tls_0[0xe298])[idx]);
            idx = SbvNextEx(0, &pos);
        }
        idx = SbvNextEx(*(tagBV **)&tls_0[0xec00], &pos);
        while (idx != (unsigned long)-1) {
            SbvOr(*(tagBV **)&tls_0[0xe2a4], ((tagBV **)*(void **)&tls_0[0xe298])[idx]);
            idx = SbvNextEx(0, &pos);
        }
    }
}

void __fastcall sub_100cec40(tagSYM *sym);

void __fastcall sub_101399e0(tagPASBVPAIR *pairs);

void __fastcall sub_10138c60();
