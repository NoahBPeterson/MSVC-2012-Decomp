// Finding the copy that a table entry stands for.
#include "internal.h"
#include "context.h"

struct CopyMid2 {
    char pad_0[0xc];
    unsigned char field_c;
    char pad_d[0x17];
    tagSYM *field_24;
};
struct CopyOperand {
    char pad_0[8];
    int field_8;
    char pad_c[0x24];
    CopyMid2 *field_30;
};
struct CopyEntry {              // 0x18 bytes
    int field_0;
    int field_4;
    tagBV *field_8;
    int field_c;
    CopyOperand *field_10;
    int field_14;
};

// The table is spelled as ((CopyEntry *&)tlsContext.pasDefinitions) in each address: with a local copy the compiler puts the byte offset first in the
// addressing mode (base and index swapped).
// @ 0x10196810 exact
tagBV *__fastcall GetCopy(tagSYM **out, int index)
{
    unsigned off = index * sizeof(CopyEntry);
    tagBV *bv = *(tagBV **)((char *)((CopyEntry *&)tlsContext.pasDefinitions) + off + 8);
    if (bv) {
        CopyOperand *op = *(CopyOperand **)((char *)((CopyEntry *&)tlsContext.pasDefinitions) + off + 0x10);
        if (op && op->field_8 == 0x510) {
            CopyMid2 *m = op->field_30;
            if (m->field_c == 2) {
                tagSYM *s = m->field_24;
                if (((unsigned char *)s)[9] & 8) {
                    *out = s;
                    return bv;
                }
            }
        }
    }
    return 0;
}
