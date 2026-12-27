// build: /O2
// One-word global initialisers from lower.obj: the tuple types that the file uses, and the table of add opcodes. The
// functions and the types have no public names, so they carry their addresses.
// Compiled for speed: /O1 would keep the 3 of the table in a register, the original stores it as an immediate.
#include "startup.h"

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
TupleType g_103fa6fc(TY_9, 0);

// @ 0x10297160 exact
TupleType g_103fa7d8(TY_FLOAT, 8);

// @ 0x10297170 exact
TupleType g_103fa7d0(TY_SIGNED, 2);

// @ 0x10297180 exact
TupleType g_103fa7c0(TY_SIGNED, 4);

// @ 0x10297190 exact
TupleType g_103fa7b8(TY_SIGNED, 8);

// @ 0x102971a0 exact
TupleType g_103fa7a8(TY_SIGNED, 1);

// @ 0x102971b0 exact
TupleType g_103fa7dc(TY_F, 8);

// @ 0x102971c0 exact
TupleType g_103fa7b0(TY_UNSIGNED, 2);

// @ 0x102971d0 exact
TupleType g_103fa7b4(TY_UNSIGNED, 4);

// @ 0x102971e0 exact
TupleType g_103fa7bc(TY_UNSIGNED, 8);

// @ 0x102971f0 exact
TupleType g_103fa7ac(TY_UNSIGNED, 1);

// @ 0x10297200 exact
TupleType g_103fa7d4(TY_VECTOR_FLOAT, 16);
