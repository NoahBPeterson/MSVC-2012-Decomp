// build: /EHs-c-
#include "real_constant.h"
#include <string.h>
struct tagSYM;
struct tagSYMBOL;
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
    ~AutoReadLock() { if (held) lock->Release(); }
};
struct FloatEntry {
    FloatEntry *next;
    s_realt value;
    int size;
    tagSYMBOL *symbol;
    long offset;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<FloatEntry *, ValidateNoWorkerWrite> g_103e8008;
enum TyBaseType { FloatType = 5 };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    unsigned bits;
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    TupleType(TyBaseType type, unsigned short size) { Init(type, size, DefaultAlign); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
tagSYM *SSGetBESym(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// @ 0x100f51a0 forced 0,4,5,1,2,3,6,8,9,10,11,7; conv ??0AutoReadLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
tagSYM *MscFindFloatConst(s_realt *value, int size)
{
    tagSYM *result = 0;
    AutoReadLock guard(global_symtab_lock, 0, 0);
    for (FloatEntry *entry = g_103e8008.value; entry; entry = entry->next) {
        if (size == entry->size && !memcmp(value, &entry->value, sizeof(double))) {
            tagSYM *sym = SSGetBESym(entry->symbol);
            if (!sym)
                sym = SymMakeUserVar(entry->symbol);
            result = SymMakeEquiv(sym, TupleType(FloatType, (unsigned short)entry->size),
                                  entry->size, entry->offset);
            break;
        }
    }
    return result;
}
