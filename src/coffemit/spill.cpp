// build: /GS /Zc:wchar_t-
// Moves the sections' data buffers to a temporary file when they take too much memory.
#include <stddef.h>
#pragma intrinsic(_alloca)
extern "C" void *__cdecl _alloca(size_t);

typedef struct _iobuf FILE;
extern "C" __declspec(dllimport) size_t __cdecl fwrite(const void *, size_t, size_t, FILE *);
extern "C" __declspec(dllimport) int __cdecl fclose(FILE *);
extern "C" __declspec(dllimport) void __cdecl free(void *);
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(FILE **, const wchar_t *, const wchar_t *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTempPathW(unsigned long, wchar_t *);
extern "C" __declspec(dllimport) unsigned __stdcall GetTempFileNameW(const wchar_t *, const wchar_t *, unsigned,
                                                                     wchar_t *);

struct DATABUF {
    DATABUF *next;                                   // a ring; the section points to the last one
    unsigned used;
    unsigned size;
    void *data;
    int field_10;
    unsigned char field_14_0 : 6;
    unsigned char spilled : 1;
};
struct IfileSpill {
    unsigned position;                               // in the temporary file
    unsigned size;
};
struct tagSYMBOL {
    char field_0[0x4d];
    unsigned char field_4d;
};
struct tagIFILE {
    DATABUF *last;
    unsigned size;                                   // of the buffers in memory
    IfileSpill *spill;
    tagIFILE *next;
    tagSYMBOL *symbol;
};

class rwlock;
template<class T, class rwlock *&Lock> class LockedAccess { public: T value; };
extern rwlock *global_symtab_lock;
extern LockedAccess<wchar_t *, global_symtab_lock> CoffTmpFile;

extern unsigned g_103e6fe8;                          // bytes in memory, all sections
extern tagIFILE *g_103e6fec, *g_103e6ff0;            // the sections that are not spilled yet: first, last
extern unsigned g_103e6ff4;                          // bytes in the temporary file
extern FILE *g_103e6ff8;
extern void (__fastcall *g_103e6fb8)(int, const wchar_t *, int);

char *getmem(unsigned pool, unsigned size);

enum { MAX_PATH_ = 260, POOL_FILE = 10, SPILL_ABOVE = 75000000 };

// @ 0x101b6640 exact
wchar_t *CoffGetTmpFileName()
{
    wchar_t *directory = (wchar_t *)_alloca((MAX_PATH_ - 13 + 1) * sizeof(wchar_t));
    if (!GetTempPathW(MAX_PATH_ - 13, directory))
        return 0;
    wchar_t *name = (wchar_t *)getmem(POOL_FILE, MAX_PATH_ * sizeof(wchar_t));
    return GetTempFileNameW(directory, L"c2", 0, name) ? name : 0;
}

// @ 0x101b6700 exact
void CoffSpillIfileToTmpFile(tagIFILE *file)
{
    if (file->symbol && (file->symbol->field_4d & 2))
        return;
    file->spill = (IfileSpill *)getmem(POOL_FILE, sizeof(IfileSpill));
    file->spill->position = g_103e6ff4;
    DATABUF *buffer = file->last;
    if (buffer) {
        DATABUF *last = buffer;
        do {
            buffer = buffer->next;
            if (buffer->used) {
                if (fwrite(buffer->data, buffer->used, 1, g_103e6ff8) != 1)
                    g_103e6fb8(14, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xd34);
                buffer->size = buffer->used;
                buffer->spilled = 1;
                free(buffer->data);
                buffer->data = 0;
            }
        } while (buffer != last);
    }
    unsigned size = file->size;
    file->spill->size = size;
    g_103e6ff4 += size;
    g_103e6fe8 -= size;
    file->size = 0;
}

// @ 0x101b67b0 exact
void CoffSpillIfilesToTmpFiles()
{
    tagIFILE *file = g_103e6fec;
    if (CoffTmpFile.value)
        fclose(g_103e6ff8);
    else
        CoffTmpFile.value = CoffGetTmpFileName();
    if (!CoffTmpFile.value)
        return;
    g_103e6ff8 = 0;
    if (_wfopen_s(&g_103e6ff8, CoffTmpFile.value, L"ab"))
        return;
    while (!file->spill) {
        if (g_103e6fe8 <= SPILL_ABOVE)
            break;
        if (file->size > 0)
            CoffSpillIfileToTmpFile(file);
        if (file->next) {
            g_103e6ff0->next = file;
            g_103e6ff0 = file;
            g_103e6fec = file->next;
            file->next = 0;
        }
        file = g_103e6fec;
    }
    fclose(g_103e6ff8);
    g_103e6ff8 = 0;
    _wfopen_s(&g_103e6ff8, CoffTmpFile.value, L"rb");
}
