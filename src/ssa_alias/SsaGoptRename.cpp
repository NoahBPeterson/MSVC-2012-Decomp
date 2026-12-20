// Global-optimizer SSA rename driver: Lopt rename, then Gopt rename walk.
#include "decls.h"

// Thread-local working state (offsets as in core.cpp's SsaState).
struct GoptTls {
    unsigned char pad_0[0x1145c];
    tagFUNC *curFunc;                                 // 1145c
    unsigned char pad_1[0x114a8 - 0x11460];
    int count114a8;                                   // 114a8
    unsigned char pad_2[0x114e4 - 0x114ac];
    int field_114e4;                                  // 114e4
    unsigned char pad_3[0x114f8 - 0x114e8];
    int field_114f8;                                  // 114f8
};
extern __declspec(thread) GoptTls tls_0;

void __fastcall SsaResetRenameStacks(SSACLASS cls);
void __fastcall SsaLoptRename(tagFUNC *func, int a2, SSACLASS cls);
void __fastcall SsaGoptPushEntry(tagFUNC *func, SSACLASS cls);
void __fastcall SsaGoptOptimize(tagFUNC *func, int, SSACLASS cls);
void __fastcall SsaRealloc(int extra, int which);

// @ 0x1005ff00 open 89% regalloc: the original spills the TLS base to [ebp-4] and keeps func/cls/a2 in ebx/esi/edi (plus a second unused 4-byte local); we spill func instead; original also does not reload edx before SsaGoptOptimize and puts the SsaRealloc call after the ret
void __fastcall SsaGoptRename(tagFUNC *func, int a2, SSACLASS cls)
{
    tls_0.curFunc = func;
    SsaResetRenameStacks(cls);
    SsaLoptRename(func, a2, cls);
    GoptTls *tls = &tls_0;
    tls->field_114e4 = 1;
    if (tls->field_114f8 >= tls->count114a8 / 2)
        SsaRealloc(tls->field_114f8, 0);
    SsaResetRenameStacks(cls);
    SsaGoptPushEntry(func, cls);
    SsaGoptOptimize(func, cls, cls);
}
