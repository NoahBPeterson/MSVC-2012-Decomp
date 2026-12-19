// Generates entry/exit tuples and builds an unmanaged thunk for a function.
struct tagFUNC;

class Tuple {
public:
    static Tuple *__fastcall MakeEntry(tagFUNC *fn);
    static Tuple *__fastcall MakeExit(tagFUNC *fn);
    static void __fastcall InsertAfter(Tuple *pos, Tuple *t);
    static void __fastcall InsertBefore(Tuple *pos, Tuple *t);
};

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

struct tagFUNC {
    char pad_00[0x08];
    tagGRAPH *graph;     // 0x08
    char pad_0c[0xd8];
    unsigned long flags; // 0xe4
};

void __fastcall WvmMdMakeUnmanagedThunk(tagFUNC *fn, Tuple *entry);

// @ 0x1014d050 open 84% frame: whole body; every instruction matches except a dead push ecx/pop ecx frame slot that also prevents tail-calling WvmMdMakeUnmanagedThunk
void __fastcall RdrGenerateThunk(tagFUNC *fn, void (__fastcall *)(tagFUNC *, Tuple *))
{
    fn->flags |= 0x10000u;
    Tuple *entry = Tuple::MakeEntry(fn);
    Tuple::InsertAfter(fn->graph->entry->last, entry);
    Tuple *exit = Tuple::MakeExit(fn);
    Tuple::InsertBefore(fn->graph->exit->first, exit);
    WvmMdMakeUnmanagedThunk(fn, entry);
}
