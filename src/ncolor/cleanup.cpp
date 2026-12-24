// Cleanup of a load candidate.
#include "fleet/tuple_s003.h"

struct tagNCOLLOAD {
    char field_0[8];                                // 0x0
    Tuple *field_8;                                 // 0x8
    char field_c[8];                                // 0xc
    unsigned field_14;                              // 0x14
    char field_18[4];                               // 0x18
    unsigned field_1c;                              // 0x1c
};

extern __declspec(thread) Tuple **tls_f654;
void NColRemoveDummyComponentUses(Tuple *, Tuple *, unsigned);

// @ 0x100c64b0 forced 0,2/1; frame align pad
void NColCleanupLoad(tagNCOLLOAD *load)
{
    unsigned kind = load->field_1c & 0xf;
    if (kind == 4) {
        unsigned reg = load->field_14;
        NColRemoveDummyComponentUses(tls_f654[reg], load->field_8, reg);
    }
}
