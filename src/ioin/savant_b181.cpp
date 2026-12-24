// build: /EHs-c-
// Batch 181: mapping a file into memory.

// The Win32 imports this file calls, with the stdcall names the original build uses.
extern "C" __declspec(dllimport) void *__stdcall CreateFileW(const unsigned short *name,
    unsigned long access, unsigned long share, void *security, unsigned long disposition,
    unsigned long flags, void *templateFile);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void *file, unsigned long *high);
extern "C" __declspec(dllimport) void *__stdcall CreateFileMappingW(void *file, void *security,
    unsigned long protect, unsigned long maxHigh, unsigned long maxLow, const unsigned short *name);
extern "C" __declspec(dllimport) void *__stdcall MapViewOfFile(void *mapping, unsigned long access,
    unsigned long offsetHigh, unsigned long offsetLow, unsigned long bytes);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> g_fLowMemForFileMapping;
extern AccessControlled<int, ValidateNoWorkerWrite> g_fRetryOnFileMapFailure;
extern AccessControlled<int (__fastcall *)(void), ValidateNoWorkerWrite> pfn_FreeOneMappedFile;

__declspec(noreturn) void __fastcall ilmap_error(unsigned short *msg, unsigned code);


// ---- list.obj: ending the module listing ----

#include <map>
#include <set>
#include <string>
#include "pool.h"

struct tagSYMBOL;
struct _iobuf;

// A module of the object being compiled (only the fields this function reads).
struct tagMOD {
    tagMOD *next;                // 0x00
    int field_4;                 // 0x04
    char field_8[0x394 - 8];
    unsigned char charflags;     // 0x394
};

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

extern int g_103e7f64;
extern __declspec(thread) tagSYMBOL *tls_850;     // current module
extern __declspec(thread) int tls_854;
extern __declspec(thread) tagSYMBOL *tls_989c;    // current segment
extern __declspec(thread) void *tls_98a4;         // listing callback table
extern __declspec(thread) int tls_123f4;          // non-zero for WVM functions

// The output buffer of one listed symbol, 0x28 bytes.
typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> > ListerString;
class LISTER_BUFFER {
public:
    struct ListBufferSorter {
        bool operator()(LISTER_BUFFER *, LISTER_BUFFER *) const;
    };
    tagSYMBOL *symbol;                           // +0
    ListerString text;                           // +4, 0x18 bytes
    unsigned char field_1c;
    unsigned char spilled;                       // +0x1d
    unsigned char pad_1e[2];
    unsigned length;                             // +0x20
    unsigned filepos;                            // +0x24
    void Unspill();
    void Print(_iobuf *) const;
    void operator delete(void *) {}
};

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
                 UTCPoolAllocator<7, LISTER_BUFFER *> > ListBufferSet;
typedef std::map<tagMOD *, ListBufferSet, std::less<tagMOD *>,
                 UTCPoolAllocator<7, std::pair<tagMOD *, ListBufferSet> > > ListBufferMap;

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };
void __fastcall freemem(tagMEMPOOL);
tagSYMBOL *__fastcall LiPrintSegEnd(tagSYMBOL *);
void __fastcall LiPrintEnd();
void __fastcall LiInsertListerBuffer(void *, tagSYMBOL *);
void __fastcall walk_syms_with_context(int, void *, void (__fastcall *)(void *, tagSYMBOL *));
void *__fastcall sub_101ce7e0(tagMOD *);

// Prints what the modules buffered while they were listed, then frees the listing pool.
// @ 0x100f5450 open 75% inline: the STL constructors and destructors inline differently (_Buyheadnode and erase where the original calls _Tree_alloc and _Tidy), the frame is not 8-aligned, and the set iterator comparison is inlined
void __fastcall LiModuleEnd()
{
    if (g_103e7f64 == 0) {
        freemem((tagMEMPOOL)8);
        return;
    }
    {
        ListBufferMap buffers;
        tls_989c = LiPrintSegEnd(tls_989c);
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            tls_854 = mod->field_4;
            if (mod->charflags & 1)
                buffers.insert(std::make_pair(mod, ListBufferSet()));
        }
        walk_syms_with_context(0, &buffers, LiInsertListerBuffer);
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            tls_854 = mod->field_4;
            if (!(mod->charflags & 1))
                continue;
            tls_850 = (tagSYMBOL *)mod;
            ListBufferSet &set = buffers[mod];
            for (ListBufferSet::iterator it = set.begin(); it != set.end(); ++it) {
                LISTER_BUFFER *buf = *it;
                buf->Unspill();
                buf->Print((_iobuf *)sub_101ce7e0(mod));
                delete buf;
            }
            (*(void (__fastcall **)())((char *)tls_98a4 + 4))();
        }
        LiPrintEnd();
    }
    freemem((tagMEMPOOL)8);
}
