// Why a function cannot be compiled to MSIL.
#include "fleet/mdmiscw_wvm.h"
#include "context.h"

tagSYMBOL *get_nonimport(tagSYMBOL *sym);
unsigned short *und_namew(tagSYMBOL *sym, int);
unsigned short *__NMSG_TEXT(unsigned number);
void __cdecl warning(unsigned level, int number, ...);
void __cdecl error(int number, ...);
void RemoveOrPatchReloc(tagSYMBOL *sym, unsigned long, int, int);

static __forceinline unsigned ImportedOf(tagSYMBOL *s) { unsigned v = s->imported; __assume(s != 0); return v; }

static __forceinline void ErrorOf(unsigned short *name, unsigned short *text)
{
    if (tlsContext.module->field_398 & 1)
        error(0x1d8, name, text);
    else
        error(0x15d, name, text);
}
// An error after which nothing more is generated for the function.
static __forceinline void Fatal(unsigned short *name, unsigned number)
{
    error(0x15a, name, __NMSG_TEXT(number));
    tagSYMBOL *func = tlsContext.funcSymbol;
    func->field_36 &= ~1;
    func->flags_5c &= ~0x20;
    tlsContext.funcSymbol->flags_5c |= 0x1000000;
    RemoveOrPatchReloc(tlsContext.funcSymbol, 0, 0, 0);
}

// @ 0x101f7c10 forced frame align pad
void WvmMessage(int warn, int reasons, tagSYMBOL *sym)
{
    reasons &= ~0x3000;
    for (int bit = 1; reasons; bit += bit) {
        int reason = bit & reasons;
        if (!reason)
            continue;
        unsigned short *name = und_namew(ImportedOf(sym) ? get_nonimport(sym) : sym, 0);
        unsigned short *text;
        switch (reason) {
        case 0x200: text = __NMSG_TEXT(0xdd); break;
        case 0x100: text = __NMSG_TEXT(0xe0); break;
        case 0x40: text = __NMSG_TEXT(0xe8); break;
        case 0x10: text = __NMSG_TEXT(0xe2); break;
        case 8: text = __NMSG_TEXT(0xdf); break;
        case 1: text = __NMSG_TEXT(0xe6); break;
        case 0x400: text = __NMSG_TEXT(0xe1); break;
        case 0x8000: text = __NMSG_TEXT(0xea); break;
        case 0x20000: text = __NMSG_TEXT(0xf4); break;
        case 0x4000: text = __NMSG_TEXT(0xe7); break;
        case 0x20: Fatal(name, 0xe3); return;
        case 0x40000: Fatal(name, 0xf6); return;
        case 0x10000: Fatal(name, 0xed); return;
        case 0x800: Fatal(name, 0xe4); return;
        default: __assume(0); // The original compares with none of the other bits.
        }
        if (reason == 0x10 || !warn)
            ErrorOf(name, text);
        else
            warning(3, 0x319, name, text);
        reasons &= ~bit;
    }
}
