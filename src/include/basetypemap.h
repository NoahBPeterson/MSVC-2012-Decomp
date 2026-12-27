#pragma once
// How WvmLoConvert (lower/savant_b50.cpp) converts a value for the managed code: one map for each base type of the source,
// with an entry for each base type of the destination.
enum LoCvtOp {
    LO_CVT_0, LO_CVT_1, LO_CVT_2, LO_CVT_3, LO_CVT_4, LO_CVT_5, LO_CVT_6, LO_CVT_7,
    LO_CVT_8, LO_CVT_9, LO_CVT_A, LO_CVT_B, LO_CVT_C, LO_CVT_D, LO_CVT_E, LO_CVT_F,
    LO_CVT_10, LO_CVT_NONE,         // the last: there is no such conversion
};

template <class T> class BaseTypeMap {
public:
    T map[16];                      // by base type, of which only the first seven have a conversion
    BaseTypeMap(T a0, T a1, T a2, T a3, T a4, T a5, T a6);
    T operator[](unsigned base) const { return map[base]; }
};

extern BaseTypeMap<LoCvtOp> g_103f9f08, g_103f9f48, g_103f9f88, g_103f9fc8, g_103fa008, g_103fa048, g_103fa088;  // from base types 0 to 6
extern BaseTypeMap<const BaseTypeMap<LoCvtOp> *> g_103fa0c8;                                                     // all seven
