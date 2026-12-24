// build: /O2
// One-word global initialisers from intrinfo.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses. Compiled for speed: /O1 would store the zero of
// g_103e7ed8 with a shorter "and", the original has a plain mov.
class TupleType {
public:
    unsigned bits;      // the base type from bit 12 up, the size in bytes below
};

extern TupleType g_103e7ea0;
extern TupleType g_103e7ea4;
extern TupleType g_103e7ea8;
extern TupleType g_103e7eac;
extern TupleType g_103e7eb0;
extern TupleType g_103e7eb4;
extern TupleType g_103e7eb8;
extern TupleType g_103e7ebc;
extern TupleType g_103e7ec0;
extern TupleType g_103e7ec4;
extern TupleType g_103e7ec8;
extern TupleType g_103e7ecc;
extern TupleType g_103e7ed4;
extern TupleType g_103e7ed8;

// @ 0x10283bf0 exact
void sub_10283bf0()
{
    g_103e7ea0.bits = 0x5004;
}

// @ 0x10283c00 exact
void sub_10283c00()
{
    g_103e7ea4.bits = 0x5008;
}

// @ 0x10283c10 exact
void sub_10283c10()
{
    g_103e7ec0.bits = 0x500a;
}

// @ 0x10283c20 exact
void sub_10283c20()
{
    g_103e7ed8.bits = 0;
}

// @ 0x10283c30 exact
void sub_10283c30()
{
    g_103e7eac.bits = 0x1002;
}

// @ 0x10283c40 exact
void sub_10283c40()
{
    g_103e7eb0.bits = 0x1004;
}

// @ 0x10283c50 exact
void sub_10283c50()
{
    g_103e7ecc.bits = 0x1008;
}

// @ 0x10283c60 exact
void sub_10283c60()
{
    g_103e7ea8.bits = 0x1001;
}

// @ 0x10283c70 exact
void sub_10283c70()
{
    g_103e7ec8.bits = 0x3008;
}

// @ 0x10283c80 exact
void sub_10283c80()
{
    g_103e7eb4.bits = 0x3004;
}

// @ 0x10283c90 exact
void sub_10283c90()
{
    g_103e7ebc.bits = 0x2002;
}

// @ 0x10283ca0 exact
void sub_10283ca0()
{
    g_103e7ec4.bits = 0x2004;
}

// @ 0x10283cb0 exact
void sub_10283cb0()
{
    g_103e7eb8.bits = 0x2008;
}

// @ 0x10283cc0 exact
void sub_10283cc0()
{
    g_103e7ed4.bits = 0x2001;
}
