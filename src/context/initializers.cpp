// One-word global initialisers from context.obj: each stores one word to
// the global it names. The functions carry their addresses.
// build: /O2
#include "startup.h"

extern "C" void *__cdecl memset(void *, int, unsigned int);
extern TupleType g_103e7000;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct State {
    TupleType type;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    unsigned char field_30;
    char field_31[0x33];
    // Without the barrier c2 puts the numbers into the data when it compiles the file (startup.h).
    State() : type((_ReadWriteBarrier(), g_103e7000))
    {
        field_4 = 0;
        field_8 = 2;
        field_c = 0;
        field_10 = 0;
        field_14 = 0;
        field_18 = 0;
        field_1c = 0;
        field_20 = 0;
        field_24 = 0;
        field_28 = 0;
        field_2c = 0;
        field_30 = 0;
        memset(field_31, 0, sizeof field_31);
    }
};

// @ 0x10256100 exact
State g_103e7008;

// @ 0x102561a0 exact
TupleType g_103e7004(TY_SIGNED, 4);

// @ 0x102561b0 exact
TupleType g_103e7000(TY_VOID, 0);
