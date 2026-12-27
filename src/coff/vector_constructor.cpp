// build: ltcg /EHs-c-
// The vector constructor iterator (??_H), emitted for arrays of two element types, and a caller
// of it. They stand in one file so that the link sees calls with different sizes and counts and
// passes all four arguments.
char *__fastcall getmem(unsigned pool, unsigned size);

struct ArrayElementA {
    ArrayElementA();
    char pad[8];
    static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
};

struct ArrayElementB {
    ArrayElementB();
    char pad[12];
    static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
};

// @ 0x100ec960 exact
void *MakeArrays(unsigned n, int which)
{
    return which ? (void *)new ArrayElementA[n] : (void *)new ArrayElementB[n];
}

template <class T> struct InterlockedMax {
    volatile T value;
    InterlockedMax();
};
inline void *__cdecl operator new[](unsigned, void *where) { return where; }

// The section hash table (sections.cpp). The type is known by its constructor only, whose code
// the linker may have folded with that of another class.
struct section_s;
extern section_s *g_103e5f60[16];

// The dynamic initialiser of the table.
// @ 0x10255f30 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no; speed on
void sub_10255f30()
{
    new (((section_s *)g_103e5f60)) InterlockedMax<unsigned long>[16];
}
