// Printing the name of an instruction, with its size suffix or condition.
#include "fleet/tuple_s065.h"

char *__fastcall MdGetOpcodeSuffix(int n);
char *__fastcall MdGetSymStorageSz(int n);
int __cdecl LiPrint(const char *fmt, ...);
void __fastcall LiIndent(int n);

extern const char *const Opcode_name[];
extern const char *const CondCodeName[];
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern const char g_10028320[];     // "%s"
extern const char g_1003f170[];
extern const char g_1003f174[];

// The thread's block: the listing column is at 0x98a0.
#pragma pack(push, 1)
struct TlsState {
    char pad1[0x98a0];
    int column;
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_0;

static inline unsigned short TypeSize(Tuple *t)
{
    return *(unsigned short *)&t->type & 0xfff;
}

// @ 0x10251e10 exact
void __fastcall MdPrintOpcode(Tuple *t)
{
    const char *suffix = 0;
    const char *name;
    switch ((unsigned)t->opcode) {
    case 0x74:
        name = MdGetSymStorageSz(TypeSize(t));
        break;
    case 0xf5:
    case 0xf6:
        name = Opcode_name[0xf4];
        break;
    case 0xf7:
    case 0x11e:
        name = Opcode_name[t->opcode];
        break;
    case 0xfe:
        if (TypeSize(t) == 4)
            suffix = MdGetOpcodeSuffix(4);
        name = Opcode_name[t->opcode];
        break;
    case 0xff:
    case 0x100:
        name = g_1003f170;
        suffix = CondCodeName[t->condition & 0x1f];
        break;
    case 0x158:
    case 0x161:
        name = Opcode_name[0x13b];
        break;
    case 0x15d:
        name = Opcode_name[0x15b];
        break;
    case 0x162:
        name = Opcode_name[0x160];
        break;
    case 0x16a:
        name = g_1003f174;
        break;
    case 0x1d5:
    case 0x1fe:
        suffix = MdGetOpcodeSuffix(8);
        name = Opcode_name[t->opcode];
        break;
    case 0x4f:
    case 0xf9:
    case 0x128:
    case 0x153:
    case 0x171:
    case 0x209:
    case 0x20a:
    case 0x20b:
    case 0x20c:
    case 0x20d:
    case 0x20e:
    case 0x20f:
    case 0x21c:
    case 0x29c:
        suffix = MdGetOpcodeSuffix(TypeSize(t));
        // fall through
    default:
        name = Opcode_name[t->opcode];
        break;
    }
    int column = tls_0.column;
    tls_0.column += LiPrint(g_10028320, name);
    if (suffix)
        tls_0.column += LiPrint(g_10028320, suffix);
    if (Opcode_oprnum[t->opcode] > 0 || (Opcode_dope[t->opcode] & 0x100) || t->opcode == 0x16a)
        LiIndent(column - tls_0.column + 8);
}
