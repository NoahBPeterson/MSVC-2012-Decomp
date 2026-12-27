class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
public:
    AutoWriteLock(rwlock *, char *, int) throw();
    rwlock *lock;
    bool held;
    void release() {
        if (held)
            lock->Release();
    }
};

struct tagFILEMAPLIST { tagFILEMAPLIST *next, *prev; };
struct tagOBJMAPLIST { tagOBJMAPLIST *next, *prev; };
template<class T, rwlock *&Lock> class LockedAccess {
public:
    T ptr;
};
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapListEnd;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f98;
int LtcgUnmapAFile(tagFILEMAPLIST *) throw();
int LtcgUnmapAnObj(tagOBJMAPLIST *, int) throw();

// Spell out both releases: a scoped destructor shares a single return value.
// @ 0x101d1c10 forced 0,1,2,3,4,8,9,10,11,12,13,14,15,5,6,7; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
int LtcgUnmapAFileOrAnObj()
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    for (tagFILEMAPLIST *f = FileMapListEnd.ptr; f; f = f->prev) {
        if (LtcgUnmapAFile(f)) {
            guard.release();
            return 1;
        }
    }
    for (tagOBJMAPLIST *o = g_103e7f98.value; o; o = o->prev) {
        if (LtcgUnmapAnObj(o, 0)) {
            guard.release();
            return 1;
        }
    }
    guard.release();
    return 0;
}
