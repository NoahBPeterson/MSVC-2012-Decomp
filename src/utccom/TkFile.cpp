// build: /GS /EHs-c-
// Token of the file a contribution came from (utccom.obj).
#include <excpt.h>
struct _EXCEPTION_POINTERS;
struct tagCOFF_SYM;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern int AbortInProgress;
void ExitPass(int);
unsigned __int64 CoffGetSymToken(void *item);

class rwlock {
public:
    void AcquireShared();
    void Release();
};
extern rwlock *global_symtab_lock;

// Local copy of the shared-lock guard, so it can be inlined here.
class AutoReadLock {
    rwlock *lock;
    bool locked;
public:
    __forceinline AutoReadLock(rwlock *l, char *, int) : lock(l), locked(true) { lock->AcquireShared(); }
    __forceinline ~AutoReadLock() { if (locked) lock->Release(); }
};

template<int Pool, class T> class BTree {
public:
    T **FindCore(unsigned index);
};
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;

struct CObjectContrib {
    struct XObjectContrib {
        virtual long __stdcall TkFile(unsigned __int64 *out);
    };
};

struct ContribOwner {
    char field_0[8];
    unsigned symIndex;
};

// @ 0x1011af90 open 87% other: body matches (lock guard, FindCore, token store); the SEH filter/handler are unnamed funclets (shared table g_102e1098 in the original) and the cold ExitPass block sits at the end in the original
long __stdcall CObjectContrib::XObjectContrib::TkFile(unsigned __int64 *out)
{
    ContribOwner **link = (ContribOwner **)((char *)this - 8);
    __try {
        ContribOwner *owner = *link;
        unsigned index = owner->symIndex;
        BTree<10, tagCOFF_SYM> *tree = g_103e6fe4;
        tagCOFF_SYM **slot;
        {
            AutoReadLock guard((rwlock *volatile &)global_symtab_lock, 0, 0);
            slot = tree->FindCore(index);
        }
        *out = CoffGetSymToken(*slot);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}
