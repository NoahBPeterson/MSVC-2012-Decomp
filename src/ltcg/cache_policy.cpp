// build: /Zc:wchar_t- /EHs-c-
#include <stdlib.h>
#include <string.h>
#pragma intrinsic(wcscmp)
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    __forceinline ~AutoWriteLock() { if (held) lock->Release(); }
};
struct tagFILEMAPLIST {
    tagFILEMAPLIST *next, *prev;
    unsigned short *name;
    char field_c[0x10];
    unsigned flags;
};
struct tagOBJMAPLIST { tagOBJMAPLIST *next, *prev; };
struct tagPCHFILELIST {
    tagPCHFILELIST *next;
    int field_4;
    void *view;
    unsigned size;
    int field_10;
    unsigned short *name;
};
template<class T, rwlock *&Lock> class LockedAccess {
public:
    T ptr;
};
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList, FileMapListEnd;
extern LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;

 // mapped IL bytes

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7fb0;
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e7f9c;
class ValidateNoWorkerWrite;
extern AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f98;
class ValidateNoWorkerWrite;
extern AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f94;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> ILMapThreshold;
unsigned roundUp(unsigned);
int LtcgUnmapAnObj(tagOBJMAPLIST *, int);
int LtcgUnmapAFile(tagFILEMAPLIST *);
enum { PchFile = 0x1000000 };

// @ 0x100f2160 forced 0,2,13,14,15,1,3,8,10,11,12,9/4,6,5,7; frame align pad; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
void LtcgUnmapAllFiles()
{
    tagFILEMAPLIST *prev = 0;
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    for (tagOBJMAPLIST *obj = g_103e7f94.value, *next; obj; obj = next) {
        next = obj->next;
        LtcgUnmapAnObj(obj, 0);
    }
    g_103e7f94.value = g_103e7f98.value = 0;
    tagFILEMAPLIST *file = FileMapList.ptr;
    FileMapList.ptr = FileMapListEnd.ptr = 0;
    while (file) {
        tagFILEMAPLIST *next = file->next;
        if (file->flags & PchFile) {
            if (prev)
                prev->next = file;
            else
                FileMapList.ptr = file;
            file->next = 0;
            file->prev = prev;
            FileMapListEnd.ptr = file;
            prev = file;
        } else {
            LtcgUnmapAFile(file);
            free(file->name);
            free(file);
            if (prev)
                prev->next = next;
            if (next)
                next->prev = prev;
        }
        file = next;
    }
}

// @ 0x100fd990 forced 0,9,10,14,2,3,4,5,6,15,12,13,1/11,16,20,22,23,24,25,26,27,31,28,29,21~,30,17,18,19,7,8; counts entry=1000 bi@13.0=0:0:0 bi@53.0=0:0:0 fill; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; speed off; reg ?ILMapThreshold@@3V?$AccessControlled@IVValidateNoWorkerWrite@@@@A$1 ecx; reg ?g_103e7f9c.value@@3IA eax; reg t173 edx; reg t181 edx; shrinkwrap off
void LtcgCachePolicy(unsigned bytes, int keepFilePolicy)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    unsigned needed = roundUp(bytes);
    if (!g_103e7fb0.value) {
        tagFILEMAPLIST *file = FileMapListEnd.ptr;
        while (g_103e7f9c.value + needed > ILMapThreshold.value) {
            if (!file)
                break;
            LtcgUnmapAFile(file);
            if (file->flags & PchFile) {
                for (tagPCHFILELIST *pch = PchList.ptr; pch; pch = pch->next) {
                    if (!wcscmp(file->name, pch->name)) {
                        pch->view = 0;
                        pch->size = 0;
                        break;
                    }
                }
            }
            file = file->prev;
        }
        if (!file && g_103e7f9c.value + needed > ILMapThreshold.value && !keepFilePolicy)
            g_103e7fb0.value = 1;
    }
    for (tagOBJMAPLIST *obj = g_103e7f98.value; g_103e7f9c.value + needed > ILMapThreshold.value && obj; obj = obj->prev)
        LtcgUnmapAnObj(obj, 0);
}
