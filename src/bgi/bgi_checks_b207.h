// What the check-inserting functions of bgi.obj use: the instruction list, the symbols, the compiler's thread state.
#pragma once
#include "symbol.h"
#include "context.h"
#include "accessors.h"
#include "access.h"

struct tagMOD { char field_0[0x398]; unsigned flags; };
struct tagSYMTAB;
struct tagSYM;
struct tagBLOCK;
struct tagTUPLIST;

#pragma pack(push, 1)
struct initil {
    int field_0;
    initil *next;                   // 0x04
    int field_8;
    short field_c;
    __int64 value;                  // 0x0e
    int field_16;
    int count;                      // 0x1a
};
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    char *name;                     // 0x04
    tagMOD *mod;                    // 0x08
    int field_c[3];
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    char field_3f[0x1d];
    unsigned field_5c;
};
#pragma pack(pop)


enum tagMEMPOOL { POOL_0 };
enum MemoryType { MT_0, MT_1, MT_2, MT_ALLOCA };
enum PadType { PAD_0, PAD_1 };



struct tagBLOCK { int field_0[7]; Tuple *first, *last; };
struct Blocks { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    tagSYMBOL *result;              // 0x04
    Blocks *blocks;                 // 0x08
    char field_c[0x3c];
    int baseLine;                   // 0x48
};

struct tagSYMLIST { tagSYMLIST *next; tagSYMBOL *sym; };
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
    void Clear() { count = 0; head = 0; tail = 0; pool = 0; }
};

// All the symbols of the function, 0x64 bytes each, in chunks.
struct SymChunk { SymChunk *next; tagSYM *end; int field_8; tagSYM syms[1]; };
struct SymPool { char field_0[0x10]; SymChunk *chunks; };

extern AccessControlled<int, ValidateNoWorkerWrite> BGIOptTable, FWvmSafe;
extern TupleType g_103e79a4, g_103e79a8, g_103e79ac;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e797c;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7980;

tagSYM *SSGetBESym(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *newlabel();
void ChangeToAddress(Tuple *);
Tuple *BreakSDSU(Tuple *);
void HandlePogo(Tuple *);
unsigned long MapOpcode(unsigned long);

CHECKED_READ(line)
CHECKED_READ(module)

// Which kind of checks the module gets, in the bits 27 to 30 of its flags.
static __forceinline unsigned CheckMode() { return Read_module(&tlsContext)->flags & 0x78000000; }

static __forceinline void SetLine(tagFUNC *fn, Tuple *t)
{
    tlsContext.line = Read_line(t);
    if (Read_line(t))
        tlsContext.sourceLine = Read_line(t) + fn->baseLine;
}

// Whether a kind is in a set; the mask stays a value of its own.
static __forceinline int KindIn(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (!found)
        return 0;
    return found;
}
static __forceinline int IsIntConst(Tuple *t)
{
    return (1 << (t->type.bits >> 12 & 0x1f) & 0x1e) && t->opcode == 0x4f7;
}
