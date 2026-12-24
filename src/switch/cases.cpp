// Building and measuring the list of cases of a switch.
#include "pool.h"

class Tuple;

struct casenode_st {
    casenode_st *next;      // +0
    casenode_st *prev;      // +4
    __int64 lo;             // +8
    __int64 hi;             // +10
    Tuple *t;               // +18
    int f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44;
};

class Tuple {
public:
    void *vtable;           // +0
    Tuple *next;            // +4
    int opcode;             // +8
    unsigned char kind;     // +c
    unsigned char flags;    // +d
    unsigned char field_e;  // +e
    unsigned char condition;// +f
    int f10, f14, f18, f1c, f20;
    bool counted;           // +24 (of a target label): SwNumCases has seen it
    union {
        struct { int f28, f2c; };
        __int64 value;
    };
    int f30, f34, f38, f3c, f40;
};

struct tagPROBEINFO;

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dcf4;
// The thread's state from offset 8, where this file reaches it through a pointer.
struct ThreadState8 {
    char field_8[0x114fc];
    int field_11504;
};
extern __declspec(thread) ThreadState8 tls_8;
static __forceinline int RangeIsOneCompare()
{
    ThreadState8 *state = &tls_8;
    __assume(state != 0);
    return state->field_11504;
}
static __forceinline __int64 Low(casenode_st *n)
{
    __int64 v = n->lo;
    __assume(n != 0);
    return v;
}
static __forceinline bool Counted(Tuple *label)
{
    bool counted = label->counted;
    __assume(label != 0);
    return counted;
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern unsigned g_10016368;
extern unsigned Switch_Parameters[];

Tuple *__fastcall MakeCaseListNext(Tuple *, Tuple *, long, long, long);
void __fastcall PogoAnnotateCase(long, long, long, long, long, long);
int __fastcall InDPStubProcessing();
unsigned long __fastcall SwMdJumpTableSize(long, unsigned long, unsigned int);
unsigned long __fastcall SwMdLinearSearchSize(casenode_st *, int);

// @ 0x10165830 forced 0,1,2,4,5,14,15,3,6/7,8,9,13,10,11,12
int __fastcall SwNoDefault(casenode_st *node)
{
    if (!tls_dcf4 || FWvmSafe.value)
        return 0;
    Tuple *p = node->t->next;
    if (tls_1073c == 1)
        p = p->next;
    if (!p || p->opcode != 0x58d)
        return 0;
    for (p = (Tuple *)p->f3c; p; p = p->next) {
        if (p->opcode == 0x58e) {
            Tuple *c = (Tuple *)p->f30;
            if (c->kind == 7 && !c->value)
                return 1;
        }
    }
    return 0;
}

// @ 0x10165ad0 forced 0,1,2,3,4,5,8,9,10,11,12,13,14,6,7; order 2 8 < 7
void __fastcall SwNumCases(casenode_st *first, long count, unsigned long *values,
                           unsigned __int64 *range, unsigned long *compares, unsigned int *targets)
{
    casenode_st *p;
    for (p = first; p; p = p->next)
        p->t->counted = false;
    *targets = 0;
    *values = 0;
    *compares = 0;
    *range = Low(first);
    casenode_st *last = 0;
    p = first;
    while (count) {
        --count;
        *values += (unsigned long)p->hi - (unsigned long)p->lo + 1;
        ++*compares;
        if (p->hi != p->lo && !RangeIsOneCompare())
            ++*compares;
        Tuple *t = p->t;
        last = p;
        if (!Counted(t)) {
            ++*targets;
            t->counted = true;
        }
        p = p->next;
    }
    *range = last->hi - *range;
    for (p = first; p; p = p->next)
        p->t->counted = false;
}
