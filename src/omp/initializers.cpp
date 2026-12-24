// One-word global initialisers from omp.obj: the TupleType constants omp.obj
// keeps for itself. Neither the functions nor their globals have public names,
// so both carry their addresses.
extern int g_103e81ec, g_103e81dc, g_103e81e4, g_103e81e8, g_103e81e0;
extern volatile int g_103e81d8;                 // volatile: a plain zero becomes `and [m], 0`

// @ 0x10284900 exact
void sub_10284900()
{
    g_103e81ec = 0x1002;
}

// @ 0x10284910 exact
void sub_10284910()
{
    g_103e81dc = 0x1004;
}

// @ 0x10284920 exact
void sub_10284920()
{
    g_103e81e4 = 0x1008;
}

// @ 0x10284930 exact
void sub_10284930()
{
    g_103e81e8 = 0x1001;
}

// @ 0x10284940 exact
void sub_10284940()
{
    g_103e81e0 = 0x8000;
}

// @ 0x10284950 exact
void sub_10284950()
{
    g_103e81d8 = 0;
}
