// build: /EHs-c-
#include "startup_table.h"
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
    ~AutoWriteLock() { if (held) lock->Release(); }
};

struct D3DCompilerHandle;
struct DpcmiHandle;
struct InitD3DCompilerHandle {
    static D3DCompilerHandle *create_new_value();
};
struct InitDpcmiHandle {
    static DpcmiHandle *create_new_value();
};

template<class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    volatile T value;
    __forceinline SingletonPtr() { value = 0; }
    operator T();
    __forceinline T get()
    {
        if (!value) {
            AutoWriteLock guard(Lock, 0, 0);
            if (!value)
                value = Init::create_new_value();
        }
        return value;
    }
};

extern SingletonPtr<D3DCompilerHandle *, global_symtab_lock, InitD3DCompilerHandle> d3dCompilerHandle;
extern SingletonPtr<DpcmiHandle *, global_symtab_lock, InitDpcmiHandle> dpcmiHandle;

// @ 0x1022a890 forced frame align on; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
template<> SingletonPtr<D3DCompilerHandle *, global_symtab_lock, InitD3DCompilerHandle>::operator D3DCompilerHandle *()
{
    return d3dCompilerHandle.get();
}

// @ 0x1022a8e0 forced conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
template<> SingletonPtr<DpcmiHandle *, global_symtab_lock, InitDpcmiHandle>::operator DpcmiHandle *()
{
    return dpcmiHandle.get();
}

// The two globals. They are set to zero when the compiler starts; the markers are those of the start-up functions.

// @ 0x10296b50 exact
SingletonPtr<D3DCompilerHandle *, global_symtab_lock, InitD3DCompilerHandle> d3dCompilerHandle;

// @ 0x10296b60 exact
SingletonPtr<DpcmiHandle *, global_symtab_lock, InitDpcmiHandle> dpcmiHandle;
