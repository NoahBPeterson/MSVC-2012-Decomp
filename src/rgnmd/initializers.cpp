// One-word global initialisers from rgnmd.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
extern int g_103fa84c, g_103fa83c, g_103fa848, g_103fa844, g_103fa850, g_103fa840;
// volatile keeps the plain store of 0, where /O1 has `and [mem], 0`; the original's declaration is not known.
extern volatile int g_103fa854;

// @ 0x102973b0 exact
void sub_102973b0()
{
    g_103fa84c = 0x9000;
}

// @ 0x102973c0 exact
void sub_102973c0()
{
    g_103fa854 = 0;
}

// @ 0x102973d0 exact
void sub_102973d0()
{
    g_103fa83c = 0x1004;
}

// @ 0x102973e0 exact
void sub_102973e0()
{
    g_103fa848 = 0x1008;
}

// @ 0x102973f0 exact
void sub_102973f0()
{
    g_103fa844 = 0x1001;
}

// @ 0x10297400 exact
void sub_10297400()
{
    g_103fa850 = 0x2001;
}

// @ 0x10297410 exact
void sub_10297410()
{
    g_103fa840 = 0x8000;
}
