// One-word global initialisers from cgintrin.obj: the operand types that the expansions use, the size in the low
// 12 bits and the base type above. Neither the functions nor their globals have public names, so both carry their
// addresses. The volatile gives the store of 0 its immediate, where /O1 would write an `and`.
extern int g_103fa608, g_103fa600, g_103fa604, g_103fa5c8;
extern volatile int g_103fa610;
extern int g_103fa5c4, g_103fa5bc, g_103fa5cc, g_103fa5c0, g_103fa614;

// @ 0x10296ba0 exact
void sub_10296ba0()
{
    g_103fa608 = 0x9000;
}

// @ 0x10296bb0 exact
void sub_10296bb0()
{
    g_103fa600 = 0x5004;
}

// @ 0x10296bc0 exact
void sub_10296bc0()
{
    g_103fa604 = 0x5008;
}

// @ 0x10296bd0 exact
void sub_10296bd0()
{
    g_103fa610 = 0;
}

// @ 0x10296be0 exact
void sub_10296be0()
{
    g_103fa5c8 = 0x1002;
}

// @ 0x10296bf0 exact
void sub_10296bf0()
{
    g_103fa5c4 = 0x1004;
}

// @ 0x10296c00 exact
void sub_10296c00()
{
    g_103fa5bc = 0x1008;
}

// @ 0x10296c10 exact
void sub_10296c10()
{
    g_103fa5cc = 0x1001;
}

// @ 0x10296c20 exact
void sub_10296c20()
{
    g_103fa5c0 = 0xf008;
}

// @ 0x10296c30 exact
void sub_10296c30()
{
    g_103fa614 = 0x3008;
}

struct cgintrin_data_init {
    cgintrin_data_init();
};

// @ 0x10296d30 exact
void __fastcall sub_10296d30(cgintrin_data_init *self)
{
    self->cgintrin_data_init::cgintrin_data_init();
}
