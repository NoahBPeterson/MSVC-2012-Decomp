#include "tuple.h"

struct tagSYMBOL {
    char pad_0[0x18];
    int offset;      // +0x18
};

struct tagSYM {
    char pad_0[0x18];
    int offset;      // +0x18
};

struct tagSOURCEHASH;

struct tagFUNC {
    char pad_0[0x2c];
    tagSYMBOL *field_2c;                 // +0x2c
    char pad_30[0x48 - 0x30];
    int field_48;                       // +0x48
};

struct TagModule {
    char pad_0[0x394];
    int field_394;                      // +0x394
};

struct LiState {
    char pad_0[0x850];
    TagModule *module;                  // +0x850
    char pad_854[0x98a0 - 0x854];
    int column;                         // +0x98a0
    char pad_98a4[0xdcb0 - 0x98a4];
    int field_dcb0;                     // +0xdcb0
    char pad_dcb4[0xdcc4 - 0xdcb4];
    unsigned short *field_dcc4;         // +0xdcc4
};

extern __declspec(thread) LiState tls_0;

extern const char szNewline[];

int __cdecl LiPrint(const char *fmt, ...);
unsigned long __fastcall LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);
unsigned char __fastcall LiFSetNewFile();
void __fastcall LiPrintAssocSrcLines(unsigned long);
unsigned long __fastcall LiPrintLineNum(unsigned long);
void __fastcall LiPrintFeSym(tagSYMBOL *);

// @ 0x101cfdc0 exact
long __fastcall LiPrintLabel(tagFUNC *f, Tuple *t, int *p, unsigned long *q)
{
    long off = ((tagSYMBOL *)t->field_2c)->offset;
    if (t->line) {
        tagSOURCEHASH *hash = 0;
        int addr = f->field_48;
        addr += t->line;
        tls_0.field_dcb0 = LinVirtualToPhysicalExtended(addr, &tls_0.field_dcc4, &hash);
        if (LiFSetNewFile())
            *q = 0;
    }
    unsigned long cur = tls_0.field_dcb0;
    if (*q != cur && cur != 0xfeefee && cur != 0xf00f00) {
        TagModule *mod = tls_0.module;
        *q = cur;
        if (mod->field_394 & 0x10)
            LiPrintAssocSrcLines(cur);
        else
            LiPrintLineNum(cur);
    }
    LiPrintFeSym((tagSYMBOL *)t->field_2c);
    LiPrint(":");
    tls_0.column = 0;
    LiPrint(szNewline);
    return off;
}
