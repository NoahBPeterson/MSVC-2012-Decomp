// build: /O2
// One-word global initialisers from getattr.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses. Compiled for speed: /O1 would store the zero of
// g_103e7378 with a shorter "and", the original has a plain mov.
class TupleType {
public:
    unsigned bits;      // the base type from bit 12 up, the size in bytes below
};

extern TupleType g_103e7374;
extern TupleType g_103e7378;
extern TupleType g_103e737c;
extern TupleType g_103e7380;
extern TupleType g_103e7384;
extern TupleType g_103e7388;
extern TupleType g_103e738c;
extern TupleType g_103e7390;
extern TupleType g_103e7394;
extern TupleType g_103e7398;

// @ 0x10256620 exact
void sub_10256620()
{
    g_103e7374.bits = 0x5004;
}

// @ 0x10256630 exact
void sub_10256630()
{
    g_103e7398.bits = 0x7000;
}

// @ 0x10256640 exact
void sub_10256640()
{
    g_103e7378.bits = 0;
}

// @ 0x10256650 exact
void sub_10256650()
{
    g_103e7394.bits = 0x8000;
}

// @ 0x10256660 exact
void sub_10256660()
{
    g_103e737c.bits = 0xc010;
}

// @ 0x10256670 exact
void sub_10256670()
{
    g_103e7380.bits = 0xd010;
}

// @ 0x10256680 exact
void sub_10256680()
{
    g_103e7384.bits = 0xe010;
}

// @ 0x10256690 exact
void sub_10256690()
{
    g_103e7388.bits = 0xc020;
}

// @ 0x102566a0 exact
void sub_102566a0()
{
    g_103e7390.bits = 0xd020;
}

// @ 0x102566b0 exact
void sub_102566b0()
{
    g_103e738c.bits = 0xe020;
}
