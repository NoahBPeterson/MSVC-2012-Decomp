// One instruction's line in the listing: the opcode and its operands.
#include "fleet/tuple_s065.h"

void __fastcall LiSetColumn(int n);
int __cdecl LiPrint(const char *fmt, ...);
unsigned char __fastcall MdPrintSpecial(Tuple *t);
void __fastcall MdPrintOpcode(Tuple *t);
void __fastcall MdPrintOperand(Tuple *t, Tuple *o, int n);

extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern const char g_10028578[];     // ", "

// The thread's block: the listing column is at 0x98a0.
#pragma pack(push, 1)
struct TlsState {
    char pad1[0x98a0];
    int column;
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_0;

// @ 0x10251bf0 forced 0,1,2,3,4,5,6,7,8,9,11,10,12; speed off; shrinkwrap off; counts entry=0 bi@45.0=0:0:0 fill; reg t226 ecx
int __fastcall MdPrintInstr(Tuple *t, char *s)
{
    LiSetColumn(8);
    if (!MdPrintSpecial(t)) {
        MdPrintOpcode(t);
        int n = (signed char)Opcode_oprnum[t->opcode];
        if (n > 0) {
            Tuple *op = (Opcode_dope[t->opcode] & 0x800) ? t->dst : t->src;
            MdPrintOperand(t, op, *(unsigned short *)&op->type & 0xfff);
            if (n > 1) {
                tls_0.column += LiPrint(g_10028578);
                if (op == t->dst)
                    op = t->src;
                else
                    op = op->next;
                MdPrintOperand(t, op, *(unsigned short *)&op->type & 0xfff);
                --n;
                while (--n) {
                    tls_0.column += LiPrint(g_10028578);
                    op = op->next;
                    MdPrintOperand(t, op, *(unsigned short *)&op->type & 0xfff);
                }
            }
        }
    }
    return 1;
}
