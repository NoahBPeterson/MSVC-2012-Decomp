// p2symtab.obj: the symbol table and the front-end symbol map. Offsets read off 17.00.61030.
#pragma once
#include "access.h"

struct tagSYMBOL;
struct tagSYM;
struct tagSYMTAB;
struct tagMOD;
struct tagSYMLIST;
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x14];
    tagSYMTAB *symbols;
    char field_1c[0x28];
    char *name_short;   // 0x44
};
struct tagILPDB;
struct initil;

// An entry of the import alias list pointed at by g_103ea490.
struct tagIMPORT {
    tagIMPORT *next;        // 0x00
    tagSYMBOL *importsym;   // 0x04
    tagSYMBOL *sym;         // 0x08
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

struct FESYMMAP {
    // An entry of the front-end map: a symbol plus its flags byte.
    struct MapEntry {
        MapEntry *next;
        tagSYMBOL *sym;
        tagSYM *beSym;
        union {
            unsigned pasIndex;
            struct {
                unsigned char isExpanding : 1;
                unsigned char isBottomUpSafe : 1;
            };
        };
        unsigned char field_10_0 : 1;          // bit 0 of 0x10
        unsigned char isLocalWpaNoConst : 1;   // bit 1 of 0x10
        unsigned char field_10_2_7 : 6;
        char field_11[3];
        unsigned isVisited : 1;
    };

    MapEntry *buckets[0x400];
    // MapEntry::flags is at offset 0x10 of an entry.
private:
    MapEntry *GetEntry(tagSYMBOL *sym, bool insert, bool expanding);
    friend unsigned SSSetPASIndex(tagSYMBOL *sym, unsigned index);
public:
    void SetBeSym(tagSYMBOL *sym, tagSYM *beSym);
    int GetIsExpanding(tagSYMBOL *sym);
    int GetIsBottomUpSafe(tagSYMBOL *sym);
    void SetIsBottomUpSafe(tagSYMBOL *sym, int value);
    void SetIsVisited(tagSYMBOL *sym, int value);
    int RemoveEntry(tagSYMBOL *sym);
    void SetIsLocalWpaNoConst(tagSYMBOL *sym, int set);
    int GetIsLocalWpaNoConst(tagSYMBOL *sym);
    int TransferEntry(tagSYMBOL *sym, unsigned long flags);
};

// The field of a symbol at +8: its initializer list lives at +0x24 in here.
struct tagINITINFO {
    char field_0[0x20];
    tagSYMLIST *dynamicInit;
    tagSYMLIST *initlist;   // 0x24
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;        // 0x00
    char *name;             // 0x04
    union { tagINITINFO *initinfo; tagMOD *module; };
    unsigned field_c;
    char field_10[0x10];
    unsigned flags;
    char field_24[4];
    unsigned hash;          // 0x28
    char field_2c[8];
    unsigned char field_34;
    char field_35[2];
    union { initil *initializer; unsigned long aliasKey; tagSYMBOL *nextSegment; };
    unsigned long flags_3b; // 0x3b
    unsigned char storageFlags;
    union {
        unsigned char flags_40;
        struct {
            unsigned char : 4;
            unsigned char alignmentLog2 : 4;
        };
    };
    char field_41;
    unsigned char flags42;
    char field_43;
    void *field_44;
};
#pragma pack(pop)

struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};

#pragma pack(push, 1)
struct initil {
    int kind;
    initil *subrecord;
    union { initil *next; unsigned long symbolKey; };
    char field_c[4];
    unsigned long value;    // 0x10
    char field_14[0xa];
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x10];
    initil *initlist;       // 0x10
    char field_14[0x214];
    tagSYMBOL *segments, *lastSegment;
    char field_230[0x164];
    unsigned char charflags; // 0x394
    char field_395[3];
    unsigned char flags_398; // 0x398
};

struct tagILMAP {
    char *start;            // 0x00
    char *cur;              // 0x04
    int end;                // 0x08
};

#pragma pack(push, 1)
struct TagSymbolPacked {
    char field_0[0x3b];
    unsigned long flags_3b;
};
#pragma pack(pop)

// The compiler's global state at thread offset 0x850.
struct tagGLOBALSTATE {
    char field_0[0x20];
    tagSYMLIST *dynamicInit;
    char field_24[0x2bc];
    tagILPDB *pdb;          // 0x2e0
    char field_2e4[0xa8];
    unsigned maxSharedName;
    int field_390;
    unsigned char charflags; // 0x394
    char field_395[3];
    unsigned char flags_398; // 0x398
};

// Calls into p2symtab.obj and friends; the signatures give the public decorated names.
int SsrRemoveFromGAllocSymList(tagSYMBOL *sym, tagSYMLIST **list);
tagSYMBOL *get_import_helper(tagSYMBOL *sym, int);
tagSYMBOL *get_nonimport_helper(tagSYMBOL *sym, int);
tagSYMBOL *dupsym(tagSYMBOL *sym, tagMEMPOOL pool);
char *GetMoreIL(tagILPDB *pdb, char *out, unsigned int *end);
char *cxx_undname_aux(char *name, int, int);
tagSYMBOL *get_nonimport(tagSYMBOL *sym);
char *pstrdup(const char *s, tagMEMPOOL pool);
initil *find_initil(unsigned long key, tagMOD *mod);
void assert(const unsigned short *expr, int line);
char *namestring2(tagSYMBOL *sym, unsigned char);
int UncStrIsUTF8(const char *s);

// The Windows imports used by the name-formatting functions.
extern "C" {
    __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned, const char *, int, unsigned short *, int);
    __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned, const unsigned short *, int, char *, int, const char *, int *);
    __declspec(dllimport) char *__stdcall strrchr(const char *, int);
    __declspec(dllimport) char *__stdcall strchr(const char *, int);
    __declspec(dllimport) int __stdcall isalnum(int);
}

extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;   // BGIEnabled
