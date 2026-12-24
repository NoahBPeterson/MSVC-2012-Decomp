// One-word global initialisers from coffemit.obj: each gives the state of the object file writer its first value. Neither
// the functions nor the globals have public names, so both carry their addresses. The globals are volatile here because
// the original stores each zero with a plain mov: /O1 clears an ordinary 32-bit global with a shorter "and". (The 16-bit
// g_103e6fa0 comes out the same either way.)
// AccessControlled, the compiler's wrapper for its globals, has such a volatile member (globals/initializers.cpp).
template <int Levels, class T> class BTree;
struct tagCOFF_SYM;
struct tagIFILE;
struct tagSTRINGTABLEITEM;
struct _iobuf;

extern volatile unsigned short g_103e6fa0;                      // the machine type of the object file
extern unsigned char g_103e6fa2;
extern volatile unsigned long g_103e6fa4;
extern _iobuf *volatile g_103e6fa8;                             // the object file
extern volatile unsigned long g_103e6fac;
extern volatile int g_103e6fb0;
extern void *(__fastcall *volatile g_103e6fb4)(unsigned);       // allocates memory
extern void (__fastcall *volatile g_103e6fb8)(int, const unsigned short *, int);   // reports an error
extern volatile long g_103e6fc0;                                // object start
extern BTree<10, tagSTRINGTABLEITEM> *volatile g_103e6fcc;      // the long names
extern volatile unsigned long g_103e6fd0;                       // next string table offset
extern tagSTRINGTABLEITEM *volatile g_103e6fd4;                 // the next free long name
extern BTree<10, tagCOFF_SYM> *volatile g_103e6fe4;             // the symbols of the object
extern tagIFILE *volatile g_103e6fec;                           // the sections that are not spilled yet: first
extern tagIFILE *volatile g_103e6ff0;                           // and last

// @ 0x10255f50 exact
void sub_10255f50()
{
    g_103e6fd4 = 0;
}

// @ 0x10255f60 exact
void sub_10255f60()
{
    g_103e6fa2 = 0;
}

// @ 0x10255f70 exact
void sub_10255f70()
{
    g_103e6fd0 = 0;
}

// @ 0x10255f80 exact
void sub_10255f80()
{
    g_103e6fb0 = 1;
}

// @ 0x10255f90 exact
void sub_10255f90()
{
    g_103e6fb8 = 0;
}

// @ 0x10255fa0 exact
void sub_10255fa0()
{
    g_103e6fa8 = 0;
}

// @ 0x10255fb0 exact
void sub_10255fb0()
{
    g_103e6fa4 = 0;
}

// @ 0x10255fc0 exact
void sub_10255fc0()
{
    g_103e6fec = 0;
}

// @ 0x10255fd0 exact
void sub_10255fd0()
{
    g_103e6ff0 = 0;
}

// @ 0x10255fe0 exact
void sub_10255fe0()
{
    g_103e6fb4 = 0;
}

// @ 0x10255ff0 exact
void sub_10255ff0()
{
    g_103e6fac = 0;
}

// @ 0x10256000 exact
void sub_10256000()
{
    g_103e6fc0 = 0;
}

// @ 0x10256010 exact
void sub_10256010()
{
    g_103e6fcc = 0;
}

// @ 0x10256020 exact
void sub_10256020()
{
    g_103e6fe4 = 0;
}

// @ 0x10256030 exact
void sub_10256030()
{
    g_103e6fa0 = 0;
}
