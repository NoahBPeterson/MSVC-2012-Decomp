// build: ltcg /Zc:wchar_t-
// Listing data symbols without an initial value: a COMM directive or a DUP (?) in their segment.
#include "context.h"
struct tagMOD {
    char field_0[0x394];
    unsigned char listing : 1;                  // +0x394
};

struct SymbolType { unsigned base : 5, storage : 4; };

#pragma pack(push, 1)
struct tagSYMBOL {
    void *field_0;
    char *name;                                 // +4
    tagMOD *module;                          // +8
    tagSYMBOL *segment;                         // +0xc
    char field_10[0xc];
    int size;                                   // +0x1c
    int flags20;                                // +0x20
    char field_24[0x10];
    unsigned char kind;                         // +0x34
    char field_35;
    unsigned char defined : 1, : 1, imported : 1;   // +0x36
    char field_37[4];
    SymbolType type;                            // +0x3b
    union {
        unsigned position;                      // +0x3f, of a segment: the next free offset
        unsigned char data;                     // of a data symbol: bits 1 to 3 the kind, bit 5 an array
    };
    int align;                                  // +0x43, of a segment
    char field_47[0x21];
    int elementSize;                            // +0x68
};
#pragma pack(pop)

int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
char *LiSizeToMasmSz(unsigned type, int size);
int LiUndnameComment(tagSYMBOL *sym, int flag);

char *MdGetSymStorageSz(int size);
char *list_namestring(tagSYMBOL *sym);
__declspec(noreturn) void assert(const unsigned short *file, int line);

extern const char szNewline[];

// Every read through this accessor stays a read of its own.
static __forceinline CContext *State() { CContext *state = &tlsContext; __assume(state != 0); return state; }

static __forceinline unsigned char IsDefined(tagSYMBOL *sym) { unsigned char v = sym->defined; __assume(sym != 0); return v; }
static __forceinline unsigned char IsImported(tagSYMBOL *sym) { unsigned char v = sym->imported; __assume(sym != 0); return v; }
static __forceinline unsigned StorageOf(tagSYMBOL *sym) { unsigned v = sym->type.storage; __assume(sym != 0); return v; }
static __forceinline unsigned DataKindOf(tagSYMBOL *sym) { unsigned v = (sym->data >> 1) & 7; __assume(sym != 0); return v; }

static __forceinline unsigned IsArray(unsigned data) { unsigned v = (data >> 5) & 1; __assume(v <= 1); return v; }

static __forceinline void NewLine()
{
    State()->column = 0;
    LiPrint(szNewline);
}

struct tagListFuncTable {
    char field_0[0x1c];
    tagSYMBOL *(__fastcall *segdef)(tagSYMBOL *, int);
};
__declspec(noinline) tagSYMBOL *LiPrintSegDef(tagSYMBOL *sym, int)
{
    if (!sym) return tlsContext.segment;
    if (sym->module != tlsContext.module) return sym;
    return tlsContext.tls_98a4->segdef(sym, 0);
}

// @ 0x101d0130 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,24,20,21,23,22,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46
void LiPrintUninit(tagSYMBOL *sym)
{
    tagMOD *module = sym->module;
    if (module != State()->module || !IsDefined(sym) || IsImported(sym) || !State()->module->listing)
        return;
    if (sym->kind != 1 || StorageOf(sym) == 2)
        return;
    tagSYMBOL *segment = sym->segment;
    if (!segment)
        return;
    if (DataKindOf(sym) != 2 && DataKindOf(sym) != 6 && DataKindOf(sym) != 5)
        return;
    if (sym->flags20 & 0x480)
        return;

    State()->segment = LiPrintSegDef(segment, 0);
    unsigned data = sym->data;
    int size = IsArray(data) ? sym->elementSize : sym->size;
    SymbolType type = sym->type;
    if (!LiSizeToMasmSz(type.base, size))
        size = 1;
    int count = sym->size / size;
    int align = 4;
    if (size <= 4) {
        if (State()->segment->align <= 4)
            align = State()->segment->align;
    } else {
        align = State()->segment->align > 8 ? 8 : State()->segment->align;
    }

    switch ((data >> 1) & 7) {
    case 2:
        switch (type.storage) {
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\list.c", 0x7bb);
        case 3:
            LiPrint("COMM\t%s:%s", list_namestring(sym), LiSizeToMasmSz(type.base, size));
            if (count > 1)
                State()->column += LiPrint(":0%lxH", count);
            if (sym->name && *sym->name == '?')
                LiUndnameComment(sym, 1);
            NewLine();
            return;
        case 1:
        case 4:
            break;
        }
    }

    if (State()->segment->position % align) {
        LiPrint("\tALIGN\t%d\n", align);
        NewLine();
        tagSYMBOL *current = State()->segment;
        current->position = (current->position + align - 1) & ~(align - 1);
    }
    State()->column += LiPrint("%s", list_namestring(sym));
    LiSetColumn(8);
    if (size == 16) {
        size = 1;
        count *= 16;
    }
    if (size == 32) {
        size = 1;
        count *= 32;
    }
    State()->column += LiPrint("%s", MdGetSymStorageSz(size));
    LiSetColumn(16);
    State()->column += LiPrint("0%lxH DUP (?)", count);
    if (sym->name && *sym->name == '?')
        LiUndnameComment(sym, 1);
    NewLine();
    State()->segment->position += count * size;
}
