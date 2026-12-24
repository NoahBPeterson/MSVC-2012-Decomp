// Functions of batch 157: db_procinfo (dbg.obj), ProcessSegmentInits (p2symtab.obj) and
// RdrSetUnionAccess (reader.obj). Each object file sees its own layout of the shared
// records, so every function declares here what it needs.
#include "buffer.h"
#include "tuple.h"
#include "bottomup.h"

// ---------------------------------------------------------------------------
// db_procinfo (dbg.obj)
// ---------------------------------------------------------------------------

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x2c];
    unsigned field_2c;         // 0x2c
    char field_30[4];         // 0x30
    unsigned char field_34;   // 0x34
    char field_35[2];         // 0x35
    struct initil *initializer; // 0x37
    unsigned long field_3b;   // 0x3b
    unsigned char storageFlags; // 0x3f
    char field_40[0x1c];      // 0x40
    unsigned long field_5c;   // 0x5c
};
#pragma pack(pop)


// The thread block of dbg.obj: only what db_procinfo reads.
// volatile: the original loads the current function again for every test
extern __declspec(thread) struct tagFUNC *volatile tls_dccc;
extern __declspec(thread) int tls_123f4;
#include "accessors.h"

#pragma pack(push, 1)
// What tagFUNC::field_0 points at, as far as db_procinfo reads it.
union SymbolFlags3b {
    unsigned long dword;
    struct {
        unsigned long field_0 : 15;
        unsigned long isNoReturn : 1;
    } bits;
};
struct tagFuncRoot {
    char field_0[0x20];
    unsigned char field_20;   // 0x20
    char field_21[0x13];
    unsigned char field_34;   // 0x34
    char field_35[6];
    SymbolFlags3b field_3b;   // 0x3b
    char field_3f[0x19];
    void *field_58;           // 0x58
};
#pragma pack(pop)

struct tagFUNC {
    tagFuncRoot *field_0;     // 0x00
    char field_4[0xe0];
    unsigned field_e4;        // 0xe4
};

static __forceinline tagFuncRoot *Root(tagFUNC *f) { __assume(f != 0); return f->field_0; }
static __forceinline unsigned NoReturn(tagFuncRoot *r) { unsigned v = r->field_3b.bits.isNoReturn; __assume(r != 0); return v; }
CHECKED_READ(field_0) CHECKED_READ(field_20) CHECKED_READ(field_58) CHECKED_READ(field_e4)
static __forceinline tagFUNC *CurFunc() { tagFUNC *f = tls_dccc; __assume(f != 0); return f; }
namespace DebugInfoClasses {

using CPPCollectionClasses::Array;

template<int N>
class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long value)
    {
        const unsigned short *words = (const unsigned short *)&value;
        AppendWord(words[0]);
        AppendWord(words[1]);
    }
    void AppendByte(unsigned char value) { Append(value); }
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
protected:
    int kind;                                  // 0x00
    SymbolBuffer<1024> bytes;                  // 0x04
    Array<Relocation, 16, PoolAlloc0> relocations;
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};

class DebugSSymbols : public DebugSSubsection {
public:
    virtual void db_inlineSiteEnd();
private:
    void db_procinfo(tagSYMBOL *);
};

// @ 0x1011a000 forced 0,2,3,10,12,4,5,6,7,9,8,1/11; reg t360 edi; prio t360 first; reg _sym$1 ebx; reg t350 eax; reg t349 ecx; slot $T3847 8; reg _func$1 ecx; reg t354 ecx; reg _f$1#1 ecx; reg s29 ecx; reg _f$1#2 ecx; reg s31 ecx; reg t355 ecx; prio _flags$1 last; corder $T3847 < $T3805 < _this$1$3851
void DebugSSymbols::db_procinfo(tagSYMBOL *sym)
{
    bytes.AppendDWord(sym->field_2c);
    if (tls_123f4)
        GenerateReloc(2, sym, 0);
    else
        GenerateReloc(0, sym, 0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    unsigned char flags = 0;
    tagFUNC *func = tls_dccc;
    if (!(func->field_e4 & 0x80000)) {
        if ((func->field_0->field_20 & 0x80)
            || (Root(CurFunc())->field_34 == 4 && NoReturn(Root(CurFunc()))
                 && ((BottomUpInformation *)((char *)Read_field_58(Root(CurFunc())) + 0x50))->get_ipIsNoReturn()))
            flags = 8;
    }
    if (sym->field_5c & 0x800000)
        flags |= 0x40;
    bytes.AppendByte(flags);
}

}

// ---------------------------------------------------------------------------
// ProcessSegmentInits (p2symtab.obj)
// ---------------------------------------------------------------------------

struct initil {
    int kind;                 // 0x00
    initil *next;             // 0x04: the chain the segment-init list walks
    union {
        initil *subrecord;    // 0x08
        unsigned long symbolKey;
    };
    unsigned field_c;         // 0x0c
    unsigned long value;      // 0x10
    unsigned field_14;        // 0x14
    unsigned field_18;        // 0x18
};

// The data of a segment initializer record, as CoffWriteSegmentInit gets it.
#pragma pack(push, 1)
struct SegmentInitData {
    char pad_0[0xc];
    unsigned short length;    // 0x0c
    char *data;               // 0x0e
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x10];
    initil *initlist;         // 0x10
    unsigned field_14;        // 0x14
    char field_18[0x10];
    initil *field_28;         // 0x28
};

extern __declspec(thread) tagMOD *tls_850;

struct AccessControl { int value; };
extern AccessControl Obj_name;

tagSYMBOL *__fastcall symlook(unsigned long, tagMOD *);
initil *__fastcall find_initil(unsigned long, tagMOD *);
void __fastcall free_init(initil *);
void __fastcall CoffWriteSegmentInit(tagSYMBOL *, long, char *);

void __fastcall ProcessSegmentInits();

// ---------------------------------------------------------------------------
// RdrSetUnionAccess (reader.obj)
// ---------------------------------------------------------------------------

struct tagCILMETASCOPE;
struct tagMOD;
struct tagSYMInfo {
    char field_0[4];
    void *field_4;            // 0x04
};
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;        // 0x04
    char field_8[4];
    tagSYMInfo *field_c;      // 0x0c
};

int __fastcall ItfManagedParseObjectField(Tuple *t, int *a, int *b, tagMOD **c);
int __fastcall IMetaIsSafeLayout(tagCILMETASCOPE *scope, unsigned long field);

static __forceinline tagSYM *UnionAccessSym(Tuple *a, Tuple *b)
{
    if (a->kind != 2)
        return 0;
    tagSYM *sym = a->sym;
    if (!sym->field_c->field_4 || !sym->symbol)
        return 0;
    if (b->kind != 7)
        return 0;
    return sym;
}

static __forceinline void SetUnionAccessBit(Tuple *t, tagSYM *sym)
{
    t->operandFlags = (t->operandFlags & ~0x40000u)
                      | ((sym->symbol->storageFlags << 12) & 0x40000u);
}
