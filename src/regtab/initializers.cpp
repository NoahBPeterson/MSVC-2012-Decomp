// One-word global initialisers from regtab.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
class ValidateNoWorkerWrite {};

// volatile: the original clears its word with a mov, where /O1 clears a plain field with an and.
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern int g_103ea528, g_103ea524, g_103ea520, g_103ea4f4, g_103ea4ec, g_103ea4e8,
    g_103ea4e4, g_103ea4f0, g_103ea4f8, g_103ea500, g_103ea518;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea4e0;

// @ 0x10294bb0 exact
void sub_10294bb0()
{
    g_103ea528 = 0x9000;
}

// @ 0x10294bc0 exact
void sub_10294bc0()
{
    g_103ea524 = 0x5004;
}

// @ 0x10294bd0 exact
void sub_10294bd0()
{
    g_103ea520 = 0x5008;
}

// @ 0x10294be0 exact
void sub_10294be0()
{
    g_103ea4f4 = 0x500a;
}

// @ 0x10294bf0 exact
void sub_10294bf0()
{
    g_103ea4e0.value = 0;
}

// @ 0x10294c00 exact
void sub_10294c00()
{
    g_103ea4ec = 0x1002;
}

// @ 0x10294c10 exact
void sub_10294c10()
{
    g_103ea4e8 = 0x1004;
}

// @ 0x10294c20 exact
void sub_10294c20()
{
    g_103ea4e4 = 0x1008;
}

// @ 0x10294c30 exact
void sub_10294c30()
{
    g_103ea4f0 = 0x1001;
}

// @ 0x10294c40 exact
void sub_10294c40()
{
    g_103ea4f8 = 0xf008;
}

// @ 0x10294c50 exact
void sub_10294c50()
{
    g_103ea500 = 0xc010;
}

// @ 0x10294c60 exact
void sub_10294c60()
{
    g_103ea518 = 0xc004;
}
