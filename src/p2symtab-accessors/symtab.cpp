// Accessors for the state hung off a symbol table entry.
#include <intrin.h>
#include "context.h"

struct tagSYMBOL;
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
struct tagSYMBOL {
    char pad_00[0x04];              // 0x00
    char *name;                     // 0x04  the name in the source encoding
    char pad_08[0x2e];
    long usageFlags;                // 0x36
    char pad_3a[8];
    long pogoLive;                  // 0x42  bit 0: marked live by PGO
    char pad_46[0x12];              // 0x46
    void *field_58;                 // 0x58
    long instantiationFlags;        // 0x5c
    char pad_60[4];
    unsigned long assignedID;       // 0x64
    char pad_68[0x4a];
    struct OutlineInfo *outline;    // 0xb2
    LISTER_BUFFER *closedBuffer;    // 0xb6
};

struct OutlineInfo {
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
    return !_interlockedbittestandset(&sym->usageFlags, 0);
}

// @ 0x100f1930 exact
int SSMarkIsInstantiate(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->instantiationFlags, 5);
}

// @ 0x101e0b70 exact
bool __fastcall SSMarkIsPogoLive(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->pogoLive, 0);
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
