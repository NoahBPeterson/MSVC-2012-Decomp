// Accessors for the state hung off a symbol table entry.
#include "fesymbol.h"
#include <intrin.h>
#include "context.h"

class LISTER_BUFFER;
struct _WPAANALYSIS;

enum tagSSR_TYPE {
    SSR_OTHER = 0,
    SSR_FUNC = 14,
};

tagSSR_TYPE __fastcall SsrGetKind(tagSYMBOL *);

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned CodePage, unsigned long dwFlags, const char *lpMultiByteStr,
    int cbMultiByte, unsigned short *lpWideCharStr, int cchWideChar);

// Offsets are read off the disassembly of this object file. The fields live at
// byte offsets that do not follow the natural alignment, so pack the struct.
#pragma pack(push, 1)

struct OutlinedProc {
    char field_0[0x34];
    int field_34;
};

struct WpaHolder {
    char pad_00[0xaa];              // 0x00
    _WPAANALYSIS *wpa;              // 0xaa
};
#pragma pack(pop)

class LISTER_BUFFER {
public:
    char pad_00[0x1c];              // 0x00
    unsigned char closed;           // 0x1c
};

// @ 0x101b2400 exact
unsigned long SSGetFunctionAssignedID(tagSYMBOL *sym)
{
    if (!sym->assignedID)
        sym->assignedID = ++((unsigned long &)tlsContext.tls_f70c);
    return sym->assignedID;
}

// @ 0x10104e80 forced 0,3,1,2
bool SSGetIsOutlined(tagSYMBOL *sym)
{
    return sym->outline && sym->outline->field_34;
}

// @ 0x100f1970 exact
unsigned long SSMarkWasUsed(tagSYMBOL *sym)
{
    return !_interlockedbittestandset((long *)&sym->usageFlags, 0);
}

// @ 0x100f1930 exact
int SSMarkIsInstantiate(tagSYMBOL *sym)
{
    return !_interlockedbittestandset((long *)&sym->instantiationFlags, 5);
}

// @ 0x101e0b70 exact
bool __fastcall SSMarkIsPogoLive(tagSYMBOL *sym)
{
    return !_interlockedbittestandset((long *)&sym->pogoLive, 0);
}

// @ 0x101e0b10 exact
LISTER_BUFFER *__fastcall SSGetClosedListerBuffer(tagSYMBOL *sym)
{
    LISTER_BUFFER *buf = sym->closedBuffer;
    if (buf && buf->closed)
        return buf;
    return 0;
}

// @ 0x101e0b30 exact

unsigned short *__fastcall SSGetUnameW(tagSYMBOL *sym)
{
    CContext *state = &tlsContext;
    __assume(state != 0);                 // keeps the TLS base in a register of its own
    MultiByteToWideChar(0xfde9, 0, sym->name, -1, state->wideName, 0x1020);
    CContext *again = &tlsContext;
    __assume(again != 0);                 // a second base keeps the return address separate
    return again->wideName;
}
