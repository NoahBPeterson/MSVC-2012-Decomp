// Global initialisers from ncolormd.obj: the TupleType constants ncolormd.obj
// keeps for itself, and the table of the type of each register class, which is
// filled from three of them. Neither the functions nor their globals have
// public names, so both carry their addresses.
struct TupleType {
    int bits;
};

extern int g_103fa33c, g_103fa344, g_103fa340;
extern TupleType g_103fa324, g_103fa328, g_103fa32c;
extern TupleType g_103fa330[3];                 // indexed by register class

// @ 0x10296420 exact
void sub_10296420()
{
    g_103fa324.bits = 0x1008;
}

// @ 0x10296430 exact
void sub_10296430()
{
    g_103fa32c.bits = 0xf008;
}

// @ 0x10296440 exact
void sub_10296440()
{
    g_103fa33c = 0x8000;
}

// @ 0x10296450 exact
void sub_10296450()
{
    g_103fa328.bits = 0xc020;
}

// @ 0x10296460 exact
void sub_10296460()
{
    g_103fa344 = 0xd020;
}

// @ 0x10296470 exact
void sub_10296470()
{
    g_103fa340 = 0xe020;
}

// @ 0x10296480 exact
void sub_10296480()
{
    g_103fa330[0] = g_103fa324;
    g_103fa330[1] = g_103fa328;
    g_103fa330[2] = g_103fa32c;
}
