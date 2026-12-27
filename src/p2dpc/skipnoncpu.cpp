// build: /Zc:wchar_t-
// Emits a minimal placeholder stub for a non-CPU function skipped during code generation.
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

extern __declspec(thread) tagSYMBOL *tls_dd24;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) void *tls_f704;
extern __declspec(thread) tagFUNC *tls_dcd0;

extern "C" void __cdecl _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

// @ 0x10237030 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void __fastcall SkipCodeGenForNonCPUFunc(tagSYMBOL *sym)
{
    ModStartFunction(sym);
    startproc(sym);
    WvmInitFuncFlags(tls_dd24);
    tagFUNC *fn = RdrReadProc(tls_dd24);
    if (tls_123f4)
        return; // tls_123f4 set: nothing is emitted (meaning of the flag not known).
    if (!fn)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x2f6e);
    tls_dccc = fn;
    _WriteBarrier(); // Keep the current function store ahead of the context reset.
    tls_dcbc = 0;
    tls_f704 = fn->field_18;
    FgBuildFlowGraphMinimal(fn, false);
    FgNumberBlocksHelper(fn->fg, fn->sym, 1);
    FgFreeExistingGraph(fn);
    tls_dcd0 = fn;
    WrnEmitWarnings(fn);
    DATABUF *buf = sub_10236f60(sym, 4);
    unsigned int stub = 0xcc000000;
    buf->Write((const char *)&stub, 4);
    sub_1022c8a0(sym, buf);
}
