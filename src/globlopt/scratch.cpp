// The loop optimiser's scratch list: clear it, and free it for good.
#include "context.h"
class Tuple {
public:
    void *vtable;
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall Free(Tuple *t);
};

void LoptScratchClear();

void LoptCalcClear();

// @ 0x1015bb70 exact
void LoptScratchTerm()
{
    LoptScratchClear();
    Tuple::Free(tlsContext.tls_ddec);
    Tuple::Free(tlsContext.tls_ddf0);
    tlsContext.tls_ddec = 0;
    tlsContext.tls_ddf0 = 0;
}
