// One-word global initialisers from lur.obj: three loop settings, and its private copies of common
// tuple types. The functions carry their addresses.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> DbLurDFactor, DbLurWFactor, LurUnrollWhileLoopMaxCnt;

struct TupleType {
    volatile unsigned bits;     // the kind in the high bits, the size in the low ones
};

extern TupleType g_103e7fc0, g_103e7fc4, g_103e7fc8, g_103e7fcc, g_103e7fd0;

// @ 0x10284070 exact
void sub_10284070()
{
    DbLurDFactor.value = -1;
}

// @ 0x10284080 exact
void sub_10284080()
{
    DbLurWFactor.value = -1;
}

// @ 0x10284090 exact
void sub_10284090()
{
    LurUnrollWhileLoopMaxCnt.value = 0;
}

// @ 0x102840a0 exact
void sub_102840a0()
{
    g_103e7fc0.bits = 0x1004;
}

// @ 0x102840b0 exact
void sub_102840b0()
{
    g_103e7fc4.bits = 0x1008;
}

// @ 0x102840c0 exact
void sub_102840c0()
{
    g_103e7fcc.bits = 0x2004;
}

// @ 0x102840d0 exact
void sub_102840d0()
{
    g_103e7fd0.bits = 0x2008;
}

// @ 0x102840e0 exact
void sub_102840e0()
{
    g_103e7fc8.bits = 0x8000;
}
