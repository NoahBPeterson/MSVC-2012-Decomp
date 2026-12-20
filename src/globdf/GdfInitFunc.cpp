// globdf.obj: reset the per-function data-flow state before a global data-flow pass.
#include <string.h>

struct tagBV {
    void *bits;                                     // 0
    unsigned char cBit;                             // 4
};

enum tagMEMPOOL { MEMPOOL_TEMP = 0xc };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

struct SymBlock {
    SymBlock *next;                                 // 0x0
    char *end;                                      // 0x4: one past the last symbol
    char pad_8[0x4];
    char first[1];                                  // 0xc: symbols of 0x64 bytes each
};

struct TlsRoot {
    char pad_0[0x10];
    SymBlock *blocks;                               // 0x10
    char pad_14[0x34];
    void *field_48;                                 // 0x48
};

struct ExprNode {
    char pad_0[4];
    ExprNode *next;                                 // 0x4
    char pad_8[0x1c];
    unsigned short field_24;                        // 0x24
};

struct FuncUnit { char pad_0[0x1c]; ExprNode *exprs; };
struct FuncRoot { FuncUnit *unit; };

struct tagFUNC {
    char pad_0[8];
    FuncRoot *field_8;                              // 0x8
};

extern __declspec(thread) unsigned char tls_0[0x13000];
#define tls_11534 (*(TlsRoot **)&tls_0[0x11534])
#define tls_dd4c (*(void **)&tls_0[0xdd4c])
#define tls_dd50 (*(tagBV **)&tls_0[0xdd50])
#define tls_de4c (*(void **)&tls_0[0xde4c])

// @ 0x10187dc0 open 94% schedule: profiled block order: the original tests the inner loop at the top (jmp back) and pushes edi/esi after the TLS setup, with no pre-check before the loops; this build inverts both loops
void __fastcall GdfInitFunc(tagFUNC *func)
{
    for (SymBlock *b = tls_11534->blocks; b; b = b->next) {
        for (char *s = b->first; s < b->end; s += 0x64) {
            if (s[8] != 0x10) {
                memset(s + 0x34, 0, 0x30);
                if (s[8] != 9)
                    *(unsigned *)(s + 0x2c) = 0;
            }
        }
    }
    tls_dd4c = tls_11534->field_48;
    tagBV *bv = BvAllocPbv(MEMPOOL_TEMP);
    bv->cBit = 0xc;
    tls_dd50 = bv;
    for (ExprNode *e = func->field_8->unit->exprs; e; e = e->next)
        e->field_24 = 0;
    tls_de4c = 0;
}
