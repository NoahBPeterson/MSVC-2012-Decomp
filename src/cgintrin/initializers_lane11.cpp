// One-word global initialiser from cgintrin.obj. The function carries its address.
extern volatile int g_103fa5fc;

// @ 0x10296d20 exact
void sub_10296d20()
{
    g_103fa5fc = 0xe020;
}

struct cgintrin_data_init {
    cgintrin_data_init();
};

// @ 0x10296d30 exact
void __fastcall sub_10296d30(cgintrin_data_init *self)
{
    self->cgintrin_data_init::cgintrin_data_init();
}
