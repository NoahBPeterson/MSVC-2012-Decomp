// Symbol emission: adds a global symbol to its module's emit list (symbolemission.obj).
#include "module.h"
#include "fesymbol.h"
struct tagSYMLIST;

#pragma pack(push, 1)
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};


class SymbolEmission {
    static void EmitGlobalSymbol(void *, tagSYMBOL *);
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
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
    unsigned v = sym->storage_3f_1;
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
    if ((module->field_398_u & 2) || Ltcg.value) {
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
    if (sym->name && !strncmp(sym->name, "__@@_PchSym_", 12)) {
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
