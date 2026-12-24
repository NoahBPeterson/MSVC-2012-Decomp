// fgopt.obj: the minimal flow graph build; inline.obj: the inliner's size test.
// The compiler-internal records are known only from the code that reads them, so their member names are inferred;
// the public function names and their mangled types are exactly those of c2.dll 17.00.61030.
#include "tuple.h"

struct tagFUNC;
struct tagFGDAGGRAPH;
struct tagDAGNODE;
struct tagSYMBOL;
struct tagFLOWGRAPH;
struct tagBLOCK;

// A node of the fg DAG (offsets read off the code here and of FgDagUseTailNode/FgDagRemoveFromReadyList).
struct tagDAGNODE {
    char pad_0[4];
    tagDAGNODE *field_4;        // 0x04
    char pad_8[8];
    tagDAGNODE *next;          // 0x10
    tagDAGNODE *prev;          // 0x14
    Tuple *link18;             // 0x18
    Tuple *atom;               // 0x1c
};

struct tagFGDAGGRAPH {
    char pad_0[4];
    tagDAGNODE *field_4;       // 0x04
    tagDAGNODE *ready;         // 0x08
    char pad_c[0x2c];
    Tuple *field_38;           // 0x38
    unsigned char field_3c;    // 0x3c
};

struct tagFUNC {
    tagSYMBOL *symbol;         // 0x00
    int field_4;               // 0x04
    tagFLOWGRAPH *graph;       // 0x08
    char pad_c[0x48 - 0xc];
    int field_48;              // 0x48
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;            // 0xe4
};

// The tuple a symbol points at from +0x37 (packed: it sits unaligned).
#pragma pack(push, 1)
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;     // 0x08
    char pad_9[3];
    struct SymInfo *field_c;   // 0x0c
    char pad_10[8];
    Tuple *field_18;           // 0x18
    char pad_1c[0x37 - 0x1c];
    Tuple *field_37;           // 0x37
};
#pragma pack(pop)

struct SymInfo {
    char pad_0[0x10];
    int field_10;              // 0x10
};

// A record of the branch list hung off that tuple: next at +4, the branch tuple at +0x10.
struct BranchRecord {
    char pad_0[4];
    BranchRecord *next;        // 0x04
    char pad_8[8];
    Tuple *branch;             // 0x10
};

struct LabelTuple {
    char pad_0[0x30];
    BranchRecord *records;     // 0x30
};

extern int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

// ---------------------------------------------------------------------------------------------------------------
// FgBuildFlowGraphMinimal (fg.obj): building the minimal flow graph of a function.
// ---------------------------------------------------------------------------------------------------------------
#include <stdlib.h>
#include <string.h>

struct tagFLOWGRAPH {
    tagBLOCK *first;           // 0x00
    tagBLOCK *last;            // 0x04
    tagBLOCK *field_8;         // 0x08
    tagBLOCK *field_c;         // 0x0c
    int field_10;              // 0x10: pool number of the block pool
    int field_14;              // 0x14: size of one block
    int field_18;              // 0x18
    tagBLOCK *freeBlocks;      // 0x1c
    tagBLOCK *field_20;        // 0x20
};

struct tagBLOCK {
    tagBLOCK *next;            // 0x00 (the free-list link while it is free)
    tagBLOCK *field_4;         // 0x04
    char pad_8[0x1c - 8];
    Tuple *marker;             // 0x1c
    Tuple *last;               // 0x20
    char pad_24[0xb8 - 0x24];
    int number;                // 0xb8
    char pad_bc[0xbe - 0xbc];
    unsigned short field_be;   // 0xbe
    unsigned short field_c0;   // 0xc0
};

// A symbol: only what this file reads. The pointer at 0xb2 sits unaligned.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0xb2];
    struct SymbolAux *field_b2; // 0xb2
};
#pragma pack(pop)

struct SymbolAux {
    char pad_0[0x34];
    int field_34;              // 0x34
};

// The compiler's thread block: only the allocator state this function touches, named by its offset.
struct pool {
    pool *next;                // 0x00
    unsigned size;             // 0x04
};

struct pool_header {
    pool *first;               // 0x00
    unsigned field_4;          // 0x04
    unsigned field_8;          // 0x08
    unsigned field_c;          // 0x0c
    unsigned field_10;         // 0x10
};

struct TlsState {
    char pad_0[0x30];
    pool_header poolA;         // 0x30
    pool_header poolB;         // 0x44
    char pad_58[0x458 - 0x58];
    unsigned field_458;        // 0x458
    unsigned field_45c;        // 0x45c
    char pad_460[0x514 - 0x460];
    unsigned field_514;        // 0x514
    unsigned field_518;        // 0x518
    char pad_51c[0x5d0 - 0x51c];
    unsigned field_5d0;        // 0x5d0
    unsigned field_5d4;        // 0x5d4
    char pad_5d8[0xdc48 - 0x5d8];
    int field_dc48;            // 0xdc48
    int field_dc4c;            // 0xdc4c
    int field_dc50;            // 0xdc50
    char pad_dc54[0xdd30 - 0xdc54];
    int field_dd30;            // 0xdd30
    char pad_dd34[0x1073c - 0xdd34];
    int field_1073c;           // 0x1073c
};

extern __declspec(thread) TlsState tls_0;
extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *head, void *entry);
extern char g_103f9978[];      // MEMALLO::FreedPools

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall FreePoolList(pool *first, pool *last);
void __fastcall FgBuildNullFlowGraph(tagFUNC *func, Tuple *first, Tuple *last, int flag);
void __fastcall FgBuildBasicBlocks(tagFUNC *func);
void __fastcall FgAddAllArcs(tagFUNC *func);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *func);

// ---------------------------------------------------------------------------------------------------------------
// InlineeIsTooBig (inline.obj): whether the inliner's cost estimate for one inlinee passes its volume.
// ---------------------------------------------------------------------------------------------------------------
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> InliningVolume;
extern __declspec(thread) tagFUNC *tls_dccc;
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int c, unsigned int d, unsigned char e);

// The kind bitmask test, kept as a mask in a local so that the compiler keeps the `and`.
static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Whether the function carries one of the flags that make the inliner use the profile's cost.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline int HasSpecialFlags(tagFUNC *func)
{
    if (func->flags & 0x200000)
        return 1;
    _ReadWriteBarrier();
    if (func->flags & 0x800000) {
        _ReadWriteBarrier();
        return 1;
    }
    return 0;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    tagSYM *sym = *(tagSYM *volatile *)&t->sym;
    return sym;
}

static __forceinline Tuple *DefOf(Tuple *t)
{
    Tuple *def = *(Tuple *volatile *)&t->sym->field_18;
    return def;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The first of these tuples that is a variable set by one of the two constant loads.
static __forceinline int IsConstArgument(Tuple *t)
{
    tagSYM *sym;
    if (KindMask(t->kind) && *(Tuple *volatile *)&(sym = t->sym)->field_18) {
        unsigned op = (*(Tuple *volatile *)&sym->field_18)->opcode;
        if (op == 0x50d || op == 0x524)
            return 1;
    }
    return 0;
}

static __forceinline Tuple *FindFrom(Tuple *t, Tuple *target)
{
    for (; t; t = t->next)
        if (t == target)
            break;
    return t;
}

// @ 0x101980b0 forced 0,5,1,2,3,4,6,7,8,9,13,14,15,16,17,18,19,57,58,59,61,62,23,24,25,26,27,28,29,31,32,33,34,38,39,41,42,43,44,55,56,20,22,60,40,10,11,12,45,46,53,21,47,48,49,50,51,52,30,54/35,36,37; speed off; reg _regCount$1 ebx; reg _volume$1 esi; reg _t$1 ebx; reg _extra$1 edi; reg _x$1 edi; reg _v$1 edi; reg _u$1 edx; prio _volume$1 first; prio _cost$1 31; reg _z$1 ecx; reg _type$1 edi; reg _x$1#2 eax; reg _z$1#2 eax; reg _acc$1#1 ebx; reg _acc$1#2 edx; reg _cost$1#1 ebx; reg _cost$1#2 ecx; reg _sym$1 eax; reg _func$1 eax; corder _acc$1 < _cost$1; reg t644 ecx
int __fastcall InlineeIsTooBig(tagFUNC *func, Tuple *t1, Tuple *t2)
{
    int regCount = 0;
    Tuple *src = t1->src;
    for (Tuple *s = src->next; s; s = s->next) {
        if (KindMask(s->kind) && s->sym->field_18 != 0)
            ++regCount;
    }
    int volume = InliningVolume.value;
    int cost = (regCount + 2) * volume;
    if (tls_dd08)
        cost += volume;
    int extra;
    tagFUNC *cur = tls_dccc;
    if (HasSpecialFlags(cur) && (cur->flags & 0x20)) {
        cost += 2 * volume;
        extra = 1;
    } else {
        extra = 0;
    }

    int acc = 0;
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        switch (t->kind) {
        case 0xc:
            ++acc;
            if (t->opcode == 0x53d) {
                Tuple *x = t->src;
                Tuple *y;
                tagSYM *sym;
                if (x->kind == 2 && SymOf(x)->field_8 == 5 && KindOf(x->next) == 7
                    && (y = t->next)->opcode == 0x546 && (sym = SymOf(x))->field_c->field_10 == 0) {
                    Tuple *u = src->next;
                    if (func->field_4)
                        u = u->next;
                    Tuple *v = t2->parameters;
                    while (u) {
                        while (u && !IsConstArgument(u))
                            u = u->next;
                        if (!u || v->sym == sym)
                            break;
                        u = u->next;
                        v = v->next;
                    }
                    if (u && v && v->sym == sym) {
                        Tuple *z = DefOf(u)->src;
                        if (z->kind == 7) {
                            const TupleType *type = &t->type;
                            if (TupleType::EquivType(z->type, *type)) {
                                int isInt = (type->bits & 0x1f000) == 0x1000;
                                __int64 b = *(__int64 *)&x->next->field_28;
                                unsigned char cond = y->condition;
                                if (GoptIntCmpEval(*(__int64 *)&z->field_28, b, isInt,
                                                   *(unsigned short *)&type->bits & 0xfff, (unsigned char)(cond & 0x1f))) {
                                    Tuple *q = FindFrom(y, y->src->sym->field_37);
                                    if (q)
                                        t = q;
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 0xe:
            if (extra) {
                extra = 0;
                cost -= 2 * volume;
            }
            acc += 2;
            break;
        case 0x12:
            acc += 2;
            break;
        }
        if (acc > cost)
            return 1;
    }
    return 0;
}
