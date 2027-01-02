// build: ltcg /Ob1 /Oy /EHs-c-
#include "rwlock.h"
extern rwlock *global_symtab_lock;

class AutoWriteLock {
    rwlock *m_lock;
    bool locked;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (locked) m_lock->Release(); }
};

AutoWriteLock::AutoWriteLock(rwlock *lock, char *, int) : m_lock(lock), locked(true)
{
    m_lock->AcquireExclusive();
}

struct D3DCompilerBlobFuncsHandle;
struct InitD3DCompilerBlobFuncsHandle {
    static D3DCompilerBlobFuncsHandle *create_new_value();
};

template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
    T volatile value;
public:
    operator T();
};

// @ 0x1023dd30 exact
template<class T, rwlock *&Lock, class Init>
SingletonPtr<T, Lock, Init>::operator T()
{
    if (!value) {
        rwlock *volatile &lock = Lock;
        __declspec(align(8)) AutoWriteLock guard(lock, 0, 0);
        if (!value)
            value = Init::create_new_value();
    }
    return value;
}

template class SingletonPtr<D3DCompilerBlobFuncsHandle *, global_symtab_lock, InitD3DCompilerBlobFuncsHandle>;
