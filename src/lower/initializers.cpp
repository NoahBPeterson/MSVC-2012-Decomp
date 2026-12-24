// build: /O2
// One-word global initialisers from lower.obj: the tuple types that the file uses, and the table of add opcodes. The
// functions and the types have no public names, so they carry their addresses.
// Compiled for speed: /O1 would keep the 3 of the table in a register, the original stores it as an immediate.
class TupleType {
public:
    unsigned bits;      // the base type from bit 12 up, the size in bytes below
};

extern TupleType g_103fa6fc;
extern TupleType g_103fa7a8;
extern TupleType g_103fa7ac;
extern TupleType g_103fa7b0;
extern TupleType g_103fa7b4;
extern TupleType g_103fa7b8;
extern TupleType g_103fa7bc;
extern TupleType g_103fa7c0;
extern TupleType g_103fa7d0;
extern TupleType g_103fa7d4;
extern TupleType g_103fa7d8;
extern TupleType g_103fa7dc;

// One value for each kind of tuple type, read at TupleType::GetIndex().
template <class T> class TypeMap {
public:
    T values[18];
};
extern const TypeMap<unsigned long> LoAddOpcode;

// Fills the table; the entries left out stay 0. The table is const to everybody else.
// @ 0x102970d0 exact
void sub_102970d0()
{
    TypeMap<unsigned long> &map = const_cast<TypeMap<unsigned long> &>(LoAddOpcode);
    map.values[1] = 3;
    map.values[2] = 3;
    map.values[4] = 3;
    map.values[6] = 3;
    map.values[7] = 3;
    map.values[8] = 3;
    map.values[10] = 3;
    map.values[12] = 3;
    map.values[13] = 7;
    map.values[14] = 6;
    map.values[16] = 3;
    map.values[17] = 3;
}

// @ 0x10297150 exact
void sub_10297150()
{
    g_103fa6fc.bits = 0x9000;
}

// @ 0x10297160 exact
void sub_10297160()
{
    g_103fa7d8.bits = 0x5008;
}

// @ 0x10297170 exact
void sub_10297170()
{
    g_103fa7d0.bits = 0x1002;
}

// @ 0x10297180 exact
void sub_10297180()
{
    g_103fa7c0.bits = 0x1004;
}

// @ 0x10297190 exact
void sub_10297190()
{
    g_103fa7b8.bits = 0x1008;
}

// @ 0x102971a0 exact
void sub_102971a0()
{
    g_103fa7a8.bits = 0x1001;
}

// @ 0x102971b0 exact
void sub_102971b0()
{
    g_103fa7dc.bits = 0xf008;
}

// @ 0x102971c0 exact
void sub_102971c0()
{
    g_103fa7b0.bits = 0x2002;
}

// @ 0x102971d0 exact
void sub_102971d0()
{
    g_103fa7b4.bits = 0x2004;
}

// @ 0x102971e0 exact
void sub_102971e0()
{
    g_103fa7bc.bits = 0x2008;
}

// @ 0x102971f0 exact
void sub_102971f0()
{
    g_103fa7ac.bits = 0x2001;
}

// @ 0x10297200 exact
void sub_10297200()
{
    g_103fa7d4.bits = 0xc010;
}
