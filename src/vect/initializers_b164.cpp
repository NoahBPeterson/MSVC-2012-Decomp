// One-word global initialisers from vect.obj: the tuple types the vectoriser compares with (the base type in bits
// 12..16, the size in bytes below). Neither the functions nor the globals have public names.
extern int g_103f38c4, g_103f38c8, g_103f38a0, g_103f38bc, g_103f38a8;
extern volatile int g_103f38b8;       // volatile keeps the original's `mov` of the 0, which would be an `and` otherwise

// @ 0x10295060 exact
void sub_10295060()
{
    g_103f38c4 = 0x5004;
}

// @ 0x10295070 exact
void sub_10295070()
{
    g_103f38c8 = 0x5008;
}

// @ 0x10295080 exact
void sub_10295080()
{
    g_103f38b8 = 0;
}

// @ 0x10295090 exact
void sub_10295090()
{
    g_103f38a0 = 0x1004;
}

// @ 0x102950a0 exact
void sub_102950a0()
{
    g_103f38bc = 0x1008;
}

// @ 0x102950b0 exact
void sub_102950b0()
{
    g_103f38a8 = 0x2004;
}
