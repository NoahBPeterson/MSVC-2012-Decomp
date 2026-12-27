// Lowering: whether a memory-barrier tuple is a truly small one.
#include "fleet/lower_main.h"
#include "context.h"

// @ 0x10046470 forced 0,2,3,4,5,6,7,10,11,12,8,9~,1
int __fastcall LoTrulySmallMB(Tuple *t)
{
    const unsigned limit = 8;
    unsigned base = t->type.BaseType();
    if (base == 6 || base == 7) {
        unsigned short size = (unsigned short)t->type.bits;
        if ((size & 0xfff) != 0 && (size & 0xfff) <= limit) {
            int n = size & 0xfff;
            if ((n & (n - 1)) == 0 && tlsContext.managed == 0 && n > 0) {
                if (n == limit || n <= 2 || n == 4)
                    return 1;
            }
        }
    }
    return 0;
}
