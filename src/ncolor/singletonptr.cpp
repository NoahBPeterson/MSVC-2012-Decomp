// The lazily initialised pointer to the physical-register overlap bit vectors.
#include "rwlock.h"
extern rwlock *global_symtab_lock;

class AutoWriteLock {
public:
    rwlock *m_lock;                                 // 0x0
    bool locked;                                    // 0x4
    AutoWriteLock(rwlock *, char *, int);
};

struct tagBV;
class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};

template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
public:
    T volatile value;
    operator T();
};
extern SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;

// @ 0x101080a0 forced 0,5,1,2,3,4; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
template<class T, rwlock *&Lock, class Init>
SingletonPtr<T, Lock, Init>::operator T()
{
    if (!NColPhysregOverlapsBvs.value) {
        AutoWriteLock lock(Lock, 0, 0);
        if (!NColPhysregOverlapsBvs.value)
            NColPhysregOverlapsBvs.value = Init::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs.value;
}

template class SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs>;
