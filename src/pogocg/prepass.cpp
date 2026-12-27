// POGO call-graph pre-pass on the current function.
// build: ltcg
// The whole-program link sees PogoCgDontProbe's body (below, as in pogocg.obj) and so
// keeps ecx across its calls.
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

struct tagPGDFUNC {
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

extern "C" __declspec(dllimport) unsigned long __stdcall PogoDbReadFunctionChecksum(tagPGDFUNC *pgd);

long __fastcall PogoFgComputeChecksum(tagFUNC *func);
void __fastcall CgRemoveCallees(tagCALLGRAPHNODE *node);
void __fastcall PogoCgExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node);
char *__fastcall und_name_aux(tagSYMBOL *sym, int a2, int a3);
int __cdecl PogoPrint(int code, const char *fmt, ...);
int __fastcall MscCheckAsm(tagFUNC *func);

// The thread's block.
#pragma pack(push, 1)
struct TlsState {
    char pad_0[0xdc5c];          // the struct starts at 0x70 of the block
    tagFUNC *func;               // 0xdccc
    char pad_dcd0[0x24];
    int global_opts;             // 0xdcf4
    char pad_dcf8[0x2c];
    tagSYMBOL *sym;              // 0xdd24
    char pad_dd28[0x2a14];
    int pogo_mode;               // 0x1073c
    char pad_10740[0xd4];
    tagPGDFUNC *pgd;             // 0x10814
    char pad_10818[0x1bdc];
    int wvm;                     // 0x123f4
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_70;
#define tls_dccc  (tls_70.func)
#define tls_dcf4  (tls_70.global_opts)
#define tls_dd24  (tls_70.sym)
#define tls_1073c (tls_70.pogo_mode)
#define tls_10814 (tls_70.pgd)
#define tls_123f4 (tls_70.wvm)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, FWvmSafe;

// The flags of the PGD function, copied out as a struct. The assertion after the copy keeps it a 16-bit value of its own.
static __forceinline PGDFLAGS FlagsOf(tagPGDFUNC *pgd)
{
    PGDFLAGS flags = pgd->flags;
    __assume(pgd != 0);
    return flags;
}

// The body of PogoCgDontProbe as order.cpp has it; its marker is there.
__declspec(noinline) void __fastcall PogoCgDontProbe(tagSYMBOL *sym)
{
    if (tls_1073c == 2)
        tls_1073c = 0;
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
    tagCALLGRAPHNODE *node = tls_dd24->cgnode;
    unsigned long checksum = PogoFgComputeChecksum(tls_dccc);
    if (!flag)
        return;

    if (tls_1073c == 2) {
        if ((long)PogoDbReadFunctionChecksum(tls_10814) != checksum) {
            node->checksum_ok = 0;
            node->pgd_bit = FlagsOf(tls_10814).bit0;
        } else {
            node->checksum_ok = 1;
        }
    }

    CgRemoveCallees(node);
    NoCodeGenPass.value = 0;
    PogoCgExamineFunc(tls_dccc, node);
    NoCodeGenPass.value = 1;

    if (!tls_dcf4 || FWvmSafe.value) {
        DontProbe(tls_dd24);
        PogoPrint(0x7f, kWarnGlobalOpts, und_name_aux(tls_dd24, 0, 1));
    }

    unsigned int flags = tls_dccc->flags_e4;
    if (flags & 0x10000) {
        DontProbe(tls_dd24);
        PogoPrint(0x7f, kWarnThunk, und_name_aux(tls_dd24, 0, 1));
    } else if ((flags & 0x40) && MscCheckAsm(tls_dccc)) {
        DontProbe(tls_dd24);
        PogoPrint(0x7f, kWarnInlineAsm, und_name_aux(tls_dd24, 0, 1));
    } else if (tls_123f4) {
        DontProbe(tls_dd24);
        PogoPrint(0x7f, kWarnWvm, und_name_aux(tls_dd24, 0, 1));
    } else if (tls_dd24->flags_5c & 0x10000000) {
        DontProbe(tls_dd24);
        PogoPrint(0x7f, kWarnNonCpu, und_name_aux(tls_dd24, 0, 1));
    }
    node->probe_bits = 0;
}
