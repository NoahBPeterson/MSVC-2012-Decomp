// MSIL name construction and byte-code pre-pass.
#include "msil.h"
#include "wvm_opcodes.h"

extern unsigned short g_1003be00[];
typedef void (*PrePassHandler)(tagCILMETASCOPE *, unsigned char **, unsigned int *);
extern const unsigned g_10021758[];                // the opcode of the two-byte codes 0xfe xx
extern const unsigned g_100217e0[];                // the opcode of the one-byte codes
extern const PrePassHandler g_100211c8[];

// @ 0x101fa800 exact
void MSILByteCodesPrePass(tagCILMETASCOPE *scope, unsigned char *code, unsigned int length)
{
    while (length) {
        --length;
        unsigned op = *code++;
        unsigned opcode;
        if (op == 0xfe) {
            --length;
            op = *code++;
            if (op >= 0x21) {
                assert(g_1003be00, 0x1327);
                __assume(0);
            }
            opcode = g_10021758[op];
        } else {
            opcode = g_100217e0[op];
        }
        if (opcode == 0x5bb) {
            assert(g_1003be00, 0x132d);
            __assume(0);
        }
        PrePassHandler handler = g_100211c8[opcode - WVM_FIRSTWVM];
        if (handler)
            handler(scope, &code, &length);
    }
}
