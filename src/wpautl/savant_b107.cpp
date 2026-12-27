// Functions of wpautl.obj, gz.obj and emit.obj brought together in one file.
// build: ltcg
#include "tuple.h"

// The symbol layout these functions read: the symbol's name string at +4, a
// type word at +0x20, its kind at +0x34, the storage attributes at +0x3b,
// a flag byte at +0x42 and the section type at +0x4c.
#pragma pack(push, 1)
struct tagSYMBOL {
    void *vtable;               // 0x00
    const char *name;           // 0x04
    char field_8[0x18];          // 0x08
    unsigned field_20;          // 0x20
    char field_24[4];           // 0x24
    unsigned hash;              // 0x28
    char field_2c[8];           // 0x2c
    unsigned char kind;         // 0x34
    char field_35[6];           // 0x35
    unsigned attributes;        // 0x3b
    char field_3f[3];           // 0x3f
    unsigned char field_42;     // 0x42
    char field_43[9];           // 0x43
    signed char sectionType;    // 0x4c
};
#pragma pack(pop)

// The symbol tuple (what SymMakeUserVar returns).
struct tagSYM {
    TupleType type;             // 0x00
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    unsigned char field_9;      // 0x09
    unsigned char field_a;      // 0x0a
    unsigned char field_b;      // 0x0b
    tagSYMBOL *sym;             // 0x0c
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *end;
};
struct tagGRAPH {
    tagBLOCK *first, *last;
};
// The function being compiled; graph at +8, a flag byte at +0x5c.
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;            // 0x08
    char field_c[0x50];
    unsigned char field_5c;     // 0x5c
};
struct tagSYMTAB {
    char field_0[0x100];
};
struct RTCFRAMEDESC {
    tagSYMBOL *symbol;
    Tuple *name;
    int field_8;
    RTCFRAMEDESC *next;
};

// The front-end symbol map entry SSGetBESym searches (p2symtab-accessors/
// attributes.cpp, 0x1005fc70).
struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};

// The thread block, at the offsets the original reaches: the front-end symbol
// map at 0x858, the function being compiled at 0xdccc, and at 0xe0ec the local
// whose address was taken.
struct ThreadBlock {
    char field_0[0x858];
    BeSymMap symmap;            // 0x858
    char field_1858[0xdccc - 0x1858];
    tagFUNC *func;              // 0xdccc
    char field_dcd0[0xe0ec - 0xdcd0];
    tagSYMBOL *addrTakenSym;    // 0xe0ec
};
__declspec(thread) ThreadBlock tls_0;

extern const unsigned long SymExtractOpcode[];
extern tagSYMTAB Symtab0;

tagSYMBOL *GetSymbolSegment(tagSYMBOL *seg);
int IsSegmentType(const char *name, const char *type);
unsigned long SbvNext(tagBV *bv);
tagSYMBOL *symtablook(tagSYMTAB *table, unsigned long key);
tagSYM *SymMakeUserVar(tagSYMBOL *sym);
Tuple *WpaConstructGlobInitValue(tagFUNC *func, tagSYM *sym);
RTCFRAMEDESC *RtcFindOrCreateSymDesc(tagSYMBOL *sym);

// Defined here so that the whole-program link can see that it leaves ecx, its
// argument, alone.
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymMap *map = &tls_0.symmap;
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

// The list walk of tuple/queries.cpp (0x100646e0), defined here so that the
// whole-program link can see that it leaves edx, the kind, alone.
Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}


// Maps a symbol's section type to the segment type number, by the segment's
// name, for the code and unknown sections.
// @ 0x10047ed0 forced 0,1,2,5,8,9,13,14,10,3,4/11,6,7,12
void RtcReallocateLocal(tagSYMBOL *sym)
{
    if (sym != tls_0.addrTakenSym) {
        if (!sym->name)
            return;
        if ((tls_0.func->field_5c & 1) && sym->kind == 1 && (sym->field_42 & 0x80))
            return;
        if (!SSGetBESym(sym)) {
            if (!(sym->field_20 & 0x2000) && (sym->attributes & 0x1f) != 6)
                return;
        } else if (!SSGetBESym(sym)->sym->name) {
            return;
        } else if (!(SSGetBESym(sym)->field_9 & 2)) {
            if ((SSGetBESym(sym)->type.bits & 0x1f000) != 0x6000 &&
                (SSGetBESym(sym)->type.bits & 0x1f000) != 0x7000)
                return;
        }
    }
    RtcFindOrCreateSymDesc(sym)->field_8 = 1;
}

// Marks the constant globals the entry point uses, walking the entry's
// parameter list and the symbol bit vector.