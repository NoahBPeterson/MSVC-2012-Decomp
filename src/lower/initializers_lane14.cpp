// Initialisers of lower.obj's own copies of five vector tuple types.
// The functions and the types have no public names, so they carry their addresses.
class TupleType { public: unsigned bits; }; // bits 0..11: the size, 12..16: the base type

extern TupleType g_103fa7e0; // base type 0xd, 16 bytes
extern TupleType g_103fa7e4; // base type 0xe, 16 bytes
extern TupleType g_103fa7c4; // base type 0xc, 32 bytes
extern TupleType g_103fa7c8; // base type 0xd, 32 bytes
extern TupleType g_103fa7cc; // base type 0xe, 32 bytes

// @ 0x10297210 exact
void sub_10297210()
{
    g_103fa7e0.bits = 0xd010;
}

// @ 0x10297220 exact
void sub_10297220()
{
    g_103fa7e4.bits = 0xe010;
}

// @ 0x10297230 exact
void sub_10297230()
{
    g_103fa7c4.bits = 0xc020;
}

// @ 0x10297240 exact
void sub_10297240()
{
    g_103fa7c8.bits = 0xd020;
}

// @ 0x10297250 exact
void sub_10297250()
{
    g_103fa7cc.bits = 0xe020;
}
