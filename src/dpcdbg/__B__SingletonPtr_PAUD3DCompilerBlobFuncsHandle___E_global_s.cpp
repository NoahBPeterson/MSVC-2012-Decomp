// build: ltcg /Ob1 /Oy
class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

// Keep the constructor visible so LTCG can omit the unused file and line.
class AutoWriteLock {
public:
    rwlock *lock;
    bool locked;
    AutoWriteLock(rwlock *, char *, int);
};
AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireExclusive();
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
        // 8-byte aligned local: the original has the and esp,-8 frame
        __declspec(align(8)) AutoWriteLock guard(lock, 0, 0);
        if (!value)
            value = Init::create_new_value();
        if (guard.locked)
            guard.lock->Release();
    }
    return value;
}

template class SingletonPtr<D3DCompilerBlobFuncsHandle *, global_symtab_lock, InitD3DCompilerBlobFuncsHandle>;
