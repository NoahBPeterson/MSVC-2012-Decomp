// Start-up initialisers: each sets one constant of the object file.

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<unsigned int, ValidateNoWorkerWrite> NextDFSNumber;
extern int g_103fa4f0, g_103fa544, g_103fa50c, g_103fa4cc, g_103fa53c,
    g_103fa548, g_103fa4ec, g_103fa540, g_103fa4ac, g_103fa51c,
    g_103fa4e4, g_103fa4dc, g_103fa534;
// Volatile: the original stores the zero with mov, not and.
extern volatile int g_103fa4b0;

// @ 0x102967b0 exact
void sub_102967b0()
{
    NextDFSNumber.value = 1;
}

// @ 0x102967c0 exact
void sub_102967c0()
{
    g_103fa4f0 = 0x9000;
}

// @ 0x102967d0 exact
void sub_102967d0()
{
    g_103fa544 = 0xa002;
}

// @ 0x102967e0 exact
void sub_102967e0()
{
    g_103fa50c = 0xb000;
}

// @ 0x102967f0 exact
void sub_102967f0()
{
    g_103fa4cc = 0x5004;
}

// @ 0x10296800 exact
void sub_10296800()
{
    g_103fa53c = 0x5008;
}

// @ 0x10296810 exact
void sub_10296810()
{
    g_103fa548 = 0x500a;
}

// @ 0x10296820 exact
void sub_10296820()
{
    g_103fa4ec = 0x7000;
}

// @ 0x10296830 exact
void sub_10296830()
{
    g_103fa4b0 = 0;
}

// @ 0x10296840 exact
void sub_10296840()
{
    g_103fa540 = 0x1002;
}

// @ 0x10296850 exact
void sub_10296850()
{
    g_103fa4ac = 0x1003;
}

// @ 0x10296860 exact
void sub_10296860()
{
    g_103fa51c = 0x1004;
}

// @ 0x10296870 exact
void sub_10296870()
{
    g_103fa4e4 = 0x1006;
}

// @ 0x10296880 exact
void sub_10296880()
{
    g_103fa4dc = 0x1008;
}

// @ 0x10296a50 exact
void sub_10296a50()
{
    g_103fa534 = 0xe020;
}
