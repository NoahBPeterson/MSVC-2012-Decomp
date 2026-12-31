// build: ltcg
// @ 0x100c6160 forced 0,1,2,3,4,5,7,8,9,10,11,13,6/12; frame align pad; conv ?GetCorMethodSym@@YAPAUtagSYMBOL@@PBG0DPADPAUtagCORSIG@@HZZ align; conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align
// WvmEhMakeComCall: build a call to System.Runtime.InteropServices.Marshal.<name>()
// and make its result the definition of dst.
#include "tuple.h"
#include <wchar.h>
#pragma intrinsic(wcscmp)

struct tagSYMBOL;
struct tagCORSIG;
struct tagSYM;


// Named by address: in a linked file the check also compares the padding behind a literal.

typedef void (__fastcall *Insert)(Tuple *, Tuple *);

struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[2];
    tagSYM *root;               // 0x0c
    tagSYM *nextEquiv;          // 0x10
    int field_14;
    Tuple *def;                 // 0x18
    char field_1c[8];
    long size;                  // 0x24
    long offset;                // 0x28
};


char *getmem(unsigned pool, unsigned size);
tagSYMBOL *__cdecl GetCorMethodSym(const unsigned short *, const unsigned short *, char, char *, tagCORSIG *, int, ...);

// Its body stands in sym/setdef.cpp. It is here because the linked caller keeps the call in edx over the call.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

Tuple *__fastcall WvmEhMakeComCall(Tuple *dst, unsigned short *name, Insert insert, Tuple *where)
{
    unsigned char *sig = (unsigned char *)getmem(0, 5);
    Tuple *call;

    sig[4] = 8;
    *(int *)sig = 1;
    if (wcscmp((const wchar_t *)name, L"GetExceptionPointers") == 0) {
        sig[4] = 0x18;
        *(int *)sig = 1;
    }
    call = Tuple::MakeCall(0x545, dst->type, dst,
        Tuple::MakeCodeAddr(0x505, GetCorMethodSym((const unsigned short *)L"System.Runtime.InteropServices.Marshal",
                                               name, 3, 0, (tagCORSIG *)sig, 0)),
        0xc, insert, where);
    if (dst->kind == 1) {
        tagSYM *s = dst->sym;
        if (s->root->nextEquiv == 0)
            s->def = call;
        else
            SymSetSyDef(s, call);
    }
    return call;
}
