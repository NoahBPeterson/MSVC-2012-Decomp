// Emits an immediate call instruction with optional relative fixup.
#include "context.h"
struct tagSYMBOL;

class Tuple {
public:
    char pad_00[0x24];
    tagSYMBOL *sym;        // 0x24
};

void __fastcall code_fixrelative(unsigned long off, tagSYMBOL *sym);
void __fastcall value(__int64 val, int size);

static __forceinline void Fix(unsigned long offset, tagSYMBOL *sym)
{
    __assume(sym != 0);
    if (tlsContext.fixups)
        code_fixrelative(offset, sym);
}
// @ 0x100c45f0 forced 0,1,2,4,5/3
void __fastcall immedcall(Tuple *t, int size, int disp)
{
    tagSYMBOL *sym = t->sym;
    Fix(((int &)tlsContext.codeCursor) - ((int &)tlsContext.tls_115c0), sym);
    if (size == 6) {
        value(0, 2);
        value((__int64)disp, 4);
    } else {
        value((__int64)disp, size);
    }
}
