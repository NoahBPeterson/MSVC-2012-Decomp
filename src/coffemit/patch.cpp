// Copies bytes over part of a data buffer, in the temporary file when the buffer was moved there.
typedef struct _iobuf FILE;

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6ff8;
class ValidateNoWorkerWrite;
extern AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) unsigned __cdecl fread(void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) int __cdecl fseek(FILE *, long, int);
extern "C" __declspec(dllimport) int __cdecl fclose(FILE *);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) void __cdecl free(void *);
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(FILE **, const wchar_t *, const wchar_t *);
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};
extern LockedAccess<unsigned short *, global_symtab_lock> CoffTmpFile;
struct IfileSpill {
    long position;
    unsigned size;
};
struct tagIFILE {
    int field_0;
    int field_4;
    IfileSpill *spill;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x67];
    tagIFILE *file;
};
#pragma pack(pop)
class DATABUF {
    DATABUF *next;
    unsigned used;
    unsigned size;
    char *data;
    int field_10;
    unsigned char flags;
public:
    void Patch(tagSYMBOL *sym, const char *bytes, unsigned length, unsigned offset, unsigned base);
};
// @ 0x100ffdb0 forced 0,6,7/1,2,3,4,5
void DATABUF::Patch(tagSYMBOL *sym, const char *bytes, unsigned length, unsigned offset, unsigned base)
{
    if (flags & 0x40) {
        tagIFILE *file = sym->file;
        fclose(((FILE *)g_103e6ff8.value));
        g_103e6ff8.value = 0;
        if (_wfopen_s(&((FILE *)g_103e6ff8.value), (const wchar_t *)CoffTmpFile.value, L"r+b"))
            g_103e6fb8.value(14, (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xde3);
        fseek(((FILE *)g_103e6ff8.value), file->spill->position + offset + base, 0);
        if (fwrite(bytes, length, 1, ((FILE *)g_103e6ff8.value)) != 1)
            g_103e6fb8.value(14, (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xde8);
        fclose(((FILE *)g_103e6ff8.value));
        g_103e6ff8.value = 0;
        _wfopen_s(&((FILE *)g_103e6ff8.value), (const wchar_t *)CoffTmpFile.value, L"rb");
    } else
        memcpy(data + offset, bytes, length);
}
