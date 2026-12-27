// One-word global initialisers from context.obj: each stores one word to
// the global it names. The functions carry their addresses.
// build: /O2
#include "startup.h"

extern "C" void *__cdecl memset(void *, int, unsigned int);
struct State {
    int field_0;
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
};
extern State g_103e7008;
extern TupleType g_103e7000;

// @ 0x10256100 exact
void sub_10256100()
{
    g_103e7008.field_0 = g_103e7000.bits;
    g_103e7008.field_4 = 0;
    g_103e7008.field_8 = 2;
    g_103e7008.field_c = 0;
    g_103e7008.field_10 = 0;
    g_103e7008.field_14 = 0;
    g_103e7008.field_18 = 0;
    g_103e7008.field_1c = 0;
    g_103e7008.field_20 = 0;
    g_103e7008.field_24 = 0;
    g_103e7008.field_28 = 0;
    g_103e7008.field_2c = 0;
    g_103e7008.field_30 = 0;
    memset(g_103e7008.field_31, 0, 0x33);
}

// @ 0x102561a0 exact
TupleType g_103e7004(TY_SIGNED, 4);

// @ 0x102561b0 exact
TupleType g_103e7000(TY_VOID, 0);
