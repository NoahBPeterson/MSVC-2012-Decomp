// src/include/ncolor.h as main has it; files written against that version build with this one
// The x64 register allocator (ncolor.obj, ncolormd.obj). New in this compiler: the 2005 and 2008 back ends colour
// registers with other code.
#pragma once
#include "ncolregion.h"
#include "ncolranges.h"
#include "tuple.h"

struct tagNCOLTRANSFERSPILL {
    tagNCOLTRANSFERSPILL *next;
    unsigned block;
};


// A stretch of code in which one value lives in one register.

struct NCOLDDS {
    int pending;
    int field_4;
    int field_8;
    NCOLDDS *next;
};
