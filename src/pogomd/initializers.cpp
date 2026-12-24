// One-word global initialisers from pogomd.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses.
class TupleType {
public:
    unsigned bits;      // the base type from bit 12 up, the size in bytes below
};

extern TupleType g_103fa2a0;
extern TupleType g_103fa2a4;
extern TupleType g_103fa294;
extern TupleType g_103fa298;
extern TupleType g_103fa29c;
extern TupleType g_103fa2a8;

// @ 0x102961e0 exact
void sub_102961e0()
{
    g_103fa2a0.bits = 0x9000;
}

// @ 0x102961f0 exact
void sub_102961f0()
{
    g_103fa2a4.bits = 0x1004;
}

// @ 0x10296200 exact
void sub_10296200()
{
    g_103fa294.bits = 0x1008;
}

// @ 0x10296210 exact
void sub_10296210()
{
    g_103fa298.bits = 0x2004;
}

// @ 0x10296220 exact
void sub_10296220()
{
    g_103fa29c.bits = 0x2008;
}

// @ 0x10296230 exact
void sub_10296230()
{
    g_103fa2a8.bits = 0x8000;
}
