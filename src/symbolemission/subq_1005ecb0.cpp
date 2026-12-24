// Symbol emission: adds a global symbol to its module's emit list (symbolemission.obj).
struct tagSYMLIST;

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;                // 0x00
    char *name;                     // 0x04
    struct tagMOD *module;          // 0x08
    tagSYMBOL *segment;             // 0x0c
    char field_10[16];
    unsigned flags;                // 0x20
    unsigned field_24;
    unsigned long key;
    char field_2c[8];
    unsigned char kind;            // 0x34
    unsigned char field_35;
    unsigned char emitted : 1;     // 0x36
    unsigned char skipped : 1;
    unsigned char field_36 : 6;
    void *initializer;
    unsigned field_3b : 5;         // 0x3b
    unsigned dataKind : 4;
    unsigned field_3b_9 : 6;
    unsigned external : 1;
    unsigned discarded : 1;
    unsigned field_3b_17 : 15;
    unsigned char field_3f : 1;    // 0x3f
    unsigned char storage : 3;
    unsigned char field_3f_4 : 4;
    char field_40[11];
    volatile unsigned char field_4b;
    unsigned char field_4c;
    char field_4d[15];
    unsigned char field_5c : 1;    // 0x5c
    unsigned char keep : 1;
    unsigned char field_5c_2 : 6;
    unsigned char field_5d;
};
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};

struct tagMOD {
    struct tagMOD *next;           // 0x00
    unsigned id;                   // 0x04
    char field_8[16];
    tagSYMLIST *emitHead;          // 0x18
    tagSYMLIST *emitTail;          // 0x1c
    char field_20[0x398 - 0x20];
    unsigned field_398;            // 0x398
};

class SymbolEmission {
    static void EmitGlobalSymbol(void *, tagSYMBOL *);
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern char g_10019408[];
extern "C" __declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
char *getmem(unsigned, unsigned);

static __forceinline unsigned char Emitted(tagSYMBOL *sym)
{
    unsigned char v = sym->emitted;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned char Skipped(tagSYMBOL *sym)
{
    unsigned char v = sym->skipped;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned Kind(tagSYMBOL *sym)
{
    unsigned v = sym->kind;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned Storage(tagSYMBOL *sym)
{
    unsigned v = sym->storage;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned External(tagSYMBOL *sym)
{
    unsigned v = sym->external;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned Discarded(tagSYMBOL *sym)
{
    unsigned v = sym->discarded;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned Keep(tagSYMBOL *sym)
{
    unsigned v = sym->keep;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned DataKind(tagSYMBOL *sym)
{
    unsigned v = sym->dataKind;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned char SegmentKind(tagSYMBOL *segment)
{
    unsigned char v = segment->field_4c;
    __assume(segment != 0);
    return v;
}

// @ 0x1005ecb0 forced 0,35,1,2,5,6,7,8,10,13,17,18,26,27,30,31,33,34,3,4~,9~,11,19,20,21,24,25,14,15,16~,22,23,32,28,29/12; reg _sym$1 ebx
void __fastcall SymbolEmission::EmitGlobalSymbol(void *section, tagSYMBOL *sym)
{
    if (!Emitted(sym) || Skipped(sym))
        return;
    if (Kind(sym) == 1 && (Storage(sym) == 1 || Storage(sym) == 3))
        return;
    if (Kind(sym) == 8 || Kind(sym) == 7 || Kind(sym) == 0xb)
        return;
    if (Kind(sym) == 1 && (sym->flags & 0x4000))
        return;
    if (Kind(sym) == 1 && (sym->flags & 0x400000) && SegmentKind(sym->segment) == 0x1d)
        return;
    if (!section && Kind(sym) == 4 && External(sym) && (sym->flags & 0x400000))
        return;
    tagMOD *module = sym->module;
    if ((module->field_398 & 2) || Ltcg.value) {
        if (Kind(sym) == 4) {
            if (External(sym) && !sym->keep && (DataKind(sym) == 5 || DataKind(sym) == 3))
                return;
            if (Discarded(sym) && !section)
                return;
        }
    }
    tagSYMLIST *entry = (tagSYMLIST *)getmem(0x28, sizeof(tagSYMLIST));
    entry->next = 0;
    entry->symbol = sym;
    if (sym->name && !strncmp(sym->name, g_10019408, 12)) {
        entry->next = module->emitHead;
        module->emitHead = entry;
        if (!module->emitTail)
            module->emitTail = entry;
    } else {
        if (module->emitTail)
            module->emitTail->next = entry;
        else
            module->emitHead = entry;
        module->emitTail = entry;
    }
}
