// build: ltcg /EHs-c-
// tagMOD::tagMOD: initializes the module table global MainMod (globals.obj).
#include "startup_table.h"
#include <new>

template <class T> class InterlockedMax {
public:
    InterlockedMax();
    volatile T value;
};

struct tagMOD {
    tagMOD();

    int field_0;
    int field_4;
    int field_8;
    char pad_c[0x10 - 0xc];
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    InterlockedMax<unsigned long> maxima[127];       // 0x2c
    int field_228;
    int field_22c;
    int field_230;
    int field_234;
    int field_238;
    int field_23c;
    int field_240;
    int field_244;
    int field_248;
    int field_24c;
    int field_250;
    int field_254;
    int field_258;
    char pad_25c[0x2b0 - 0x25c];
    int field_2b0;
    char pad_2b4[0x2bc - 0x2b4];
    int field_2bc;
    int field_2c0;
    int field_2c4;
    char pad_2c8[0x2d0 - 0x2c8];
    int field_2d0;
    int field_2d4;
    int field_2d8;
    int field_2dc;
    int field_2e0;
    int field_2e4;
    int field_2e8;
    int field_2ec;
    int field_2f0;
    char pad_2f4[0x328 - 0x2f4];
    int field_328;
    int field_32c;
    int field_330;
    int field_334;
    int field_338;
    int field_33c;
    int field_340;
    int field_344;
    int field_348;
    int field_34c;
    int field_350;
    int field_354;
    int field_358;
    unsigned short field_35c;
    char pad_35e[0x360 - 0x35e];
    int field_360;
    unsigned char field_364, field_365;                // two bytes: their zero is not the one of the 16-bit members
    char pad_366[0x36c - 0x366];
    int field_36c;
    int field_370;
    int field_374;
    int field_378;
    int field_37c;
    int field_380;
    int field_384;
    char pad_388[0x38c - 0x388];
    int field_38c;
    unsigned short field_390;
    char pad_392[0x39c - 0x392];
    int field_39c;
    char pad_3a0[0x3a4 - 0x3a0];
    unsigned short version[4];                         // 0x3a4: four numbers, joined into two stores
    char pad_3ac[0x3b0 - 0x3ac];
};

// @ 0x100ec7c0 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no
tagMOD::tagMOD()
    : field_0(0), field_4(0), field_8(0), field_10(0), field_14(0), field_18(0), field_1c(0), field_20(0), field_24(0), field_28(0)
{
    field_228 = 0;
    field_22c = 0;
    field_230 = 0;
    field_234 = 0;
    field_238 = 0;
    field_23c = 0;
    field_240 = 0;
    field_244 = 0;
    field_248 = 0;
    field_24c = 0;
    field_250 = 0;
    field_254 = 0;
    field_258 = 0;
    field_2b0 = 0;
    field_2bc = 0;
    field_2c0 = 0;
    field_2c4 = 0;
    field_2d0 = 0;
    field_2d4 = 0;
    field_2d8 = 0;
    field_2dc = 0;
    field_2e0 = 0;
    field_2e4 = 0;
    field_2e8 = 0;
    field_2ec = 0;
    field_2f0 = 0;
    field_328 = 0;
    field_32c = 0;
    field_330 = 0;
    field_334 = 0;
    field_338 = 0;
    field_33c = 0;
    field_340 = 0;
    field_344 = 0;
    field_348 = 0;
    field_34c = 0;
    field_350 = 0;
    field_354 = 0;
    field_358 = 0;
    field_35c = 0;
    field_360 = 0;
    field_364 = 0;
    field_365 = 0;
    field_36c = 0;
    field_370 = 0;
    field_374 = 0;
    field_378 = 0;
    field_37c = 0;
    field_380 = 0;
    field_384 = 0;
    field_38c = 0;
    field_390 = 0;
    field_39c = 0;
    version[0] = 0;
    version[1] = 0;
    version[2] = 0;
    version[3] = 0;
}

// The only object of the type. Its constructor call lets the link put the address of MainMod into the constructor.
// @ 0x10256ac0 exact
tagMOD MainMod;

// The compiler has more arrays of objects, of other sizes. One of them has to be here, or the link sees that the
// constructor iterator is always given the same values and stops passing them.
struct ArrayElement {
    ArrayElement();
    char pad[12];
};

void *MakeArray(void *memory, unsigned n)
{
    return ::new (memory) ArrayElement[n];
}
