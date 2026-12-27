// build: /GS
// Display information about an exception.
#include <cstring>

struct _EXCEPTION_POINTERS;
void __fastcall GetDllName(_EXCEPTION_POINTERS *, unsigned short *);
void __cdecl fatalnoexit(int code, ...);

// @ 0x101d43f0 forced frame align pad
void __fastcall DisplayExceptionInformation(unsigned long code, _EXCEPTION_POINTERS *ep)
{
    unsigned short name[0x104];
    switch (code) {
    case 0xc0000005:                    // access violation
        fatalnoexit(1, (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\main.c", 0xd3);
        break;
    case 0xc06d007e:                    // delay-load: module not found
        memset(name, 0, sizeof(name));
        GetDllName(ep, name);
        fatalnoexit(0x15e, name);
        break;
    case 0xc06d007f:                    // delay-load: procedure not found
        memset(name, 0, sizeof(name));
        GetDllName(ep, name);
        fatalnoexit(0x15f, name);
        break;
    case 0xc00000fd:                    // stack overflow
        fatalnoexit(0x3f);
        break;
    default:
        fatalnoexit(1, (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\main.c", 0xd3);
        break;
    }
}
