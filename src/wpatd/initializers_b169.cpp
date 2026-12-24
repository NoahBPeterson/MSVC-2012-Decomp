// One-word global initialisers from wpatd.obj. Neither the functions nor the globals have public names. The first two
// globals are tuple types (the base type in bits 12..16, the size in bytes below).
struct tagWPACONSTINFO;
struct tagWPARANGEDESC;
extern int g_103f9868, g_103f9864;
// volatile keeps the original's `mov` of the 0, which would be an `and` otherwise
extern tagWPACONSTINFO *volatile g_103f985c;     // what is known of each SSA name's value
extern tagWPARANGEDESC **volatile g_103f9860;    // the range of each SSA name
extern volatile int g_103f9858;                  // set when the analysis meets one of certain intrinsics

// @ 0x10295280 exact
void sub_10295280()
{
    g_103f9868 = 0x1004;
}

// @ 0x10295290 exact
void sub_10295290()
{
    g_103f9864 = 0x3008;
}

// @ 0x102952a0 exact
void sub_102952a0()
{
    g_103f985c = 0;
}

// @ 0x102952b0 exact
void sub_102952b0()
{
    g_103f9860 = 0;
}

// @ 0x102952c0 exact
void sub_102952c0()
{
    g_103f9858 = 0;
}
