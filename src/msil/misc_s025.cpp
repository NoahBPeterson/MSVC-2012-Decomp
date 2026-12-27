// build: ltcg /Zc:wchar_t-
// Miscellaneous MSIL lowering helpers.
#include "msil.h"

struct RVAMapStruct {
    char pad[0x18];
    unsigned flags;
};
void __fastcall assert(const unsigned short *file, int line);

// LTCG lets the compiler see that this call leaves ecx (the `this` pointer) alone,
// so the caller need not reload it before its own member call. `noinline` keeps
// the call itself. The body reads `this` so the caller still sets ecx up.
extern int g_dummy;
__declspec(noinline) void Tuple::ChangeToExtract(Tuple *t) { g_dummy = t->opcode; }

struct ExtractInfo {
    unsigned type;
    char pad[8];
    void *ptr;                  // +0xc
};

// @ 0x101ff3b0 exact
Tuple *__fastcall MSILLoweredLoadStoreAddr(unsigned long opcode, Tuple *t, Tuple *where)
{
    Tuple::ChangeToExtract(t);
    ExtractInfo *si = (ExtractInfo *)t->field_24;
    t->type.bits = si->type;
    void *p = *(void **)((char *)si->ptr + 4);
    unsigned typ = *((unsigned *)((char *)p + 0x3b)) & 0x1f;
    if (typ == 0xc) {
        t->set_isGcPtrRef(1);
        *((unsigned char *)t->field_24 + 0xa) |= 0x40;
    }
    return MSILLoweredUnary(opcode, t, where, 0);
}

// @ 0x101fda80 exact
int __fastcall MSILGetSegType(RVAMapStruct *m)
{
    unsigned x = m->flags;
    if (x & 0x40000000) {
        if ((int)x < 0) {
            if (x & 0x80)
                return (x & 0x8000) ? 6 : 3;
            return (x & 0x8000) ? 7 : 1;
        }
        return (x & 0x8000) ? 5 : 4;
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1954);
}
