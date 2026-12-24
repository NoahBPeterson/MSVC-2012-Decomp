// Functions of mod.obj, coffemit.obj and misc.obj (batch 159).
#include "mod.h"

// ---- mod.obj ----

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void *);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void *);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void *);
extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

// A reader/writer lock: a bare SRW lock, the count of the readers (negative
// while a writer holds it) and the thread that holds it for writing.
class rwlock {
    void *lock;                 // 0x0
    long count;                 // 0x4
    unsigned long owner;        // 0x8
public:
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread)
            count--;
        else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
    }
    void Release();
    __forceinline void ReleaseInline()
    {
        if (count > 0) {
            _InterlockedDecrement(&count);
            ReleaseSRWLockShared(&lock);
        } else if (++count == 0) {
            owner = 0;
            ReleaseSRWLockExclusive(&lock);
        }
    }
};
extern rwlock *SsrMapLock;

// An entry of a module's SSR map: the L1 key with the bit that says whether
// the L2 key has been resolved into a symbol, and the L2 key or the symbol.
struct tagSSRMAP {
    tagSSRMAP *next;                    // 0x0
    unsigned long l1Key : 31;            // 0x4
    unsigned long resolved : 1;          // 0x4
    union { unsigned long l2Key; tagSYMBOL *symbol; }; // 0x8
    __forceinline unsigned long GetL2Key() const;
};

__forceinline unsigned long tagSSRMAP::GetL2Key() const
{
    rwlock *lock = SsrMapLock;
    lock->AcquireShared();
    unsigned long key;
    if (resolved) {
        key = symbol->key;
        lock->Release();
    } else {
        key = l2Key;
        lock->ReleaseInline();
    }
    return key;
}

static __forceinline tagSSRMAP **SsrMapOf(tagMOD *module)
{
    __assume(module != 0);
    return module->ssrMap;
}

// The thread state at offset 8: 0x440 is the free list of SSR map entries.
struct ThreadState {
    char field_0[0x440];
    tagSSRMAP *freeSsrMap;      // 0x440
};
extern __declspec(thread) char tls_8[];

struct tagL2SYMTAB {
    tagSYMBOL *buckets[0x4000];
};
extern tagL2SYMTAB L2Symtab;

// @ 0x10118420 forced 0,1,2,5,6,8,9,12,13,14,15,16,17,20,21,18,22,23,19/3,4,7,10,11; frame align pad; reg offset ecx; reg module edx
void __fastcall ModDeleteSsrInL2Symtab(tagSYMBOL *sym)
{
    if (g_103e81b4) {
        // A byte offset: the shifted index is kept and both reads of the table use it unscaled.
        unsigned offset = (sym->field_10[1] & 0x3ff) * sizeof(tagSSRMAP *);
        tagMOD *module = sym->module;
        tagSSRMAP **prev = (tagSSRMAP **)((char *)module->ssrMap + offset);
        _ReadWriteBarrier();    // the table's address is read again
        tagSSRMAP *entry = *(tagSSRMAP **)((char *)SsrMapOf(module) + offset);
        while (entry) {
            if (entry->GetL2Key() == sym->key) {
                *prev = entry->next;
                ThreadState *state = (ThreadState *)tls_8;
                __assume(state != 0);
                entry->next = state->freeSsrMap;
                state->freeSsrMap = entry;
                break;
            }
            prev = &entry->next;
            entry = entry->next;
        }
    }
    tagSYMBOL **link = &L2Symtab.buckets[(sym->key ^ (sym->key >> 16)) & 0x3fff];
    for (tagSYMBOL *p = *link; p; link = &p->nextL2, p = *link) {
        if (p == sym) {
            *link = sym->nextL2;
            break;
        }
    }
}

// ---- coffemit.obj ----

struct tagCOFF_PHYSSECT;
struct tagCOFF_VIRTSECT;

char *__fastcall getmem(unsigned pool, unsigned size);

// A B+ tree: nodes are arrays of `size` slots after a base index; a node of
// height 1 holds the items, a higher node the children.
template<int Pool, class T> class BTree {
    void *root;                     // 0x0
    unsigned count;                 // 0x4
    unsigned shift;                 // 0x8: bits below the current level
    unsigned height;                // 0xc
    unsigned nodeSize;              // 0x10
    unsigned leafSize;              // 0x14
    unsigned nodeBits;              // 0x18
    unsigned leafBits;              // 0x1c
public:
    unsigned limit;                 // 0x20
private:
    void Add(unsigned index, T *item);
};

// @ 0x10121510 forced 0,2,3,5,11,12,17,18,20,21,23,24,10,25,19,22,4,13,15,16,6,8,9,14,7/1
template<int Pool, class T>
void BTree<Pool, T>::Add(unsigned index, T *item)
{
    if (index >= count)
        count = index + 1;
    unsigned h = height;
    unsigned s = shift;
    T **node = (T **)root;
    unsigned size = h > 1 ? nodeSize : leafSize;
    for (;;) {
        unsigned i = (index - (unsigned)node[0]) >> s;
        if (i >= size) {
            T **parent = (T **)getmem(Pool, nodeSize * 4 + 4);
            parent[0] = node[0];
            parent[1] = (T *)node;
            shift += h > 1 ? nodeBits : leafBits;
            ++height;
            s = shift;
            h = height;
            root = parent;
            node = parent;
            size = nodeSize;
            continue;
        }
        if (h <= 1) {
            node[i + 1] = item;
            limit++;
            return;
        } else {
            T **slot = &node[i + 1];
            T **child = (T **)*slot;
            if (!child) {
                T **fresh = (T **)getmem(Pool, (h > 2 ? nodeSize : leafSize) * 4 + 4);
                fresh[0] = (T *)((unsigned)node[0] + (i << s));
                *slot = (T *)fresh;
                node = fresh;
            } else
                node = child;
            --h;
            size = h > 1 ? nodeSize : leafSize;
            s -= h > 1 ? nodeBits : leafBits;
        }
    }
}

template void BTree<10, tagCOFF_PHYSSECT>::Add(unsigned, tagCOFF_PHYSSECT *);
template void BTree<10, tagCOFF_VIRTSECT>::Add(unsigned, tagCOFF_VIRTSECT *);

// ---- misc.obj ----

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
class Tuple;
typedef void (__fastcall *InsCB)(Tuple *, Tuple *);

struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;            // 0x18: the list of tuples that define the symbol
};

struct tagFUNC {
    char field_0[0x48];
    int lineBase;               // 0x48
};

class Tuple {
public:
    void *vtable;               // 0x0
    Tuple *next;                // 0x4
    int opcode;                 // 0x8
    unsigned char kind;         // 0xc
    unsigned char flags;        // 0xd
    unsigned char field_e;      // 0xe
    union {
        struct {
            unsigned char condition : 5;
            unsigned char field_f_5 : 1;
            unsigned char field_f_6 : 2;
        };
        unsigned char branchFlags;                      // 0xf: 0x20 is field_f_5
    };
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    union { void *block; unsigned operandFlags; };      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union { int field_24; tagSYM *sym; };               // 0x24
    union { int field_28; tagSYM *reg; };               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    char field_38[5];           // 0x38
    unsigned char field_3d;     // 0x3d
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall MakeTmpQuestion(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *cond,
                                             unsigned char flag, InsCB fill, Tuple *arg);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, InsCB insert, Tuple *c);
    static Tuple *__fastcall MakeReturn(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, InsCB insert, Tuple *c);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static int __fastcall ReadsVolatile(Tuple *t);
    static Tuple *__fastcall Volatilize(Tuple *t, int);
};

struct QuestionInfo {
    char field_0[0x14];
    Tuple *field_14;            // 0x14
    Tuple *field_18;            // 0x18
    Tuple *field_1c;            // 0x1c
    Tuple *field_20;            // 0x20
    Tuple *field_24;            // 0x24
    unsigned char field_28;     // 0x28
    char field_29[3];
    char field_2c[8];
};

extern const unsigned char TupCCInverse[];
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

int __fastcall MscIsQuestionable(TupleType type, Tuple *a, Tuple *b, Tuple *c, unsigned char d, int e, bool f);
void __fastcall MscQuestionRemoveBranch(QuestionInfo &info);
Tuple *__fastcall FindTreeRoot(Tuple *t);
Tuple *__fastcall OptExpr(Tuple *t);

// The source line of the tuple being worked on.
static __forceinline void SetLine(Tuple *t, tagFUNC *func)
{
    unsigned short first = t->line;
    __assume(t != 0);
    tls_dcbc = first;
    unsigned short number = t->line;
    __assume(t != 0);
    if (number)
        tls_dcb0 = number + func->lineBase;
}

// @ 0x101815b0 forced 0,2,3,4,6,7,8,11,15,16,13,17,18,10,9,12,19,14/1,5; counts entry=1000 fill; speed off; conv ?MakeTmpQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@11EP6IX11@Z1@Z dead=0; conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2; reg number ecx; reg t473 ecx; reg t465 edx; reg t472 edx; reg t471 eax
Tuple *__fastcall BuildQuestion(tagFUNC *func, QuestionInfo &info, int flag)
{
    Tuple *branch = *(Tuple **)info.field_0;
    Tuple *x = info.field_1c;
    Tuple *a = info.field_20;
    Tuple *b = info.field_24;
    unsigned char cc = info.field_28;

    if (!TupleType::EquivType(a->type, b->type))
        Tuple::ChangeLeafType(b, a->type);
    SetLine(branch, func);
    if (!TupleType::EquivType(a->type, b->type))
        Tuple::ChangeLeafType(b, a->type);
    SetLine(branch, func);

    // The byte is masked by hand: with the bit-field the argument is extended (movzx) before the push.
    tagSYM *sym = branch->src->next->sym;
    if (!MscIsQuestionable(a->type, sym->field_18, a, b, TupCCInverse[cc], flag, (branch->branchFlags & 0x20) != 0))
        return branch;
    Tuple *copy = Tuple::Copy(b, MEMPOOL_DEFAULT);
    copy->operandFlags &= 0xffffdfff;
    Tuple *cond = branch->src->next;
    Tuple *q = Tuple::MakeTmpQuestion(0x546, a->type, cond, a, copy, cc, Tuple::InsertBefore, branch);
    q->field_3d = branch->field_f_5;
    if (x) {
        Tuple *y = Tuple::MakeUnary(0x510, a->type, x, q->dst, Tuple::InsertAfter, q);
        if (Tuple::ReadsVolatile(x))
            Tuple::Volatilize(y, 0);
    } else {
        Tuple::MakeReturn(0x528, a->type, 0, q->dst, Tuple::InsertAfter, q);
    }
    MscQuestionRemoveBranch(info);
    if (flag && q->prev == q->src->sym->field_18)
        return OptExpr(FindTreeRoot(q));
    return q;
}
