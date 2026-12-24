// Global initialisers from interf.obj. The functions carry their addresses.

struct tagSYMBOL;
struct TupleType {
    volatile unsigned bits;
};

extern tagSYMBOL *volatile g_103e7a94;          // DummyGlobal
extern tagSYMBOL *volatile g_103e7a98;          // DummySafeGlobal
extern TupleType g_103e7a9c;

// @ 0x102573b0 exact
void sub_102573b0()
{
    g_103e7a94 = 0;
}

// @ 0x102573c0 exact
void sub_102573c0()
{
    g_103e7a98 = 0;
}

// @ 0x10257400 exact
void sub_10257400()
{
    g_103e7a9c.bits = 0x1004;
}
