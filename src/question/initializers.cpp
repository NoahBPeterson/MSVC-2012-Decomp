// One-word global initialisers from question.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses.
class TupleType {
public:
    unsigned bits;      // the base type from bit 12 up, the size in bytes below
};

extern TupleType g_103fa834;
extern TupleType g_103fa838;

// @ 0x10297390 exact
void sub_10297390()
{
    g_103fa834.bits = 0x2004;
}

// @ 0x102973a0 exact
void sub_102973a0()
{
    g_103fa838.bits = 0x2001;
}
