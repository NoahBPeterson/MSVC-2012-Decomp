// What the check-inserting functions of bgi.obj use: the instruction list, the symbols, the compiler's thread state.
#pragma once
#include "accessors.h"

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

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
};

enum tagMEMPOOL { POOL_0 };
enum MemoryType { MT_0, MT_1, MT_2, MT_ALLOCA };
enum PadType { PAD_0, PAD_1 };

class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    union {
        unsigned operandFlags;      // 0x1c
        struct { unsigned alignment : 4; unsigned : 28; };
    };
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    union {
        unsigned __int64 value;     // 0x28, of a constant
        struct { int field_28; Tuple *parameters; };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38[4];
    unsigned short intrinNum;       // 0x48

    typedef void (*Insert)(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Free(Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *FindNext(Tuple *, unsigned char);
    static Tuple *FindPrev(Tuple *, unsigned char);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static int HasVolatile(Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeSymSimple(tagSYM *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, Insert, Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
};

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *first;                  // 0x0c
    tagSYM *next;
    int field_14;
    Tuple *def;                     // 0x18
    int field_1c;
    int number;
    int size;                       // 0x24
    int field_28[4];
    int field_38;
    int unsafe;                     // 0x3c
    int field_40[9];
};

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

// The thread's state from the offset where a file's own variables start (0 but for the files of a whole-program link).
#ifndef TLS_START
#define TLS_START 0
#define TLS_STATE tls_0
#endif
struct ThreadState {
    char field_0[0x850 - TLS_START];
    tagMOD *module;                 // 0x850
    char field_854[0xb950 - 0x854];
    int hasGuards;                  // 0xb950
    int secondPass;                 // 0xb954
    int field_b958;
    _tag_NSYMLIST unsafe;           // 0xb95c
    _tag_NSYMLIST field_b96c;       // 0xb96c
    int field_b97c;                 // 0xb97c
    char field_b980[0xdca0 - 0xb980];
    TupleType pointerType;          // 0xdca0
    char field_dca4[0xc];
    int absoluteLine;               // 0xdcb0
    int field_dcb4[2];
    int line;                       // 0xdcbc
    char field_dcc0[0xdcf4 - 0xdcc0];
    int enabled;                    // 0xdcf4
    char field_dcf8[0x1073c - 0xdcf8];
    int field_1073c;
    char field_10740[0xc];
    int field_1074c;
    char field_10750[0x10];
    int field_10760;
    char field_10764[0x11534 - 0x10764];
    SymPool *symbols;               // 0x11534
};
extern __declspec(thread) ThreadState TLS_STATE;

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> BGIOptTable, FWvmSafe;
extern TupleType g_103e79a4, g_103e79a8, g_103e79ac;
extern tagSYMBOL *g_103e797c, *g_103e7980;          // the tables of writable memory and of call targets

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
static __forceinline unsigned CheckMode() { return Read_module(&TLS_STATE)->flags & 0x78000000; }

static __forceinline void SetLine(tagFUNC *fn, Tuple *t)
{
    TLS_STATE.line = Read_line(t);
    if (Read_line(t))
        TLS_STATE.absoluteLine = Read_line(t) + fn->baseLine;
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
