// src/include/ncolor.h as fleet session s003 wrote it; its files build with this one
// The x64 register allocator (ncolor.obj, ncolormd.obj). New in this compiler: the 2005 and 2008 back ends colour
// registers with other code.
#pragma once
#include "tuple.h"

struct tagNCOLTRANSFERSPILL {
    tagNCOLTRANSFERSPILL *next;
    unsigned block;
};

struct NCOLUSE {
    NCOLUSE *next;
    unsigned position;
};

// A stretch of code in which one value lives in one register.
struct tagNCOLREGION {
    int field_0;
    tagNCOLREGION *shorter;
    int field_8;
    tagNCOLREGION *longer;
    int field_10;
    int field_14;
    NCOLUSE *uses;                                  // sorted by position
    int field_1c[4];
    unsigned start;
    unsigned end;
    int order;
};

struct NCOLDDS {
    int pending;
    int field_4;
    int field_8;
    NCOLDDS *next;
};
