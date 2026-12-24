// One-word global initialisers from coffemit.obj. Only CoffTmpFile has a public name; the
// other globals carry their addresses.
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    volatile T value;
};
extern LockedAccess<unsigned short *, global_symtab_lock> CoffTmpFile;

template <int Bits, class T> class BTree;
struct tagCOFF_PHYSSECT;
struct tagCOFF_VIRTSECT;

extern unsigned char g_103e6fa2;
extern volatile int g_103e6fbc, g_103e6fc8, g_103e6fd8, g_103e6ff4, g_103e6ff8;
extern volatile unsigned g_103e6fc4;                        // reserved section count
extern volatile unsigned g_103e6fe8;                        // bytes held in section buffers
extern BTree<10, tagCOFF_PHYSSECT> *volatile g_103e6fe0;
extern BTree<10, tagCOFF_VIRTSECT> *volatile g_103e6fdc;

// @ 0x10256040 exact
void sub_10256040()
{
    g_103e6fbc = 0;
}

// @ 0x10256050 exact
void sub_10256050()
{
    CoffTmpFile.value = 0;
}

// @ 0x10256060 exact
void sub_10256060()
{
    g_103e6ff4 = 0;
}

// @ 0x10256070 exact
void sub_10256070()
{
    g_103e6ff8 = 0;
}

// @ 0x10256080 exact
void sub_10256080()
{
    g_103e6fe8 = 0;
}

// @ 0x10256090 exact
void sub_10256090()
{
    g_103e6fc8 = 0;
}

// @ 0x102560a0 exact
void sub_102560a0()
{
    g_103e6fc4 = 0;
}

// @ 0x102560b0 exact
void sub_102560b0()
{
    g_103e6fd8 = 0;
}

// @ 0x102560c0 exact
void sub_102560c0()
{
    g_103e6fe0 = 0;
}

// @ 0x102560f0 exact
void sub_102560f0()
{
    g_103e6fdc = 0;
}

// @ 0x10255f60 exact
void sub_10255f60()
{
    g_103e6fa2 = 0;
}
