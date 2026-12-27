#include "lur.h"
#include "context.h"

// The unrolling state a loop carries in its tagLUR.
struct PeelState {
    char field_0[0x18];
    int count_18;
    char field_1c[0xc];
    int field_28;
};

// @ 0x101ab860 forced 0,8,9/1,2,3,4,5,6,7
int __fastcall LurDeterminePeel(tagLOOP *loop)
{
    if (tlsContext.tls_ef8c && tlsContext.profileMode == 2) {
        PeelState *s = (PeelState *)loop->lur;
        int n = s->count_18;
        if (n <= 6)
            return n;
        if (s->field_28 <= 0x1c && n < 12)
            return n;
    } else if (tlsContext.tls_ef8c) {
        return 3;
    }
    return 0;
}
