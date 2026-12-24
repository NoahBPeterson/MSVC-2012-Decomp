// Global initialisers from vect_cg_md.obj: the operand types that the vector code uses, the size in the low 12 bits and
// the base type above. Neither the functions nor their globals have public names, so both carry their addresses.
extern int g_103fa874;
extern int g_103fa888;
extern int g_103fa87c;
extern int g_103fa898;
extern int g_103fa894;
extern int g_103fa89c;
extern int g_103fa880;
extern int g_103fa878;
extern int g_103fa884;
extern int g_103fa88c;
extern int g_103fa890;

// @ 0x10297490 exact
void sub_10297490()
{
    g_103fa874 = 0x5004;      // float
}

// @ 0x102974a0 exact
void sub_102974a0()
{
    g_103fa888 = 0x5008;      // double
}

// @ 0x102974b0 exact
void sub_102974b0()
{
    g_103fa87c = 0x1004;      // signed, 4 bytes
}

// @ 0x102974c0 exact
void sub_102974c0()
{
    g_103fa898 = 0x1008;      // signed, 8 bytes
}

// @ 0x102974d0 exact
void sub_102974d0()
{
    g_103fa894 = 0x2004;      // unsigned, 4 bytes
}

// @ 0x102974e0 exact
void sub_102974e0()
{
    g_103fa89c = 0x2008;      // unsigned, 8 bytes
}

// @ 0x102974f0 exact
void sub_102974f0()
{
    g_103fa880 = 0xc010;      // vector of floats, 16 bytes
}

// @ 0x10297500 exact
void sub_10297500()
{
    g_103fa878 = 0xc008;      // vector of floats, 8 bytes
}

// @ 0x10297510 exact
void sub_10297510()
{
    g_103fa884 = 0xd010;      // vector of doubles, 16 bytes
}

// @ 0x10297520 exact
void sub_10297520()
{
    g_103fa88c = 0xe010;      // vector of integers, 16 bytes
}

// @ 0x10297530 exact
void sub_10297530()
{
    g_103fa890 = 0xe008;      // vector of integers, 8 bytes
}
