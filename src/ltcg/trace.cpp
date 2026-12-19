// Ltcg status reporting, mbyte tracing, and comdat queries.

struct tagSCOPE;
struct tagSYMBOL {
    char pad_0[0xc];
    tagSCOPE *field_c;        // 0x0c
    char pad_10[0x10];        // 0x10..0x1f
    union {
        unsigned char field_20;   // 0x20, byte flags
        unsigned field_20dword;   // the same dword, bit 0x20000000
    };
};
struct tagSCOPE {
    char pad[0x4b];
    unsigned char field_4b;   // 0x4b
    char pad2[0x16];          // 0x4c..0x61
    unsigned char field_62;   // 0x62
};

extern int g_103e7f74;        // next free byte in the mbyte buffer
extern char *g_103e7f88;      // mbyte buffer
extern int g_103e7f8c;        // mbyte tracing enabled
extern unsigned g_103e7f78;   // status values for the COM notification
extern unsigned g_103e7f7c;
extern unsigned g_103e7f80;
extern volatile unsigned g_103e7f84;
void __fastcall UtcCOMUpdateStatus(unsigned long a, unsigned long b);

// Writes a byte string into the mbyte buffer, or just skips over it when tracing is off.
// @ 0x101007e0 open 78% schedule: one byte: the store is [edx+eax] here where the original has [eax+edx]; the
// buffer pointer has to land in the SIB base and the position in the index, and no spelling tried does that
void __fastcall LtcgWriteMbyte(const char *bytes, int count)
{
    if (g_103e7f8c) {
        if (count) {
            do {
                int pos = g_103e7f74++;
                g_103e7f88[pos] = *bytes++;
            } while (--count != 0);
        }
    } else {
        g_103e7f74 += count;
    }
}

// Reports the current link status through the COM notifier.
// @ 0x10194a90 open 58% other: the original reserves two stack slots (push ecx twice) and stores the g_103e7f7c
// value into one; this build reserves one. The volatile read of g_103e7f84 is the original's; here it comes
// after the call instead of before
void __fastcall LtcgUpdateStatus(void)
{
    volatile unsigned last = g_103e7f7c;
    unsigned unused;
    UtcCOMUpdateStatus(g_103e7f80, g_103e7f78);
    (void)g_103e7f84;
}

// Whether a symbol is a comdat, and which kind of it.
// @ 0x101997d0 open 100% regalloc: the build loads sym->field_c into eax where the original reuses ecx (the
// register sym dies in); with it the two loads of the store block stand in the other order and the epilogue is
// shared instead of repeated
void __fastcall LtcgGetSymComdat(tagSYMBOL *sym, int *out, unsigned char *outByte)
{
    if (sym->field_20 & 0x20) {
        *out = 1;
        if (sym->field_20dword & 0x20000000) {
            *outByte = 2;
        } else if (sym->field_c->field_4b == 7) {
            *outByte = sym->field_c->field_62;
        } else {
            *outByte = 2;
        }
    } else {
        *out = 0;
    }
}
