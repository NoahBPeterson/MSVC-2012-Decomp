// Global initialiser from node.obj. Neither the function nor its global has a
// public name. The global is volatile: that keeps the store a `mov` where size
// would give `and`.
extern volatile int g_103e81d4;

// @ 0x102848f0 exact
void sub_102848f0()
{
    g_103e81d4 = 0;
}
