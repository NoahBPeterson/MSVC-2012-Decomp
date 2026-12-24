// A one-word global initialiser from error.obj: the mutex that serialises diagnostics (sync.cpp).
// Neither the function nor the global has a public name, so both carry their addresses.
extern "C" void *volatile g_103f9890;

// @ 0x10295360 exact
void sub_10295360()
{
    g_103f9890 = 0;
}
