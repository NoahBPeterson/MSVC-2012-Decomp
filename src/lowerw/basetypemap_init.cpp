// Initialisers of lowerw.obj's maps from a pair of base types to a conversion, one map for each source base type.
// The functions have no public names, so they carry their addresses.
// build: /O2
// /O2: the original stores every constant directly; /O1 would share repeated ones in a register.

// What WvmLoConvert (0x101b0520) does for a pair of base types; 0x11: there is no such conversion.
enum LoCvtOp {
    LO_CVT_0, LO_CVT_1, LO_CVT_2, LO_CVT_3, LO_CVT_4, LO_CVT_5, LO_CVT_6, LO_CVT_7,
    LO_CVT_8, LO_CVT_9, LO_CVT_A, LO_CVT_B, LO_CVT_C, LO_CVT_D, LO_CVT_E, LO_CVT_F,
    LO_CVT_10, LO_CVT_NONE,
};

template <class T> class BaseTypeMap {
public:
    T map[7];       // by destination base type

    __forceinline void Set(T a1, T a2, T a3, T a4, T a5, T a6, T a7)
    {
        map[0] = a1;
        map[1] = a2;
        map[2] = a3;
        map[3] = a4;
        map[4] = a5;
        map[5] = a6;
        map[6] = a7;
    }
};

extern BaseTypeMap<LoCvtOp> g_103f9f08, g_103f9f48, g_103f9f88, g_103f9fc8,
                            g_103fa008, g_103fa048, g_103fa088;     // source base types 0 to 6

// Source base type 5.
// @ 0x102956d0 exact
void sub_102956d0()
{
    g_103fa048.Set(LO_CVT_NONE, LO_CVT_C, LO_CVT_D, LO_CVT_E,
                   LO_CVT_E, LO_CVT_F, LO_CVT_NONE);
}

// Source base type 0.
// @ 0x10295720 exact
void sub_10295720()
{
    g_103f9f08.Set(LO_CVT_NONE, LO_CVT_NONE, LO_CVT_NONE, LO_CVT_NONE,
                   LO_CVT_NONE, LO_CVT_NONE, LO_CVT_NONE);
}

// Source base type 1.
// @ 0x10295770 exact
void sub_10295770()
{
    g_103f9f48.Set(LO_CVT_NONE, LO_CVT_0, LO_CVT_1, LO_CVT_2,
                   LO_CVT_2, LO_CVT_3, LO_CVT_NONE);
}

// Source base type 6.
// @ 0x102957c0 exact
void sub_102957c0()
{
    g_103fa088.Set(LO_CVT_NONE, LO_CVT_NONE, LO_CVT_NONE, LO_CVT_10,
                   LO_CVT_10, LO_CVT_NONE, LO_CVT_NONE);
}

// Source base type 3.
// @ 0x10295810 exact
void sub_10295810()
{
    g_103f9fc8.Set(LO_CVT_NONE, LO_CVT_8, LO_CVT_9, LO_CVT_A,
                   LO_CVT_A, LO_CVT_B, LO_CVT_NONE);
}

// Source base type 2.
// @ 0x10295860 exact
void sub_10295860()
{
    g_103f9f88.Set(LO_CVT_NONE, LO_CVT_4, LO_CVT_5, LO_CVT_6,
                   LO_CVT_6, LO_CVT_7, LO_CVT_NONE);
}

// Source base type 4.
// @ 0x102958b0 exact
void sub_102958b0()
{
    g_103fa008.Set(LO_CVT_NONE, LO_CVT_8, LO_CVT_9, LO_CVT_A,
                   LO_CVT_A, LO_CVT_B, LO_CVT_NONE);
}
