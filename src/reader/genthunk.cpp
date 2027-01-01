// Generates entry/exit tuples and builds an unmanaged thunk for a function.
#include "tuple.h"
struct tagFUNC;
#include "func.h"


struct BlockEntry {
    char pad_00[0x1c];
    Tuple *last; // 0x1c
};

struct BlockExit {
    char pad_00[0x20];
    Tuple *first; // 0x20
};

struct tagGRAPH {
    BlockEntry *entry; // 0x00
    BlockExit *exit;   // 0x04
};

void __fastcall WvmMdMakeUnmanagedThunk(tagFUNC *fn, Tuple *entry);

// @ 0x1014d050 forced frame align pad
void __fastcall RdrGenerateThunk(tagFUNC *fn, void (__fastcall *)(tagFUNC *, Tuple *))
{
    fn->flags |= 0x10000u;
    Tuple *entry = Tuple::MakeEntry(fn);
    Tuple::InsertAfter(((tagGRAPH *)fn->graph)->entry->last, entry);
    Tuple *exit = Tuple::MakeExit(fn);
    Tuple::InsertBefore(((tagGRAPH *)fn->graph)->exit->first, exit);
    WvmMdMakeUnmanagedThunk(fn, entry);
}
