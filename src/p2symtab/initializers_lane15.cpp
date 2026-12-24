// One-word global initialisers from p2symtab.obj: each clears the wrapped
// global it names. The functions carry their addresses, and so do the
// globals without public names.
class ValidateNoWorkerWrite {};
class ValidateNoWorkerAccess {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
template <class T> class InterlockedCounter { public: volatile T value; };
struct tagSYMBOL;
struct tagSYMLIST;
struct tagSYMLISTOFKEYS;
struct tagIMPORT;

extern volatile int g_103ea448;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobTypedefList;
extern tagIMPORT *volatile g_103ea494; // recycled import aliases
extern tagIMPORT *volatile g_103ea490; // active import aliases
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefFreeList;
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefList;
extern tagSYMLIST *volatile g_103e821c; // initializer segments
extern InterlockedCounter<unsigned long> Key;
extern AccessControlled<int, ValidateNoWorkerWrite> LinenumbersAre32bit;
extern volatile int g_103ea438;
extern volatile int g_103ea440;
extern AccessControlled<int, ValidateNoWorkerWrite> LongTypeIndex;
extern AccessControlled<int, ValidateNoWorkerWrite> NoExtraOPextractOnOPmfunc;

// @ 0x10284ad0 exact
void sub_10284ad0()
{
    g_103ea448 = 0;
}

// @ 0x10284ae0 exact
void sub_10284ae0()
{
    GlobTypedefList.value = 0;
}

// @ 0x10284b10 exact
void sub_10284b10()
{
    g_103ea494 = 0;
}

// @ 0x10284b20 exact
void sub_10284b20()
{
    g_103ea490 = 0;
}

// @ 0x10284b30 exact
void sub_10284b30()
{
    InitRefFreeList.value = 0;
}

// @ 0x10284b40 exact
void sub_10284b40()
{
    InitRefList.value = 0;
}

// @ 0x10284b50 exact
void sub_10284b50()
{
    g_103e821c = 0;
}

// @ 0x10284b60 exact
void sub_10284b60()
{
    Key.value = 0;
}

// @ 0x10284b70 exact
void sub_10284b70()
{
    LinenumbersAre32bit.value = 0;
}

// @ 0x10284b80 exact
void sub_10284b80()
{
    g_103ea438 = 0;
}

// @ 0x10284b90 exact
void sub_10284b90()
{
    g_103ea440 = 0;
}

// @ 0x10284ba0 exact
void sub_10284ba0()
{
    LongTypeIndex.value = 0;
}

// @ 0x10284bb0 exact
void sub_10284bb0()
{
    NoExtraOPextractOnOPmfunc.value = 0;
}
