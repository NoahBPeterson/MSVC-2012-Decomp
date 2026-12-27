// COFF object-file emission structures (coffemit.obj).
#pragma once
#include "access.h"

// The per-object header passed to CoffGetFileName / CoffGetFileNameLength.
struct CoffHdr {
    char* name;
};

struct tagIFILE;
struct tagCOFF_VIRTSECT;
struct tagCOFF_PHYSSECT {
    int field_0;
    tagCOFF_VIRTSECT *section;
    int field_8;
    tagIFILE *file;
    char field_10[0x1c];
    unsigned long relocations;
};

struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical;
    char *name;
    unsigned long flags;
    char pad_c[4];
    unsigned index;
    unsigned short flags_14;
    unsigned char byte_16;
    char pad_17;
    long field_18;
    unsigned field_1c;
};

template<int Pool, class T> class BTree {
    void *root;
    unsigned count;
    int field_8;
    unsigned height;
    unsigned leafSize, nodeSize;
    unsigned leafBits, nodeBits;
    void Add(unsigned index, T *item);
    T **FindCore(unsigned index);
public:
    unsigned limit; // upper bound used by CoffGetSym
    char field_24[12];
    struct BNodeStack {
        BNodeStack *next;
        void *node;
        unsigned index;
    };
    BTree(unsigned leafBits, unsigned nodeBits, int initialCount = 0) throw();
    unsigned Append(T *item);
    T *Find(unsigned index);
    T *Foreach(bool restart);
    void Walk(void (*visit)(T *));
};

extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;
