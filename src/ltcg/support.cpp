// Whole-program-link (LTCG) helpers in ltcg.obj.
#include "context.h"
#include "access.h"

char *getmem(unsigned pool, unsigned size);

struct tagSymbolData;
struct tagSYMBOL {
    char field_0[4];
    char *name;            // 0x4
    tagSymbolData *data;   // 0x8: the module this symbol belongs to
};
struct tagSymbolData {
    char field_0[0x2d8];
    unsigned __int64 token; // 0x2d8: the object-token pair (low and high)
};

// @ 0x101d1bf0 exact
void *__fastcall CoffGetNextSection(int);

void __fastcall LtcgSkipContrib(unsigned long count)
{
    for (; count; --count)
        CoffGetNextSection(0);
}

// @ 0x101d17e0 exact
void __fastcall LtcgGetSymToken(tagSYMBOL *sym, unsigned __int64 *token)
{
    *token = sym->data->token;
}

// A pair of symbols whose object-code size disagreed.
struct DiffSizeNode {
    DiffSizeNode *next;   // 0
    tagSYMBOL *a;         // 4
    tagSYMBOL *b;         // 8
};
extern AccessControlled<DiffSizeNode *, ValidateNoWorkerWrite> g_103e7f68;      // head of the list of disagreeing pairs

// @ 0x101d1b90 exact
void __fastcall LtcgRemoveFromDifferentSizeSymbolList(tagSYMBOL *sym)
{
    DiffSizeNode *prev = 0;
    DiffSizeNode *cur = g_103e7f68.value;
    while (cur && sym != cur->a && sym != cur->b) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur)
        return;
    if (prev)
        prev->next = cur->next;
    else
        g_103e7f68.value = cur->next;
}

// @ 0x101d1690 exact
void __fastcall LtcgAddToDifferentSizeSymbolList(tagSYMBOL *a, tagSYMBOL *b)
{
    DiffSizeNode *node = (DiffSizeNode *)getmem(0x11, 0xc);
    node->a = a;
    node->b = b;
    node->next = g_103e7f68.value;
    g_103e7f68.value = node;
}

struct tagOBJMAPLIST {
    tagOBJMAPLIST *next;   // 0
    tagOBJMAPLIST *prev;   // 4
    char field_8[4];
    unsigned field_c[8];       // 0xc
    unsigned field_2c[8];      // 0x2c
    unsigned field_4c[8];      // 0x4c
    unsigned field_6c[8];      // 0x6c
    unsigned field_8c[8];      // 0x8c
    unsigned field_ac[8];      // 0xac
};
int __fastcall LtcgMappingIsSubset(tagOBJMAPLIST *map, int a, int b);

// @ 0x101d18e0 exact
int __fastcall LtcgMappingIsSubset(tagOBJMAPLIST *map, int a, int b)
{
    unsigned startB = map->field_6c[b] - map->field_c[b] + map->field_2c[b];
    unsigned endA = map->field_4c[a] + map->field_6c[a];
    unsigned endB = map->field_8c[b] + startB;
    return (map->field_6c[a] >= startB) && (endA <= endB);
}

int __fastcall LtcgFindMappingIndex(tagOBJMAPLIST *map, int count);

tagSYMBOL *__fastcall ModFindL2GlobDefSymByName(char *name);

// @ 0x101d1920 exact
unsigned __int64 __fastcall LtcgObjtkFromSzSymbol(char *name)
{
    tagSYMBOL *sym = ModFindL2GlobDefSymByName(name);
    if (sym && sym->data)
        return sym->data->token;
    if (!sym)
        return (unsigned __int64)-1;
    return 0;
}

extern int g_103e7f8c;
extern char *g_103e7f88;

class rwlock {
public:
    void Release();
};
struct tagPCHFILELIST;
extern rwlock *global_symtab_lock;   // ?global_symtab_lock@@3PAVrwlock@@A

// ?PchList@@3V?$LockedAccess@PAUtagPCHFILELIST@@$E?global_symtab_lock@@3PAVrwlock@@A@@A
extern LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;

class AutoWriteLock {
public:
    AutoWriteLock(rwlock *lock, char *file, int line) throw();
    ~AutoWriteLock() throw() { if (field_4) field_0->Release(); }
    rwlock *field_0;   // 0
    char field_4;      // 4
};

extern AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f94;
extern AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f98;

// @ 0x101d1b20 forced shrinkwrap off; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
void __fastcall LtcgPromoteObj(tagOBJMAPLIST *map)
{
    AutoWriteLock lock(global_symtab_lock, 0, 0);
    if (map->prev) {
        map->prev->next = map->next;
        if (map->next)
            map->next->prev = map->prev;
        else
            g_103e7f98.value = g_103e7f98.value->prev;
        map->next = g_103e7f94.value;
        map->prev = 0;
        g_103e7f94.value->prev = map;
        g_103e7f94.value = map;
    }
}

struct tagFILEMAPLIST {
    tagFILEMAPLIST *next;   // 0
    tagFILEMAPLIST *prev;   // 4
    char field_8[0xc];
    void *view;
    unsigned size;
    char field_1c[0x88];
};
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList;
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapListEnd;

extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void *);
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e7f9c;     // mapped IL bytes
unsigned roundUp(unsigned) throw();

// @ 0x100f2210 forced 0,2,3,1
int LtcgUnmapAFile(tagFILEMAPLIST *file) throw()
{
    if (!file->view)
        return 0;
    UnmapViewOfFile(file->view);
    g_103e7f9c.value -= roundUp(file->size);
    file->view = 0;
    return 1;
}

// @ 0x100fd7c0 forced frame align pad; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
void LtcgAddToMappedILByteCount(unsigned bytes)
{
    AutoWriteLock lock(global_symtab_lock, 0, 0);
    g_103e7f9c.value += roundUp(bytes);
}

int __fastcall LtcgUnmapAnObj(tagOBJMAPLIST *, int) throw();

struct PchNode {
    PchNode *next;          // 0
    char field_4[0x18];
    void *field_1c;         // 0x1c: the owning module/token
};

// @ 0x101d1bc0 exact
void __fastcall LtcgResetPCHContainer()
{
    PchNode *p = (PchNode *)PchList.value;
    if (!p)
        return;
    for (; p; p = p->next) {
        if (p->field_1c == ((void *&)tlsContext.module))
            p->field_1c = 0;
    }
}

void __fastcall EncInit();
void __fastcall CoffCloseMetaData();
void __fastcall CoffCloseAllSections();

struct WinMdModule {
    WinMdModule *next;      // 0
    void *field_4;          // 4
    char field_8[0x390];
    unsigned field_398;     // 0x398
};

// ?ModListHead@@3V?$AccessControlled@PAUtagMOD@@VValidateNoWorkerWrite@@@@A
struct tagMOD;
class ValidateNoWorkerWrite { };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

extern AccessControlled<unsigned, ValidateNoWorkerWrite> AllocationGranularity;
char *__fastcall FMapFile(unsigned short *name, unsigned *handle, unsigned offset, unsigned size);
unsigned __fastcall roundUp(unsigned);
void __fastcall LtcgCachePolicy(unsigned, int);
void __fastcall LtcgAddToMappedILByteCount(unsigned);

// @ 0x101d1800 forced reg _aligned$1 eax; reg _index$1 eax; frame align pad; reg t261 ebx; order 0 10 < 8
// Both arms store the size through p4: c2 merges the two heads between the compare and its jump, as in the original.
char *__fastcall LtcgMapILSection(unsigned short *out, tagOBJMAPLIST *map, int index, int *p4)
{
    int idx = index;
    index = 0;   // the argument's stack slot is reused as FMapFile's output
    int mapped;
    if (map->field_ac[idx] != -1) {
        mapped = map->field_4c[idx];
        *p4 = mapped;
    } else {
        mapped = map->field_4c[idx];
        *p4 = mapped;
        int other = LtcgFindMappingIndex(map, idx);
        if (other != idx) {
            unsigned base = map->field_6c[other] - map->field_c[other] + map->field_2c[other];
            map->field_ac[idx] = other;
            map->field_c[idx] = map->field_6c[idx] - base + map->field_2c[other];
            map->field_2c[idx] = map->field_2c[other];
        } else {
            unsigned size = map->field_6c[idx];
            unsigned aligned = size - size % AllocationGranularity.value;
            mapped -= aligned;
            __assume(mapped != 0);  // keeps the subtraction apart from the addition in roundUp's argument
            char *addr = FMapFile(out, (unsigned *)&index, aligned, roundUp(size + mapped));
            if (idx != 7)
                LtcgCachePolicy(index, 0);
            map->field_2c[idx] = (unsigned)addr;
            map->field_c[idx] = (unsigned)addr - aligned + size;
            map->field_ac[idx] = idx;
            map->field_8c[idx] = index;
            LtcgAddToMappedILByteCount(index);
        }
    }
    return (char *)map->field_c[idx];
}

// @ 0x101d1700 exact
void __fastcall LtcgGenerateWinMDOnly()
{
    EncInit();
    ((void *&)tlsContext.module) = ModListHead.value;
    while (((void *&)tlsContext.module)) {
        tlsContext.moduleName = ((WinMdModule *)((void *&)tlsContext.module))->field_4;
        unsigned flags = ((WinMdModule *)((void *&)tlsContext.module))->field_398;
        if ((flags & 2) || ((flags & 8) && (int)flags >= 0))
            CoffCloseMetaData();
        ((void *&)tlsContext.module) = ((WinMdModule *)((void *&)tlsContext.module))->next;
    }
    CoffCloseAllSections();
}

class CLinkData {
public:
    void *AllocBuffer(int len);   // __thiscall: this in ecx, len on stack
};
int __fastcall CoffGetFileNameLength(void *p);
void __fastcall CoffGetFileName(void *p, char *buf, unsigned len);

// @ 0x101d1760 exact
struct LtcgMod4 {
    char field_0[4];
    wchar_t *name;   // 4
};
struct IsymArg {
    char field_0[8];
    LtcgMod4 *mod;   // 8
};

// @ 0x101d17a0 exact
void __fastcall LtcgGetISymModuleName(unsigned __int64 input, void *output)
{
    wchar_t *p = ((IsymArg *)input)->mod->name;
    wchar_t *base = p + 1;
    while (*p++ != 0)
        ;
    int n = p - base;
    int *o = (int *)output;
    o[0] = (int)(((IsymArg *)input)->mod->name);
    o[1] = n * 2 + 2;
}

int __fastcall LtcgGetCOFFFileName(void *p, void *buf)
{
    if (*(int *)p == 1) {
        int len = CoffGetFileNameLength(p) + 1;
        char *dst = (char *)((CLinkData *)buf)->AllocBuffer(len);
        CoffGetFileName(p, dst, len);
        return 1;
    }
    return 0;
}

extern "C" size_t strlen(const char *);
#pragma intrinsic(strlen)

extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLoweredReader;

struct tagMOD {
    char field_0[4];
    void *field_4;          // 4
    void *field_8;          // 8
    char field_c[0x2cc];    // 0xc
    unsigned __int64 token; // 0x2d8
    char field_2e0[0xa8];   // 0x2e0
    unsigned flags_388;     // 0x388
    char field_38c[8];      // 0x38c
    unsigned flags_394;     // 0x394
    unsigned flags_398;     // 0x398
    char field_39c[0x14bc]; // 0x39c
    char name_buf[0x1020];  // 0x1858
};

tagMOD *__fastcall ModNew(unsigned short *name, int);
void __fastcall ModSetModuleFlags(tagMOD *);
void __fastcall LtcgBuildSegments();
void __fastcall MSILInit(tagMOD *mod, unsigned short *name, tagSYMBOL **sym, unsigned short flag);
void __fastcall add_comment(int, char *);
void __declspec(noreturn) __fastcall assert(const unsigned short *, int);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *dst, unsigned size, const char *src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char *dst, unsigned size, const char *src);

// @ 0x101d1980 forced conv ?MSILInit@@YIXPAUtagMOD@@PAGPAPAUtagSYMBOL@@G@Z dead=3
void *__fastcall LtcgProcessMSIlExe(unsigned short *name, unsigned long, unsigned long,
                                    unsigned __int64 token, unsigned short flag)
{
    ((void *&)tlsContext.module) = ModNew(name, 1);
    ((tagMOD *)((void *&)tlsContext.module))->token = token;
    ((tagMOD *)((void *&)tlsContext.module))->flags_388 |= 2;
    ModSetModuleFlags((tagMOD *)((void *&)tlsContext.module));
    MSILLowered.value = MSILLoweredReader.value;
    ((tagMOD *)((void *&)tlsContext.module))->field_8 = ((tagMOD *)((void *&)tlsContext.module))->field_4;
    ((tagMOD *)((void *&)tlsContext.module))->flags_388 |= 4;
    ((tagMOD *)((void *&)tlsContext.module))->flags_398 |= 2;
    ((tagMOD *)((void *&)tlsContext.module))->flags_398 |= 1;
    ((tagMOD *)((void *&)tlsContext.module))->flags_394 &= 0xfffbffff;
    LtcgBuildSegments();
    unsigned *slot = (unsigned *)&token + 1;  // the token's high half is dead, so its slot holds sym
    MSILInit((tagMOD *)((void *&)tlsContext.module), name, (tagSYMBOL **)slot, flag);
    tagSYMBOL *sym = *(tagSYMBOL **)slot;
    if (sym) {
        size_t len = strlen(sym->name);
        if (len + 7 >= 0x1020)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ltcg.c", 0x2ce);
        char *buf = tlsContext.nameBuffer;
        strcpy_s(buf, 0x1020, "-entry:");
        strcat_s(buf, 0x1020, sym->name);
        add_comment(10, buf);
    }
    add_comment(4, "mscoree.lib");
    return ((void *&)tlsContext.module);
}
