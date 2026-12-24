// One-word global initialisers from outline.obj: each stores one word to the global it names. Neither the globals nor the
// functions have public names, so both carry their addresses.
extern volatile int g_103e8210, g_103e820c, g_103e8208;

// @ 0x102849c0 exact
void sub_102849c0()
{
    g_103e8210 = 0xc020;
}

// @ 0x102849d0 exact
void sub_102849d0()
{
    g_103e820c = 0xd020;
}

// @ 0x102849e0 exact
void sub_102849e0()
{
    g_103e8208 = 0xe020;
}
