// ModEnumerateExternalFilenames from mod.obj: lists the other files that this compilation reads or writes.

struct tagPCHFILELIST {
    tagPCHFILELIST *next;              // 0x00
    unsigned short *name;           // 0x04
};
struct tagPDBFILELIST {
    tagPDBFILELIST *next;           // 0x00
    unsigned short *name;           // 0x04
};
struct comment {
    comment *next;                  // 0x00
    int kind;                       // 0x04
    char *text;                     // 0x08
};
struct tagCILMETASCOPE { char field_0[0xa4]; };
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // 0x2f4
    unsigned char flags398;         // 0x398
};
struct ThreadState { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) ThreadState tls_8;

class ValidateNoWorkerWrite;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<comment *, ValidateNoWorkerWrite> Comment_list;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoFilename;
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&lock> class LockedAccess { public: T value; };
extern LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;
extern LockedAccess<tagPDBFILELIST *, global_symtab_lock> PdbList;

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned codePage, unsigned long flags,
                                                                   const char *text, int length,
                                                                   unsigned short *out, int size);
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(unsigned short *to, unsigned size, const unsigned short *from);
extern "C" unsigned __cdecl wcslen(const unsigned short *text);
extern "C" unsigned __cdecl strlen(const char *text);
#pragma intrinsic(strlen, wcslen)
int IMetaGetSymbolStoreFileName(tagCILMETASCOPE *scope, unsigned short *out, unsigned long *length);

// Each record is a number of 32 bits, which says what the file is, and its name with the 0 at the end.
template <class File>
static __forceinline void AddRecord(unsigned short *&out, unsigned &size, unsigned long &total, unsigned long kind,
                                    File *file)
{
    if (out) {
        *(unsigned long *)out = kind;
        out += 2;
        size -= 2;
        wcscpy_s(out, size, file->name);
        out += wcslen(file->name) + 1;
        size -= wcslen(file->name) + 1;
    } else {
        total += wcslen(file->name) + 3;
    }
}

// @ 0x10194800 forced 0,1,2,3,4,5,6,7,8,9,10,11,16,30,12,13,14,15,17,19,20,21,22,23,24,25,26,18,27,28,29/31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50; counts entry=1000 fill L3=900/100 L5=1000/0 L7=1000/0 L8=0/0 L19=100/900 L22=900/0 L26=900/0 L27=0/0 L35=100/900 L36=800/100 L39=50/50 L40=50/0; speed off; spill k0x2; reg total$1#1 edx; reg total$1#2 ecx; reg total$1#3 ecx
// Returns the number of 16-bit units that the records need; without a buffer it only counts them.
unsigned long __fastcall ModEnumerateExternalFilenames(unsigned short *out, unsigned size)
{
    unsigned long total = 0;
    for (tagPCHFILELIST *pch = PchList.value; pch; pch = pch->next)
        AddRecord(out, size, total, 0, pch);
    for (tagPDBFILELIST *pdb = PdbList.value; pdb; pdb = pdb->next)
        AddRecord(out, size, total, 2, pdb);
    if (PogoMasterFlag.value == 2) {
        if (out) {
            *(unsigned long *)out = 1;
            out += 2;
            size -= 2;
            __assume(size != 0);        // keeps the subtraction out of the argument
            wcscpy_s(out, size, PogoFilename.value);
            out += wcslen(PogoFilename.value) + 1;
        } else {
            total += wcslen(PogoFilename.value) + 3;
        }
    }
    if (tls_8.module) {
        unsigned long length;
        unsigned short *name = out + 2;
        if (!out) {
            _ReadWriteBarrier();        // keeps the branch, which c2 would turn into sbb and and
            name = 0;
        }
        if (IMetaGetSymbolStoreFileName(&tls_8.module->scope, name, &length)) {
            if (out) {
                *(unsigned long *)out = 2;
                out += length + 2;
            } else {
                total += length + 2;
            }
        }
    }
    for (comment *c = Comment_list.value; c; c = c->next) {
        if (c->kind == 0xd) {
            const char *text = c->text;
            int textLength = strlen(text);
            if (out) {
                *(unsigned long *)out = tls_8.module->flags398 & 8 ? 4 : 3;
                out += 2;
                MultiByteToWideChar(65001, 0, text, -1, out, textLength + 1);
                out += textLength + 1;
            } else {
                total += textLength + 3;
            }
        }
    }
    return total;
}
