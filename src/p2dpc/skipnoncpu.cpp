// build: /Zc:wchar_t-
// Emits a minimal placeholder stub for a non-CPU function skipped during code generation.
#include "context.h"
struct tagSYMBOL;
struct tagFLOWGRAPH;
struct tagFUNC {
    tagSYMBOL *sym;     // 0x00
    int pad_04;         // 0x04
    tagFLOWGRAPH *fg;   // 0x08
    char pad_0c[0x0c];
    void *field_18;     // 0x18
};

struct DATABUF {
    void Write(const char *data, unsigned int size);
};

void __fastcall ModStartFunction(tagSYMBOL *sym);
void __fastcall startproc(tagSYMBOL *sym);
void __fastcall WvmInitFuncFlags(tagSYMBOL *sym);
tagFUNC *__fastcall RdrReadProc(tagSYMBOL *sym);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *fn, bool flag);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *fg, tagSYMBOL *sym, int flag);
void __fastcall FgFreeExistingGraph(tagFUNC *fn);
void __fastcall WrnEmitWarnings(tagFUNC *fn);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
DATABUF *__fastcall sub_10236f60(tagSYMBOL *sym, int size);
void __fastcall sub_1022c8a0(tagSYMBOL *sym, DATABUF *buf);

extern "C" void __cdecl _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

// @ 0x10237030 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void __fastcall SkipCodeGenForNonCPUFunc(tagSYMBOL *sym)
{
    ModStartFunction(sym);
    startproc(sym);
    WvmInitFuncFlags(tlsContext.funcSymbol);
    tagFUNC *fn = RdrReadProc(tlsContext.funcSymbol);
    if (tlsContext.managed)
        return; // tlsContext.managed set: nothing is emitted (meaning of the flag not known).
    if (!fn)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x2f6e);
    tlsContext.func = fn;
    _WriteBarrier(); // Keep the current function store ahead of the context reset.
    tlsContext.line = 0;
    ((void *&)tlsContext.funcSymtab) = fn->field_18;
    FgBuildFlowGraphMinimal(fn, false);
    FgNumberBlocksHelper(fn->fg, fn->sym, 1);
    FgFreeExistingGraph(fn);
    tlsContext.tls_dcd0 = fn;
    WrnEmitWarnings(fn);
    DATABUF *buf = sub_10236f60(sym, 4);
    unsigned int stub = 0xcc000000;
    buf->Write((const char *)&stub, 4);
    sub_1022c8a0(sym, buf);
}
