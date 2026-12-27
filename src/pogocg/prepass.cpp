// POGO call-graph pre-pass on the current function.
// build: ltcg
// The whole-program link sees PogoCgDontProbe's body (below, as in pogocg.obj) and so
// keeps ecx across its calls.
#include "context.h"
struct tagCALLGRAPHNODE {
    char pad_00[0xfc];
    unsigned int flags_lo : 2;    // 0xfc
    unsigned int probe_bits : 2;
    unsigned int flags_4 : 9;
    unsigned int checksum_ok : 1; // 0x2000
    unsigned int flags_e : 3;
    unsigned int pgd_bit : 1;     // 0x20000
    unsigned int flags_hi : 14;
};

struct PGDFLAGS {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct tagPGDFUNCRECORD {
    char pad_00[0x16];
    PGDFLAGS flags;               // 0x16
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0x58];
    tagCALLGRAPHNODE *cgnode;  // 0x58
    unsigned int flags_5c;     // 0x5c
    char pad_60[0x4e];
    unsigned int flags_ae;     // 0xae
};
#pragma pack(pop)

struct tagFUNC {
    char pad_00[0xe4];
    unsigned int flags_e4;     // 0xe4
};

extern "C" __declspec(dllimport) unsigned long __stdcall PogoDbReadFunctionChecksum(tagPGDFUNCRECORD *pgd);

long __fastcall PogoFgComputeChecksum(tagFUNC *func);
void __fastcall CgRemoveCallees(tagCALLGRAPHNODE *node);
void __fastcall PogoCgExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node);
char *__fastcall und_name_aux(tagSYMBOL *sym, int a2, int a3);
int __cdecl PogoPrint(int code, const char *fmt, ...);
int __fastcall MscCheckAsm(tagFUNC *func);

// The thread's block.
#pragma pack(push, 1)
#pragma pack(pop)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, FWvmSafe;

// The flags of the PGD function, copied out as a struct. The assertion after the copy keeps it a 16-bit value of its own.
static __forceinline PGDFLAGS FlagsOf(tagPGDFUNCRECORD *pgd)
{
    PGDFLAGS flags = pgd->flags;
    __assume(pgd != 0);
    return flags;
}

// The body of PogoCgDontProbe as order.cpp has it; its marker is there.
__declspec(noinline) void __fastcall PogoCgDontProbe(tagSYMBOL *sym)
{
    if (tlsContext.profileMode == 2)
        tlsContext.profileMode = 0;
    sym->flags_ae |= 0x900;
}

// Not probed, and marked so.
static __forceinline void DontProbe(tagSYMBOL *sym)
{
    PogoCgDontProbe(sym);
    sym->flags_ae |= 0x80;
}

static const char kWarnGlobalOpts[] = "WRN:\t%s not profiled (global opts disabled)\n";
static const char kWarnThunk[] = "WRN:\t%s not profiled (thunk)\n";
static const char kWarnInlineAsm[] = "WRN:\t%s has 'dangerous' inline asm, won't be profiled\n";
static const char kWarnWvm[] = "WRN:\t%s not profiled (WVM)\n";
static const char kWarnNonCpu[] = "Non CPU func:\t%s not profiled\n";

// @ 0x10209710 exact
void __fastcall PogoCgPrePass(int flag)
{
    tagCALLGRAPHNODE *node = tlsContext.funcSymbol->cgnode;
    unsigned long checksum = PogoFgComputeChecksum(tlsContext.func);
    if (!flag)
        return;

    if (tlsContext.profileMode == 2) {
        if ((long)PogoDbReadFunctionChecksum(tlsContext.tls_10814) != checksum) {
            node->checksum_ok = 0;
            node->pgd_bit = FlagsOf(tlsContext.tls_10814).bit0;
        } else {
            node->checksum_ok = 1;
        }
    }

    CgRemoveCallees(node);
    NoCodeGenPass.value = 0;
    PogoCgExamineFunc(tlsContext.func, node);
    NoCodeGenPass.value = 1;

    if (!tlsContext.optimizing || FWvmSafe.value) {
        DontProbe(tlsContext.funcSymbol);
        PogoPrint(0x7f, kWarnGlobalOpts, und_name_aux(tlsContext.funcSymbol, 0, 1));
    }

    unsigned int flags = tlsContext.func->flags_e4;
    if (flags & 0x10000) {
        DontProbe(tlsContext.funcSymbol);
        PogoPrint(0x7f, kWarnThunk, und_name_aux(tlsContext.funcSymbol, 0, 1));
    } else if ((flags & 0x40) && MscCheckAsm(tlsContext.func)) {
        DontProbe(tlsContext.funcSymbol);
        PogoPrint(0x7f, kWarnInlineAsm, und_name_aux(tlsContext.funcSymbol, 0, 1));
    } else if (tlsContext.managed) {
        DontProbe(tlsContext.funcSymbol);
        PogoPrint(0x7f, kWarnWvm, und_name_aux(tlsContext.funcSymbol, 0, 1));
    } else if (tlsContext.funcSymbol->flags_5c & 0x10000000) {
        DontProbe(tlsContext.funcSymbol);
        PogoPrint(0x7f, kWarnNonCpu, und_name_aux(tlsContext.funcSymbol, 0, 1));
    }
    node->probe_bits = 0;
}
