// Global initialisers from inline.obj: its private copies of common tuple types (kind in the high bits, size in
// the low ones). The functions carry their addresses.
struct TupleType {
    volatile unsigned bits;
};
extern TupleType g_103e7a7c, g_103e7a84, g_103e7a88, g_103e7a8c, g_103e7a90;

// @ 0x10257360 exact
void sub_10257360()
{
    g_103e7a7c.bits = 0x3008;
}

// @ 0x10257370 exact
void sub_10257370()
{
    g_103e7a84.bits = 0x8000;
}

// @ 0x10257380 exact
void sub_10257380()
{
    g_103e7a88.bits = 0xc020;
}

// @ 0x10257390 exact
void sub_10257390()
{
    g_103e7a8c.bits = 0xd020;
}

// @ 0x102573a0 exact
void sub_102573a0()
{
    g_103e7a90.bits = 0xe020;
}
