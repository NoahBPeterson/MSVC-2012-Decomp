// Turn a suitable tuple into a zero-producing move.
#include "context.h"
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char pad[3];                    // 0x0d..0x0f
    unsigned short type;            // 0x10
    char pad2[6];                   // 0x12..0x17
    unsigned field_18;              // 0x18
    unsigned field_1c;              // 0x1c
    unsigned field_20;              // 0x20
    char pad3[4];                   // 0x24..0x27
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *__fastcall PrependSrc(Tuple *, Tuple *);
};

void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpAddCcDst(Tuple *);
int __fastcall PpCcLiveAtTuple(Tuple *);
unsigned long __fastcall MapOpcode(unsigned long);

// @ 0x10076230 forced 0,11,12,1,2,3,4,5,6,7,8/9,10; reg dst ecx
int __fastcall PpSsaMovZero(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (src->kind != 7)
        return 0;
    if (1 == (t->type & 0xfff))
        return 0;
    CContext *state = &tlsContext;
    __assume(state != 0); // keeps the pointer to the state in a register of its own
    if (state->favorSpeed != 0) {
        Tuple *dst = t->dst;
        if (dst->kind != 1)
            return 0;
        void *reg = *(void **)&dst->field_28;
        if (!reg || *((unsigned char *)reg + 8) != 1)
            return 0;
    }
    if (src->field_28 != 0 || src->field_2c != 0)
        return 0;
    if (PpCcLiveAtTuple(t))
        return 0;
    if ((t->dst->field_1c & 0x100) != 0)
        return 0;
    SsaRemoveAllUses(t);
    Tuple::PrependSrc(t, t->dst);
    t->src->field_18 = 0;
    PpAddCcDst(t);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(0xa);
    *out = t;
    return 1;
}
