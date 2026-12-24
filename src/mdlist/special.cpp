// Instructions that the listing prints in a form of their own.
#include "fleet/tuple_s065.h"

void __fastcall MdPrintOpcode(Tuple *t);
void __fastcall MdPrintOperand(Tuple *t, Tuple *o, int n);
int __cdecl LiPrint(const char *fmt, ...);

extern const char *const RegName[];
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern const char g_10028578[];     // ", "
extern const char g_10028750[];
extern const char g_1003afd4[];
extern const char g_1003f15c[];
extern const char g_1003f164[];

struct tagSYM {
    char field_0[0x20];
    int reg;
};

// The thread's block: the listing column is at 0x98a0.
#pragma pack(push, 1)
struct TlsState {
    char pad1[0x98a0];
    int column;
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_0;

#define Size(t) (*(unsigned short *)&(t)->type & 0xfff)
#define Sym(leaf) ((tagSYM *)(leaf)->field_28)

// @ 0x10252810 forced reg t135 ecx; reg t233 eax; reg t175 ecx; order 17 4 < 3; order 17 5 < 3
unsigned char __fastcall MdPrintSpecial(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0xa9:
        MdPrintOpcode(t);
        MdPrintOperand(t, t->src, Size(t->src));
        break;
    case 0x94:
    case 0x97:
    case 0xa5:
    case 0xa6:
    case 0xdf:
    case 0xe2:
        MdPrintOpcode(t);
        MdPrintOperand(t, t->src->next, Size(t));
        break;
    case 0xad:
    case 0xae:
    case 0xd4:
    case 0xd7:
        MdPrintOpcode(t);
        MdPrintOperand(t, t->dst, Size(t));
        break;
    case 0xb2:
        MdPrintOpcode(t);
        MdPrintOperand(t, t->src, Size(t));
        break;
    case 0x100:
    case 0x107:
        MdPrintOpcode(t);
        tls_0.column += LiPrint(g_1003f15c);
        MdPrintOperand(t, t->src, 4);
        break;
    case 0xf7:
        return 0;
    case 0xf6:
        MdPrintOpcode(t);
        tls_0.column += LiPrint(g_1003afd4, RegName[Sym(t->dst)->reg]);
        MdPrintOperand(t, t->src, Size(t));
        tls_0.column += LiPrint(g_10028578);
        MdPrintOperand(t, t->src->next, Size(t));
        break;
    case 0x16a:
        MdPrintOpcode(t);
        tls_0.column += LiPrint(g_10028750, *(unsigned char *)&t->field_24);
        break;
    default:
        if (!(Opcode_dope[t->opcode] & 1))
            return 0;
        if (Opcode_oprnum[t->opcode] != 2)
            return 0;
        if (t->src->next->opcode == 0x4fb)
            return 0;
        MdPrintOpcode(t);
        MdPrintOperand(t, t->src->next, Size(t));
        break;
    case 0x4e1:
        MdPrintOpcode(t);
        tls_0.column += LiPrint(g_1003f164, RegName[Sym(t->dst)->reg], RegName[Sym(t->dst->next)->reg]);
        MdPrintOperand(t, t->src, Size(t));
        break;
    case 0x289:
    case 0x28b:
        MdPrintOpcode(t);
        MdPrintOperand(t, t->src, Size(t));
        tls_0.column += LiPrint(g_10028578);
        MdPrintOperand(t, t->src->next, Size(t));
        tls_0.column += LiPrint(g_10028578);
        MdPrintOperand(t, t->src->next->next, 1);
        break;
    case 0x54e:
        break;
    }
    return 1;
}
