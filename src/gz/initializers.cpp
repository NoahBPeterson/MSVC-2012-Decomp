// One-word global initialisers from gz.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
// The two zeroed ones are volatile here because /O1 clears an ordinary global with a shorter "and"; AccessControlled,
// the compiler's wrapper for its globals, has such a volatile member (globals/initializers.cpp).
extern volatile int g_103e79bc, g_103e79c0;
extern int g_103e79c4, g_103e79c8, g_103e79cc;

// @ 0x10257050 exact
void sub_10257050()
{
    g_103e79bc = 0;
}

// @ 0x10257060 exact
void sub_10257060()
{
    g_103e79c0 = 0;
}

// @ 0x10257070 exact
void sub_10257070()
{
    g_103e79c4 = 0x1001;
}

// @ 0x10257080 exact
void sub_10257080()
{
    g_103e79c8 = 0x6001;
}

// @ 0x10257090 exact
void sub_10257090()
{
    g_103e79cc = 0x8000;
}
