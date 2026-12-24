// One-word global initialisers from finlower.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses.
class TupleType {
public:
    unsigned bits;      // the base type from bit 12 up, the size in bytes below
};

extern TupleType g_103fa638;
extern TupleType g_103fa63c;
extern TupleType g_103fa640;
extern TupleType g_103fa644;
extern TupleType g_103fa648;
extern TupleType g_103fa64c;
extern TupleType g_103fa650;
extern TupleType g_103fa654;
extern TupleType g_103fa658;
extern TupleType g_103fa65c;

// @ 0x10296dc0 exact
void sub_10296dc0()
{
    g_103fa63c.bits = 0x9000;
}

// @ 0x10296dd0 exact
void sub_10296dd0()
{
    g_103fa638.bits = 0x1004;
}

// @ 0x10296de0 exact
void sub_10296de0()
{
    g_103fa650.bits = 0x2002;
}

// @ 0x10296df0 exact
void sub_10296df0()
{
    g_103fa654.bits = 0x2004;
}

// @ 0x10296e00 exact
void sub_10296e00()
{
    g_103fa65c.bits = 0x2008;
}

// @ 0x10296e10 exact
void sub_10296e10()
{
    g_103fa64c.bits = 0x2001;
}

// @ 0x10296e20 exact
void sub_10296e20()
{
    g_103fa658.bits = 0xc010;
}

// @ 0x10296e30 exact
void sub_10296e30()
{
    g_103fa648.bits = 0xc020;
}

// @ 0x10296e40 exact
void sub_10296e40()
{
    g_103fa644.bits = 0xd020;
}

// @ 0x10296e50 exact
void sub_10296e50()
{
    g_103fa640.bits = 0xe020;
}
