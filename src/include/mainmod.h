#pragma once
#include "module.h"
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

extern tagMOD MainMod;
