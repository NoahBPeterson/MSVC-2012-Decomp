#include "p2dpc.h"
#include "context.h"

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

// @ 0x10236ef0 exact
void __fastcall SetVLineToDPCallSite()
{
    void *mod = (void *)sub_102342d0();
    unsigned short *name = ((callStubInfo *)mod)->GetModuleName();
    tagFILELIST fl;
    fl.filename = (int)name;
    fl.zero = 0;
    LinSetFilename(&fl);
    ((unsigned long &)tlsContext.sourceLine) = LinSetLinenum((unsigned long)*(int *)((char *)sub_102342d0() + 8));
    unsigned long delta = ((unsigned long &)tlsContext.sourceLine) - tlsContext.func->firstLine;
    ((unsigned long &)tlsContext.line) = (unsigned short)(delta > 0xffff ? 0xffff : delta);
}
