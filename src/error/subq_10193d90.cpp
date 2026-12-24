// build: ltcg /GS /Oi /Zc:wchar_t-
// message (error.obj): prints one diagnostic, "file(line) : error C1234: text".
#include <string.h>
#include <wchar.h>

struct tagSOURCEHASH;

#pragma pack(push, 1)
struct FunctionSymbol {
    char field_0[0x3b];
    unsigned flags_3b;                          // bit 15: no warnings, bit 20: from a template
    char field_3f[0x54 - 0x3f];
    FunctionSymbol **origin;                    // 0x54
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x398];
    unsigned char flags_398;                    // 2: templates can switch their warnings off
};

// The compiler's thread state from offset 0x60 of the thread's block, where the link of this file puts it.
struct ThreadState {
    char field_60[0x850 - 0x60];
    tagMOD *module;                             // 0x850
    const unsigned short *moduleName;           // 0x854
    char field_858[0xdcac - 0x858];
    int preprocessed;                           // 0xdcac: lines have to be looked up in the line table
    unsigned long line;                         // 0xdcb0
    char field_dcb4[0xdcb8 - 0xdcb4];
    unsigned long lastLine;                     // 0xdcb8
    char field_dcbc[0xdcc4 - 0xdcbc];
    const unsigned short *file;                 // 0xdcc4
    char field_dcc8[0xdd24 - 0xdcc8];
    FunctionSymbol *function;                   // 0xdd24
};
extern __declspec(thread) ThreadState tls_60;

// A global that worker threads may not write.
class ValidateNoWorkerWrite {};
template<typename T, typename V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

__declspec(noreturn) void assert(const unsigned short *, int);
void __cdecl format(unsigned short *out, int size, const unsigned short *text, ...);
unsigned long LinVirtualToPhysicalExtended(unsigned long line, unsigned short **file, tagSOURCEHASH **hash);
void OutputToStdErr(const unsigned short *text);
void LtcgReportMessage(int code, unsigned short *text);

// The original reads the module and its name again at each use, and takes the two bits out before it tests them.
__forceinline tagMOD *CurrentModule() { return *(tagMOD *volatile *)&tls_60.module; }
__forceinline const unsigned short *CurrentModuleName() { return *(const unsigned short *volatile *)&tls_60.moduleName; }
__forceinline int NoWarnings(const FunctionSymbol *function)
{
    int bit = function->flags_3b >> 15 & 1;
    __assume(function != 0);
    return bit;
}
__forceinline int IsInstantiated(const FunctionSymbol *function)
{
    int bit = function->flags_3b >> 20 & 1;
    __assume(function != 0);
    return bit;
}

// The physical line and file of a line of the preprocessed source.
__forceinline unsigned long PhysicalLine(unsigned long line, unsigned short **file)
{
    tagSOURCEHASH *hash = 0;
    return LinVirtualToPhysicalExtended(line, file, &hash);
}

enum { FatalError = 1000, InternalError = 1001, Error = 2000 };

// The real one writes the text and its arguments into the buffer. Defining it here under whole-program optimisation
// gives the call the convention the original has (buffer and capacity in ecx and edx, the rest on the stack for the
// caller to release) while keeping the public name.
static volatile int g_formatSink;
__declspec(noinline) void __cdecl do_format(unsigned short *out, int size, const unsigned short *text, int narrow, char *args)
{
    g_formatSink = narrow + *(int *)args;
    memset(out, 0, size);                       // the real one keeps none of the caller-saved registers
    while ((*out++ = *text++) != 0)
        ;
}

// @ 0x10193d90 forced 0,2,3,9,10,12,14,15,16,17,18,22,23,24,25,26,29,30,31,34,35,36,37,38,40,41,42,44,43,27,28,32/1,4,5,6,7,8,11,13,19,20,21,39,33; frame align pad+callee; reg t365 edx; reg _kind$1 ebx
void __cdecl message(int kind, int number, unsigned short *text, int narrow, char *args)
{
    unsigned short buffer[0x121e];
    unsigned short *out = buffer;
    unsigned short *physicalFile = 0;
    int internal = 0;
    unsigned short *const end = buffer + 0x121e;

    if (kind == InternalError) {
        internal = 1;
        kind = FatalError;
    }
    FunctionSymbol *function = tls_60.function;
    if (CurrentModule() && (CurrentModule()->flags_398 & 2) && function && IsInstantiated(function) && kind != FatalError) {
        FunctionSymbol *origin = *function->origin;
        if (origin && NoWarnings(origin))
            return;
    }

    buffer[0] = 0;
    const unsigned short *file;
    unsigned long line = tls_60.line;
    if (tls_60.preprocessed) {
        if (!line)
            line = tls_60.lastLine + 1;
        line = PhysicalLine(line, &physicalFile);
        file = physicalFile;
    } else {
        file = tls_60.file;
    }
    if (file) {
        if (*file) {
            format(buffer, 0x121e, L"%s(%ld) : ", file, line);
            out = buffer + wcslen(buffer);
        }
    } else if (CurrentModuleName()) {
        format(buffer, 0x121e, L"%s : ", CurrentModuleName());
        out = buffer + wcslen(buffer);
    }

    if (kind) {
        const unsigned short *prefix;
        switch (kind) {
        case FatalError:
            prefix = L"fatal error";
            break;
        case Error:
            prefix = L"error";
            break;
        default:
            prefix = L"warning";
            break;
        }
        unsigned short *code = out + wcslen(prefix);
        if (code >= end)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x244);
        wcscpy_s(out, end - out, prefix);
        format(code, end - code, L" %c%d: ", 'C', number + kind);
        out = code + wcslen(code);
    }
    do_format(out, end - out, text, narrow, args);
    wcscat_s(buffer, 0x121e, L"\n");
    if (Ltcg.value) {
        if (out + 1 >= end)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x27a);
        if (internal)
            LtcgReportMessage(Error, buffer);
        else
            LtcgReportMessage(kind, buffer);
    } else {
        OutputToStdErr(buffer);
    }
}

void __cdecl report(int kind, int number, unsigned short *text, ...)
{
    message(kind, number, text, 0, (char *)(&text + 1));
}

void __cdecl report_narrow(int kind, int number, unsigned short *text, ...)
{
    message(kind, number, text, 1, (char *)(&text + 1));
}

// Another caller with other constants, so that the link keeps capacity and narrow as arguments of do_format.
void __cdecl print_elsewhere(const unsigned short *text, ...)
{
    unsigned short buffer[64];
    do_format(buffer, 64, text, 1, (char *)(&text + 1));
}
