// build: /EHs-c-
#include "rwlock.h"
struct tagSYMBOL;
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};
class InitEHDataSeg {
public:
    static tagSYMBOL *create_new_value();
};
template<class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    volatile T value;
    operator T();
};
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitEHDataSeg> EHDataSeg;

// @ 0x101168e0 forced 0,5,1,2,3,4; frame align on; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
template<> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitEHDataSeg>::operator tagSYMBOL *()
{
    if (!EHDataSeg.value) {
        AutoWriteLock guard(global_symtab_lock, 0, 0);
        if (!EHDataSeg.value)
            EHDataSeg.value = InitEHDataSeg::create_new_value();
    }
    return EHDataSeg.value;
}
