#include "p2dpc.h"

struct tagFILELIST {
    int pad[2];
    int filename;   // 0x8
    int zero;       // 0xc
};

struct tagFUNC {
    char field_0[0x48];
    unsigned long firstLine;   // 0x48
};

unsigned long __fastcall LinSetFilename(tagFILELIST *);
unsigned long __fastcall LinSetLinenum(unsigned long);

struct callStubInfo *__fastcall sub_102342d0();

struct TlsState {
    char pad_0[0xdcb0];
    unsigned long line;      // +0xdcb0
    char pad_dcb4[8];
    unsigned long vline;     // +0xdcbc
    char pad_dcc0[0xc];
    tagFUNC *func;           // +0xdccc
};

extern __declspec(thread) TlsState tls_0;

// @ 0x10236ef0 exact
void __fastcall SetVLineToDPCallSite()
{
    void *mod = (void *)sub_102342d0();
    unsigned short *name = ((callStubInfo *)mod)->GetModuleName();
    tagFILELIST fl;
    fl.filename = (int)name;
    fl.zero = 0;
    LinSetFilename(&fl);
    tls_0.line = LinSetLinenum((unsigned long)*(int *)((char *)sub_102342d0() + 8));
    unsigned long delta = tls_0.line - tls_0.func->firstLine;
    tls_0.vline = (unsigned short)(delta > 0xffff ? 0xffff : delta);
}
