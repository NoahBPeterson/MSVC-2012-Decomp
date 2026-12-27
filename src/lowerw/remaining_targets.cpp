// Lowering of integer constants, the branch opcodes, and the per-function start-up (lowerw.obj).
#include "context.h"
#include "typemap.h"
struct tagSYMBOL;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;                          // bits 0..11: the size, 12..16: the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int GetIndex() const;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e;
    unsigned char condition;
    TupleType type;
    char field_14[0x14];
    __int64 constant;
    char field_30[0xc];
    unsigned char relation;

    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *MakeBlock();
};

// What a managed function has for its callers from native code.
struct NativeEntry {
    tagSYMBOL *thunk;
    tagSYMBOL *data;
    char field_8[0xc];
    signed char kind;
};
static __forceinline bool IsPlain(NativeEntry *entry) { return entry && entry->kind >= 0 && entry->kind <= 5; }
struct tagSYMBOL {
    char field_0[0x54];
    NativeEntry *nativeEntry;
};
struct tagFUNC { tagSYMBOL *symbol; };
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
extern AccessControlled<unsigned short, ValidateNoWorkerWrite> g_103e6fa0;                   // the machine type of the object file
extern TupleType g_103fa10c, g_103fa120, g_103fa128;
extern TypeMap<unsigned long> g_103f99c8;                  // the opcode that loads a constant, by type index
struct LowerState {
    Tuple *block;                           // what the lowerer builds
    Tuple *position;                        // where it inserts
};

void CgMarkInstantiateAndPropagate(tagSYMBOL *, int);
void CiEmitManagedToNativeEntryAddrData(tagSYMBOL *, tagSYMBOL *);
void WvmEHLoInit();
Tuple *WvmMakeInstr(unsigned long, TupleType);
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);

// @ 0x101831a0 forced 0,2,11,12,1,3,4,5,6,7,8,9,10
void WvmLoIntConst(Tuple *t)
{
    TupleType type = t->type;
    if (t->flags & 0x80)
        type = g_103fa120;
    if (((unsigned short)type.bits & 0xfff) == 8 && ((1 << type.BaseType()) & 0x1e)
        && t->constant >= 0 && t->constant < 0x80000000) {
        WvmMakeUnary(0x5f2, g_103fa10c, t);
        WvmMakeInstr(0x647, g_103fa128);
    } else {
        WvmMakeUnary(g_103f99c8[type.GetIndex()], type, t);
    }
}

// @ 0x100f0f80 forced conv ?CiEmitManagedToNativeEntryAddrData@@YIXPAUtagSYMBOL@@0@Z dead=1; order 9 1 < 2
void WvmFuncInit(tagFUNC *func)
{
    if (!MSILLowered.value) {
        ((LowerState &)tlsContext.tls_12434).block = Tuple::MakeBlock();
        ((LowerState &)tlsContext.tls_12434).position = Tuple::MakeBlock();
        Tuple::InsertListAfter(((LowerState &)tlsContext.tls_12434).block, ((LowerState &)tlsContext.tls_12434).position, 0);
    }
    WvmEHLoInit();
    g_103e6fa0.value = 0x8664;
    if (!(tlsContext.module->flags & 1)) {
        NativeEntry *entry = func->symbol->nativeEntry;
        if (!IsPlain(entry) && entry->thunk && !entry->data)
            CiEmitManagedToNativeEntryAddrData(func->symbol, 0);
    }
    if (!(tlsContext.module->flags & 1)) {
        NativeEntry *entry = func->symbol->nativeEntry;
        if (!IsPlain(entry) && entry->thunk)
            CgMarkInstantiateAndPropagate(entry->thunk, 0);
    }
}
