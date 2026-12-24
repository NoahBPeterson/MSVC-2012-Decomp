// Removing the initialization type from a block-move tuple.
#include "accessors.h"

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 7 an integer constant
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned char field_14[0x1c - 0x14];
    unsigned operandFlags;          // 0x1c
    unsigned char field_20[0x28 - 0x20];
    unsigned value;                 // 0x28: a constant's value, here the bits of a type
    unsigned field_2c;
    Tuple *src;                     // 0x30
    unsigned char field_34[0x48 - 0x34];
    unsigned short field_48;        // 0x48

    static void RemoveSrc(Tuple *instr, Tuple *leaf);
};

CHECKED_READ(field_48)
CHECKED_READ(next)

// The WVM flag is a field of the thread state, which starts at TLS offset 8.
struct WvmState {
    char pad[0x123ec];
    int wvm;
};
extern __declspec(thread) WvmState tls_8;

extern TupleType g_103e790c;

// @ 0x101a4b80 forced 0,1,3,4,2~,5,6/7,8; counts entry=1000 L5#1=1000/0 L10#1=100/1000 L11#1=1000/100 bi@17.0=0:0:0 fill; speed off; reg t ebx; reg ___$ReturnUdt edi; order 2 2 < 3
TupleType __fastcall LoptRemoveBlockMoveInitType(Tuple *t, unsigned char *p)
{
    volatile unsigned kept;     // the original keeps the value on the stack over the call
    unsigned bits;
    WvmState *state = &tls_8;
    if (state->wvm != 0 && Read_field_48(t) == 0xad) {
        *p = 1;
        bits = t->src->next->type.bits;
    } else {
        kept = bits = g_103e790c.bits;
        for (Tuple *x = t->src; x; x = Read_next(x)) {
            if (x->kind == 7) {
                kept = x->value;
                *p = (unsigned char)((x->operandFlags >> 13) & 1);
                Tuple::RemoveSrc(t, x);
                bits = kept;
                break;
            }
        }
    }
    TupleType result;
    result.bits = bits;
    return result;
}
