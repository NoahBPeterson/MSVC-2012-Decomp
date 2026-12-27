#pragma once
// One module (compiland) of the program, as far as it is known. MainMod is the one that the options of the command line describe;
// ModSetModuleFlags (mod/subq_100fdad0.cpp) copies them to every other. Many files still have a definition of their own with
// the fields they use.
struct tagSSRMAP;
struct tagSYMLIST;
struct tagCORSIG;

struct PchInfo {
    char field_0[0x14];
    unsigned short *name;                   // 0x14: of the precompiled header
};

// Three numbers that are always copied together.
struct ModuleNumbers { unsigned a, b, c; };

struct ModuleFlags388 {
    unsigned : 3;
    unsigned bit3 : 1;
    unsigned : 28;
};

struct ModuleFlags394 {
    unsigned bit0 : 1;
    unsigned bit1 : 1;
    unsigned bit2 : 1;
    unsigned bit3 : 1;
    unsigned bit4 : 1;
    unsigned bit5 : 1;
    unsigned bit6 : 1;
    unsigned bits7 : 3;
    unsigned bit10 : 1;
    unsigned bit11 : 1;
    unsigned bit12 : 1;
    unsigned bit13 : 1;
    unsigned bit14 : 1;
    unsigned bit15 : 1;
    unsigned bit16 : 1;
    unsigned bit17 : 1;
    unsigned bit18 : 1;
    unsigned bits19 : 3;
    unsigned bit22 : 1;
    unsigned bit23 : 1;
    unsigned : 1;
    unsigned bit25 : 1;
    unsigned bit26 : 1;
    unsigned bit27 : 1;
    unsigned bit28 : 1;
    unsigned bit29 : 1;
    unsigned : 1;
    unsigned bit31 : 1;
};

struct ModuleFlags398 {
    unsigned bit0 : 1;
    unsigned bit1 : 1;
    unsigned bit2 : 1;
    unsigned bit3 : 1;
    unsigned bit4 : 1;
    unsigned bit5 : 1;
    unsigned bit6 : 1;
    unsigned bit7 : 1;
    unsigned bit8 : 1;
    unsigned bit9 : 1;
    unsigned bit10 : 1;
    unsigned bit11 : 1;
    unsigned bit12 : 1;
    unsigned : 1;
    unsigned bit14 : 1;
    unsigned bit15 : 1;
    unsigned bits16 : 4;
    unsigned bit20 : 1;
    unsigned bit21 : 1;
    unsigned bit22 : 1;
    unsigned bits23 : 4;
    unsigned bits27 : 4;
    unsigned bit31 : 1;
};

struct tagMOD {
    tagMOD *next;                           // 0x00
    void *name;                             // 0x04: of the object file
    void *field_8;                          // 0x08
    tagSSRMAP **ssrMap;                     // 0x0c
    char field_10[8];                       // 0x10
    tagSYMLIST *toBeEmitted;                // 0x18
    tagSYMLIST *emitTail;                   // 0x1c
    char field_20[0x2b0 - 0x20];            // 0x20
    PchInfo *precompiledHeader;             // 0x2b0
    char field_2b4[0x2d4 - 0x2b4];          // 0x2b4
    unsigned field_2d4;                     // 0x2d4
    char field_2d8[0x32c - 0x2d8];          // 0x2d8
    tagCORSIG **corSigTable;                // 0x32c
    unsigned field_330;                     // 0x330
    unsigned field_334;                     // 0x334
    unsigned field_338;                     // 0x338
    char field_33c[0x348 - 0x33c];          // 0x33c
    int language;                           // 0x348
    unsigned field_34c;                     // 0x34c
    unsigned field_350;                     // 0x350
    unsigned field_354;                     // 0x354
    char field_358[4];                      // 0x358
    unsigned short field_35c;               // 0x35c
    char field_35e[2];                      // 0x35e
    ModuleNumbers field_360;                // 0x360
    char field_36c[0x388 - 0x36c];          // 0x36c
    union { ModuleFlags388 bits388; unsigned flags388; };   // 0x388
    unsigned field_38c;                     // 0x38c
    char field_390[4];                      // 0x390
    union { ModuleFlags394 bits394; unsigned flags394; };   // 0x394
    union { ModuleFlags398 bits398; int flags398; };        // 0x398
    char field_39c[0x3a4 - 0x39c];          // 0x39c
    unsigned short version[4];              // 0x3a4
    char field_3ac[4];                      // 0x3ac
};
extern tagMOD MainMod;
