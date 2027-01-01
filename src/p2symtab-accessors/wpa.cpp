// The whole-program link lets the compiler see that SsrGetKind leaves ecx and edx alone.
// build: ltcg
#include "fesymbol.h"

struct _WPAANALYSIS;

enum tagSSR_TYPE {
    SSR_OTHER = 0,
    SSR_FUNC = 14,
};

__declspec(noinline) tagSSR_TYPE __fastcall SsrGetKind(tagSYMBOL *sym)
{
    return (tagSSR_TYPE)*(unsigned char *)((char *)sym + 0x34);
}

#pragma pack(push, 1)

struct WpaHolder {
    char pad_00[0xaa];              // 0x00
    _WPAANALYSIS *wpa;              // 0xaa
};
#pragma pack(pop)

// @ 0x10114f40 exact
_WPAANALYSIS *SSGetWpaAnalysis(tagSYMBOL *sym)
{
    if (SsrGetKind(sym) != SSR_FUNC)
        return 0;
    WpaHolder *holder = (WpaHolder *)sym->field_58;
    return holder ? holder->wpa : 0;
}

// @ 0x101e0b80 exact
_WPAANALYSIS *__fastcall SSSetWpaAnalysis(tagSYMBOL *sym, _WPAANALYSIS *wpa)
{
    if (SsrGetKind(sym) != SSR_FUNC)
        return 0;
    WpaHolder *holder = (WpaHolder *)sym->field_58;
    if (!holder)
        return 0;
    holder->wpa = wpa;
    return wpa;
}
