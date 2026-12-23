// MSIL name construction and byte-code pre-pass.
#include "msil.h"

extern unsigned short g_1003be00[];
extern char g_1003beac[];
extern char g_1003beb8[];
extern void __fastcall assert(const unsigned short *, int);
extern int __cdecl sprintf_s(char *, unsigned int, const char *, ...);
extern void (__fastcall *g_opcode_handlers[])(tagCILMETASCOPE *, unsigned char **, unsigned int *);

// @ 0x101fa800 open
// other: original dispatches through three global tables based on the byte code value.
void __fastcall MSILByteCodesPrePass(tagCILMETASCOPE *scope, unsigned char *code, unsigned int count)
{
    while (count) {
        count--;
        unsigned char op = *code++;
        if (op == 0xfe) {
            count--;
            op = *code++;
            if (op >= 0x21) {
                assert(g_1003be00, 0x132d);
                return;
            }
            g_opcode_handlers[op](scope, &code, &count);
        } else {
            unsigned handler = g_opcode_handlers[op] != 0;
            if (!handler)
                assert(g_1003be00, 0x1327);
        }
    }
}
