// POGO call-graph pre-pass on the current function.
struct tagCALLGRAPHNODE {
    char pad_00[0xfc];
    unsigned int flags_fc;     // 0xfc
};

struct tagPGDFUNC {
    char pad_00[0x16];
    unsigned short bit_16 : 1; // 0x16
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
void __fastcall PogoCgDontProbe(tagSYMBOL *sym);
char *__fastcall und_name_aux(tagSYMBOL *sym, int a2, int a3);
int __cdecl PogoPrint(int code, const char *fmt, ...);
int __fastcall MscCheckAsm(tagFUNC *func);

extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) tagSYMBOL *tls_dd24;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagPGDFUNC *tls_10814;
extern __declspec(thread) int tls_123f4;

extern int NoCodeGenPass;
extern int FWvmSafe;

static const char kWarnGlobalOpts[] = "WRN:\t%s not profiled (global opts disabled)\n";
static const char kWarnThunk[] = "WRN:\t%s not profiled (thunk)\n";
static const char kWarnInlineAsm[] = "WRN:\t%s has 'dangerous' inline asm, won't be profiled\n";
static const char kWarnWvm[] = "WRN:\t%s not profiled (WVM)\n";
static const char kWarnNonCpu[] = "Non CPU func:\t%s not profiled\n";

// @ 0x10209710 open 74% other: whole body (484B vs 511B); every branch, call, flag, offset, and string matches; only LTCG preserving ecx across the 5 PogoCgDontProbe calls (5x mov eax,tls_dd24 reloads) and mov ax/movzx differ
void __fastcall PogoCgPrePass(int flag)
{
    tagCALLGRAPHNODE *node = tls_dd24->cgnode;
    unsigned long checksum = PogoFgComputeChecksum(tls_dccc);
    if (!flag)
        return;

    if (tls_1073c == 2) {
        if ((long)PogoDbReadFunctionChecksum(tls_10814) != checksum) {
            node->flags_fc &= ~0x2000u;
            unsigned short b = tls_10814->bit_16;
            node->flags_fc = (node->flags_fc & ~0x20000u) | ((unsigned int)b << 17);
        } else {
            node->flags_fc |= 0x2000;
        }
    }

    CgRemoveCallees(node);
    NoCodeGenPass = 0;
    PogoCgExamineFunc(tls_dccc, node);
    NoCodeGenPass = 1;

    if (!tls_dcf4 || FWvmSafe) {
        PogoCgDontProbe(tls_dd24);
        tls_dd24->flags_ae |= 0x80;
        PogoPrint(0x7f, kWarnGlobalOpts, und_name_aux(tls_dd24, 0, 1));
    }

    unsigned int flags = tls_dccc->flags_e4;
    if (flags & 0x10000) {
        PogoCgDontProbe(tls_dd24);
        tls_dd24->flags_ae |= 0x80;
        PogoPrint(0x7f, kWarnThunk, und_name_aux(tls_dd24, 0, 1));
    } else if ((flags & 0x40) && MscCheckAsm(tls_dccc)) {
        PogoCgDontProbe(tls_dd24);
        tls_dd24->flags_ae |= 0x80;
        PogoPrint(0x7f, kWarnInlineAsm, und_name_aux(tls_dd24, 0, 1));
    } else if (tls_123f4) {
        PogoCgDontProbe(tls_dd24);
        tls_dd24->flags_ae |= 0x80;
        PogoPrint(0x7f, kWarnWvm, und_name_aux(tls_dd24, 0, 1));
    } else if (tls_dd24->flags_5c & 0x10000000) {
        PogoCgDontProbe(tls_dd24);
        tls_dd24->flags_ae |= 0x80;
        PogoPrint(0x7f, kWarnNonCpu, und_name_aux(tls_dd24, 0, 1));
    }
    node->flags_fc &= ~0xcu;
}
