// Adds an emitted global to the list of unsafe symbols when the module checks buffer overruns.
#include "context.h"
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct _tag_NSYMLIST;
struct tagMOD { char field_0[0x398]; unsigned flags; };
struct TLSSTATE { tagMOD *module; };
int GlobalIsUnsafeCandidate(tagSYMBOL *);
int ShouldColorGlobal(tagSYMBOL *);
void InsertSymbol(_tag_NSYMLIST *, tagSYMBOL *);
void AnalyzeInit(tagSYMBOL *);
#include "accessors.h"
CHECKED_READ(module)
static __forceinline unsigned Level() { return Read_module(&((TLSSTATE &)tlsContext.module))->flags & 0x78000000; }
// @ 0x101c3b90 forced frame align pad
void AnalyzeEmittedSymbol(tagSYMBOL *sym, _tag_NSYMLIST *list)
{
    if (sym->storage == 1) {
        if (GlobalIsUnsafeCandidate(sym) && ShouldColorGlobal(sym)
            && Level() >= 0x8000000 && Level() <= 0x18000000)
            InsertSymbol(list, sym);
        AnalyzeInit(sym);
    }
}
