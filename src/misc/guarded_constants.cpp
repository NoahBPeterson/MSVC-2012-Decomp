// build: /EHs-c-
struct tagSYMBOL;
char *getmem(unsigned, unsigned);
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoReadLock {
    rwlock *lock;
    bool held;
public:
    AutoReadLock(rwlock *, char *, int);
    void release() { if (held) lock->Release(); }
};
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    void release() { if (held) lock->Release(); }
};

union tagXMMVALTYPE { unsigned __int64 lanes[2]; };
union tagYMMVALTYPE { unsigned __int64 lanes[4]; };
template<class T> struct VectorEntry {
    VectorEntry *next;
    T value;
    tagSYMBOL *symbol;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<VectorEntry<tagXMMVALTYPE> *, ValidateNoWorkerWrite> g_103e800c;
extern AccessControlled<VectorEntry<tagYMMVALTYPE> *, ValidateNoWorkerWrite> g_103e8014;

// Keep separate releases on success and failure, as in the two original walks.
// @ 0x100f4f00 forced 0,3,1,2,5,6,7,8,9,13,4,10,11,12; frame align pad; conv ??0AutoReadLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
tagSYMBOL *MscIsXmmConst(tagSYMBOL *symbol, tagXMMVALTYPE *value)
{
    AutoReadLock guard(global_symtab_lock, 0, 0);
    for (VectorEntry<tagXMMVALTYPE> *p = g_103e800c.value; p; p = p->next) {
        if (symbol == p->symbol) {
            if (value)
                *value = p->value;
            guard.release();
            return symbol;
        }
    }
    guard.release();
    return 0;
}

// @ 0x101d6060 forced conv ??0AutoReadLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
tagSYMBOL *MscIsYmmConst(tagSYMBOL *symbol, tagYMMVALTYPE *value)
{
    AutoReadLock guard(global_symtab_lock, 0, 0);
    for (VectorEntry<tagYMMVALTYPE> *p = g_103e8014.value; p; p = p->next) {
        if (symbol == p->symbol) {
            if (value)
                *value = p->value;
            guard.release();
            return symbol;
        }
    }
    guard.release();
    return 0;
}

template<class T>
static __forceinline void addVector(VectorEntry<T> *&head, unsigned char *data, tagSYMBOL *symbol)
{
    VectorEntry<T> *entry = (VectorEntry<T> *)getmem(5, sizeof(VectorEntry<T>));
    entry->next = head;
    entry->symbol = symbol;
    entry->value = *(const T *)data;
    head = entry;
}

// @ 0x1014ed60 forced 0,2,3,4,5/1; frame align pad; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
void MscAddVectorConstSsr(unsigned char *data, tagSYMBOL *symbol, int size)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    if (size == 32)
        addVector(g_103e8014.value, data, symbol);
    else
        addVector(g_103e800c.value, data, symbol);
    guard.release();
}
