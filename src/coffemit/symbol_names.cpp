// build: /Zc:wchar_t-
#include "coffemit.h"
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
#include <stdio.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> ECoff, Ltcg;
class rwlock;
extern rwlock *global_symtab_lock;
template<class T, rwlock *&Lock> class LockedAccess { public: T value; };
extern LockedAccess<unsigned short *, global_symtab_lock> CoffTmpFile;
extern "C" __declspec(dllimport) int __cdecl _wunlink(const unsigned short *);
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6ff8;
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6fa8;
extern AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;

struct tagSTRINGTABLEITEM {
    char *text;
    unsigned short size;
    unsigned char emitted : 1;
};
extern AccessControlled<BTree<10, tagSTRINGTABLEITEM> *, ValidateNoWorkerWrite> g_103e6fcc;

struct CoffSymbolRecord {
    union {
        char name[8];
        struct { unsigned zeroes, offset; };
        const char *filename;
    };
    char field_8[9];
    unsigned char auxCount;
};
struct tagCOFF_SYM {
    int kind;
    char field_4[8];
    CoffSymbolRecord *record;
};

// @ 0x100f6e20 forced 0,1,3/2
void StringWrite(tagSTRINGTABLEITEM *item)
{
    if (item->emitted && fwrite(item->text, item->size, 1, ((FILE *)g_103e6fa8.value)) != 1)
        g_103e6fb8.value(14, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xe54);
}

// @ 0x100f7190 forced 0,1,2,3,4,6/5; reg size edi; reg record edx; reg t176 ecx
int CoffCopySymName(void *symbol, char *out, int)
{
    CoffSymbolRecord *record = ((tagCOFF_SYM *)symbol)->record;
    int size;
    if (record->zeroes) {
        const char *name = record->name;
        size = 1;
        do {
            if (!(*out++ = *name++))
                break;
        } while (size++ < 8);
        // Even a copied terminator branches here, leaving a second zero.
        *out = 0;
    } else {
        tagSTRINGTABLEITEM *item = g_103e6fcc.value->Find(record->offset);
        size = item->size;
        memcpy(out, item->text, size);
    }
    return size;
}

// @ 0x1018a4f0 forced 0,1,3,2,4/5,6,7; speed off
int CoffGetAuxSymCount(void *symbol)
{
    tagCOFF_SYM *sym = (tagCOFF_SYM *)symbol;
    switch (sym->kind) {
    case 1:
        return strlen(sym->record->filename) / (ECoff.value ? 20 : 18) + 1;
    case 2:
        return 1;
    default:
        return sym->record->auxCount;
    }
}

// @ 0x100fb440 forced 0,4,1/2,3
void CoffCleanupTmpFile()
{
    if (!Ltcg.value)
        return;
    FILE *file = ((FILE *)g_103e6ff8.value);
    if (file) {
        g_103e6ff8.value = 0;
        fclose(file);
        unsigned short *path = CoffTmpFile.value;
        if (path) {
            CoffTmpFile.value = 0;
            _wunlink(path);
        }
    }
}
