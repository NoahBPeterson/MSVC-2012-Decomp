// build: ltcg /Ob1 /EHs-c-
// RefCounting::GetLifetimeFromPushState from refcounting.obj: the lifetime of the
// operand a push-state tuple pushes, using the funclet's tuple list.

#include "pool.h"
#include <map>

class Tuple;

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // +0x08
    char field_9[11];
    int lifetime;                   // +0x14
};

struct tagSYMBOL {
    char field_0[0x34];
    unsigned char field_34;         // +0x34
    char field_35[0x1b];
    unsigned field_50;              // +0x50
};

struct RefLifetimeInfo {
    Tuple *operand;                 // +0x00
    bool field_4;                   // +0x04
    bool merged;                    // +0x05
    char field_6[0xe];
    struct PushState *states;       // +0x14
    bool notMerged;                 // +0x18
    char field_19[3];
    int field_1c;
    void *sources;
};

typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                   // +0x00
    Tuple *next;                    // +0x04
    int opcode;                     // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d
    unsigned char field_e;          // +0x0e
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;                   // +0x14
    Tuple *prev;                    // +0x18
    void *block;                    // +0x1c
    unsigned short line;            // +0x20
    unsigned short field_22;        // +0x22
    union { int field_24; tagSYM *sym; };            // +0x24
    int field_28;                   // +0x28
    int field_2c;                   // +0x2c
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;                   // +0x38
    union { int field_3c; void *clause; };           // +0x3c

    static tagSYMBOL *GetCallFeSym(Tuple *t);
};

struct Clause {
    void *handler;                  // +0x00
    struct Funclet {
        char field_0[0x34];
        struct { char field_0[8]; struct { struct { char field_0[0x1c]; Tuple *marker; } *first; } *graph; } *function; // +0x34
    } *funclet;                     // +0x04
    char field_8[8];
    void *tryInfo;
};


// Its body stands in ehexcept/states.cpp. It is here because the linked caller knows that it leaves edx alone.
__declspec(noinline) Tuple *EhFuncletTuples(Tuple *t)
{
    Clause *clause = (Clause *)t->clause;
    return clause->funclet->function->graph->first->marker;
}

class RefCounting {
private:
    int GetLifetimeFromPushState(Tuple *);
protected:
    LifetimeMap lifetimes;
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline bool HasLifetime(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xe;
    __assume(mask <= 0xe);
    return mask && t->sym->kind != 2 && t->sym->lifetime;
}

static __forceinline int LifetimeOf(Tuple *t)
{
    signed char kind = (signed char)t->kind;
    unsigned mask = (1u << kind) & 0xe;
    __assume(mask <= 0xe);
    return mask ? t->sym->lifetime : 0;
}

// @ 0x10191380 forced 0,8,9,1,4,5,6,7,2,10,11,12,15,16,17,18,19,20,21,22,23,3,25,29,30,33,35,36,41,34,31,32~,26,37,38,39,40,28,42,43,44,45,46,47,13,14,24,48,49,27; cse L4#3 off; cse L30#13 off; speed off; counts entry=1000 bi@73.0=0:0:0 fill; cjoin pass this; corder pass < tv449 < info
int RefCounting::GetLifetimeFromPushState(Tuple *t)
{
    Clause *clause = (Clause *)t->clause;
    Tuple *instr = (Tuple *)clause->handler;
    if (clause->funclet && clause->funclet->function)
        instr = EhFuncletTuples(t);
    for (Tuple *first = instr; first; first = first->next) {
        if (!(first->flags & 1))
            continue;
        for (Tuple *op = first->src; op; op = op->next) {
            if (!HasLifetime(op))
                continue;
            RefLifetimeInfo *info = lifetimes[static_cast<const int &>(LifetimeOf(op))];
            // The handler may use no other lifetime, and may make one call to the release helper.
            bool released = false;
            for (; instr; instr = instr->next) {
                if (!(instr->flags & 1))
                    continue;
                if (instr->kind == 0xe) {
                    tagSYMBOL *callee = Tuple::GetCallFeSym(instr);
                    if (!callee || callee->field_34 != 4 || (callee->field_50 & 0x7f) != 6 || released) {
                        info->field_4 = true;
                        return 0;
                    }
                    released = true;
                }
                int pass = 0;
                Tuple *leaf = instr->dst;
                for (;;) {
                    for (; leaf; leaf = leaf->next) {
                        if (HasLifetime(leaf) && LifetimeOf(leaf) != LifetimeOf(op)) {
                            info->field_4 = true;
                            return 0;
                        }
                    }
                    if (pass++)
                        break;
                    leaf = instr->src;
                    if (!leaf)
                        break;
                }
            }
            return LifetimeOf(op);
        }
    }
    return 0;
}
