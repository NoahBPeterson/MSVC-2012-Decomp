// The conversions from each base type, and their start-up functions.
// build: /O2
// /O2: the original stores every constant directly; /O1 would share repeated ones in a register.
#include "startup_table.h"
#include "basetypemap.h"

template <class T> __forceinline BaseTypeMap<T>::BaseTypeMap(T a0, T a1, T a2, T a3, T a4, T a5, T a6)
{
    volatile T *to = map;               // as in startup.h
    to[0] = a0;
    to[1] = a1;
    to[2] = a2;
    to[3] = a3;
    to[4] = a4;
    to[5] = a5;
    to[6] = a6;
}

// Source base type 5.
// @ 0x102956d0 exact
BaseTypeMap<LoCvtOp> g_103fa048(LO_CVT_NONE, LO_CVT_C, LO_CVT_D, LO_CVT_E,
                                LO_CVT_E, LO_CVT_F, LO_CVT_NONE);

// Source base type 0.
// @ 0x10295720 exact
BaseTypeMap<LoCvtOp> g_103f9f08(LO_CVT_NONE, LO_CVT_NONE, LO_CVT_NONE, LO_CVT_NONE,
                                LO_CVT_NONE, LO_CVT_NONE, LO_CVT_NONE);

// Source base type 1.
// @ 0x10295770 exact
BaseTypeMap<LoCvtOp> g_103f9f48(LO_CVT_NONE, LO_CVT_0, LO_CVT_1, LO_CVT_2,
                                LO_CVT_2, LO_CVT_3, LO_CVT_NONE);

// Source base type 6.
// @ 0x102957c0 exact
BaseTypeMap<LoCvtOp> g_103fa088(LO_CVT_NONE, LO_CVT_NONE, LO_CVT_NONE, LO_CVT_10,
                                LO_CVT_10, LO_CVT_NONE, LO_CVT_NONE);

// Source base type 3.
// @ 0x10295810 exact
BaseTypeMap<LoCvtOp> g_103f9fc8(LO_CVT_NONE, LO_CVT_8, LO_CVT_9, LO_CVT_A,
                                LO_CVT_A, LO_CVT_B, LO_CVT_NONE);

// Source base type 2.
// @ 0x10295860 exact
BaseTypeMap<LoCvtOp> g_103f9f88(LO_CVT_NONE, LO_CVT_4, LO_CVT_5, LO_CVT_6,
                                LO_CVT_6, LO_CVT_7, LO_CVT_NONE);

// Source base type 4.
// @ 0x102958b0 exact
BaseTypeMap<LoCvtOp> g_103fa008(LO_CVT_NONE, LO_CVT_8, LO_CVT_9, LO_CVT_A,
                                LO_CVT_A, LO_CVT_B, LO_CVT_NONE);
