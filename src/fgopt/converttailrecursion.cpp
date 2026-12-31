// build: ltcg
// fgopt.obj: a function's call of itself in tail position becomes a jump to its entry. Built at link time: the
// original knows that get_kind leaves ecx alone, and which arguments Remove and PogoFgHandleTRE do not read.
#include "tuple.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#pragma pack(push, 1)
struct tagBLOCK;
struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
struct tagPAS;
struct tagARC;
struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagCORSIG;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;



struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char pad_4[8];
    tagARC *arc;                   // 0x0c
    char pad_10[0x1c - 0x10];
    Tuple *first;                  // 0x1c
    Tuple *last;                   // 0x20
};

struct tagARC {
    char pad_0[0x0c];
    tagBLOCK *target;              // 0x0c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;               // 0x00
    tagBLOCK *last;                // 0x04
};

struct tagFUNC {
    tagSYMBOL *field_0;           // 0x00
    char pad_4[4];
    tagFLOWGRAPH *graph;          // 0x08
    int field_c;                  // 0x0c
    char pad_10[0x38];
    int field_48;                 // 0x48
    char pad_4c[0x98];
    unsigned field_e4;            // 0xe4
};

struct tagSYM {
    char pad_0[9];
    unsigned char field_9;        // 0x09
    char pad_a;                   // 0x0a
    unsigned char field_b;        // 0x0b
    void *field_c;                // 0x0c
    char pad_10[0x18 - 0x10];
    Tuple *def;                   // 0x18
    char pad_1c[4];
    int field_20;                 // 0x20
    int field_24;                 // 0x24
};

// The two levels a symbol's field_c leads to, read by the struct-temporary promotion.
struct SymAux {
    char pad_4[4];
    void *field_4;                 // 0x04
};
struct SymAux2 {
    char pad_20[0x20];
    unsigned field_20;             // 0x20
    char pad_24[0x55 - 0x24];
    tagCORSIG *field_55;           // 0x55
};

// The memory locations a PAS covers.
struct tagPASEntry {
    char pad_0[8];
    unsigned char kind;            // 0x08
    char pad_9[0x38 - 9];
    tagPAS *field_38;              // 0x38
};
struct tagPAS {
    tagPAS *next;                  // 0x00
    tagPASEntry *entry;            // 0x04
};

#pragma pack(pop)

tagPAS *ItfGetPas(unsigned op);
int PogoFgAllowTRE(Tuple *t);
void ReplaceTailCall(tagBLOCK *b, Tuple *t);
tagSYMBOL *newlabel();
Tuple *FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *block);
tagARC *FgAddArc(tagFUNC *f, tagBLOCK *a, tagBLOCK *b);
void GrDeleteEdge(tagGRAPH *g, tagGRAPHEDGE *e);
void WvmPromoteStructTemp(Tuple *t, tagCORSIG *sig);
extern TupleType g_103e7358;

// A stand-in: what counts is that it writes no memory.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.BaseType() == b.BaseType() && a.Size() == b.Size();
}

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// A stand-in: what counts is that the branch is not read.
__declspec(noinline) void PogoFgHandleTRE(tagBLOCK *b, Tuple *t, Tuple *)
{
    ReplaceTailCall(b, t);
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline unsigned char KindOf(tagPASEntry *entry)
{
    unsigned char kind = entry->kind;
    __assume(entry != 0);
    return kind;
}

static __forceinline bool IsStruct(const TupleType &type)
{
    unsigned base = type.BaseType();
    return base == 6 || base == 7;
}

// Whether the value is a symbol that one tuple defines.
static __forceinline int IsSymbol(Tuple *t)
{
    int bit = (1 << t->kind) & 6;
    __assume(t != 0);
    return bit;
}

static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    Tuple *def = sym->def;
    __assume(sym != 0);
    return def;
}

static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    unsigned short intrinsic = t->field_48;
    __assume(t != 0);
    return intrinsic;
}

// Whether the value is a symbol that one tuple defines, and that one a call of the given intrinsic.
static __forceinline bool IsDefinedByIntrinsic(Tuple *t, unsigned short intrinsic)
{
    if (!IsSymbol(t))
        return false;
    tagSYM *sym = t->sym;
    if (!sym->def)
        return false;
    _ReadWriteBarrier();
    Tuple *def = sym->def;
    if (KindOf(def) != 0x12)
        return false;
    _ReadWriteBarrier();
    if (IntrinsicOf(t->sym->def) != intrinsic)
        return false;
    return true;
}

// @ 0x10189530 forced 0,1,2,3,5,6,7,12,13,14,16,15,17,18,19,20,30,31,21,25,26,27,28,29,22,24,32,33,35,36,37,38,39,40,41,42,54,55,56,57,58,59,62,63,64,8,9,23,61/4,10,11,34,43,44,45,46,47,48,49,50,51,52,53,60; reg _param$2 edi; reg _argument$1#1 ecx; reg t1008 ecx; reg t995 eax; reg _succ$1 edi; prio _succ$1 first; reg t1005 eax
unsigned char FgConvertTailRecursionToLoop(tagFUNC *f, tagBLOCK *b, Tuple *call)
{
    Tuple *entryTuple = Tuple::FindNext(f->graph->first->first, 0x17);
    Tuple *param = entryTuple->parameters;
    Tuple *argument = call->src->next;
    Tuple *arg;

    // The call's arguments against the function's parameters.
    for (arg = argument; arg; arg = arg->next) {
        if (!param || KindOf(arg) == 0xb)
            break;
        if (FWvmSafe.value && (param->sym->field_9 & 1))
            return 0;
        if (!(arg->field_1c & 0x80)) {
            if (IsStruct(arg->type)) {
                Tuple *value = arg->sym->def->src;
                if (IsSymbol(value)) {
                    tagSYM *sym = value->sym;
                    if (sym->def) {
                        _ReadWriteBarrier();
                        Tuple *q = sym->def;
                        if (KindOf(q) == 0x12 && IntrinsicOf(q) == 0xdf)
                            break;
                    }
                }
            }
            param = param->next;
        }
    }
    if (param)
        return 0;

    // Every remaining argument must be a set of locations, and none of them may be a parameter or a frame slot.
    if (arg) {
        if (KindOf(arg) != 0xb)
            return 0;
        do {
            if (arg->kind == 0xb) {
                tagPAS *pas = ItfGetPas(arg->field_24);
                tagPAS *outer = 0;
                while (pas) {
                    tagPASEntry *entry = pas->entry;
                    if (entry->kind == 0xc) {
                        outer = pas;
                        pas = entry->field_38;
                        if (!pas) {
                            pas = outer->next;
                            continue;
                        }
                        entry = pas->entry;
                    }
                    unsigned char kind = KindOf(entry);
                    if (kind == 4 || kind == 5)
                        return 0;
                    pas = pas->next;
                    if (!pas && outer) {
                        pas = outer->next;
                        outer = 0;
                    }
                }
            }
            arg = arg->next;
        } while (arg);
    }

    if (tlsContext.profileMode && !PogoFgAllowTRE(call))
        return 0;
    tlsContext.line = call->line;
    _ReadWriteBarrier();
    if (call->line)
        tlsContext.sourceLine = call->line + f->field_48;

    param = entryTuple->parameters;
    for (; argument; argument = argument->next) {
        if (argument->kind == 0xb)
            break;
        if (argument->field_1c & 0x80)
            continue;
        Tuple *def = argument->sym->def;
        TupleType type = param->type;
        Tuple *tmp = Tuple::MakeTmpVar(type);
        tmp->sym->field_b |= 4;
        if (IsStruct(type)) {
            Tuple *size = Tuple::MakeIntConst(g_103e7358, param->type.Size());
            size->field_1c |= 0x40;
            if (tlsContext.managed) {
                tagSYM *sym = param->sym;
                if (((SymAux2 *)((SymAux *)sym->field_c)->field_4)->field_20 & 0x2000000) {
                    _ReadWriteBarrier();
                    WvmPromoteStructTemp(tmp, ((SymAux2 *)((SymAux *)sym->field_c)->field_4)->field_55);
                }
            }
            Tuple *value;
            if (tlsContext.managed && (value = def->src, IsDefinedByIntrinsic(value, 0x21b))) {
                _ReadWriteBarrier();
                Tuple *q = value->sym->def;
                Tuple *address = Tuple::MakeTmpUnary(0x50d, g_103e7358, Tuple::MakeDataAddr(0x4fc, tmp->sym),
                                                     Tuple::InsertBefore, q);
                Tuple::InsertBeforeSrc(q, q->src, address->dst);
                q->field_48 = 0x21c;
                Tuple::RemoveDst(q, q->dst);
            } else {
                Tuple *u = Tuple::MakeMbUnary(0x525, type, tmp, def->src, size, Tuple::InsertBefore, def);
                Tuple::SetSymbolTagAcrossAssignsInBlock(u, param->sym);
            }
            Tuple::MakeMbUnary(0x525, type, param, tmp, size, Tuple::InsertBefore, call);
            Tuple::Free(size);
        } else {
            unsigned long opcode = TupleType::EquivType(type, argument->type) ? 0x510 : 0x514;
            Tuple *u = Tuple::MakeUnary(opcode, type, tmp, def->src, Tuple::InsertBefore, def);
            Tuple::SetSymbolTagAcrossAssignsInBlock(u, param->sym);
            Tuple::MakeUnary(0x510, type, param, tmp, Tuple::InsertBefore, call);
        }
        Tuple::Remove(def, 0);
        param = param->next;
    }

    // The call becomes a jump back to the entry: drop its edge, make the label and the branch.
    GrDeleteEdge((tagGRAPH *)f->graph, (tagGRAPHEDGE *)b->arc);
    tagBLOCK *entry = f->graph->first;
    tagBLOCK *succ = entry->arc->target;
    Tuple *label = succ->first->next;
    if (label->kind != 0x1a)
        label = FgMakeLabelInBlock(newlabel(), succ);
    Tuple *branch = Tuple::MakeBranch(0x547, 0, label, 0, 0, 0, 0);
    if (tlsContext.profileMode)
        PogoFgHandleTRE(entry->next, call, branch);
    for (;;) {
        Tuple *next = call->next;
        if (next->get_kind() != 0x16)
            break;
        Tuple::MoveBefore(call, next);
    }
    Tuple::Replace(call, branch);
    FgAddArc(f, b, (tagBLOCK *)label->field_28);
    return 1;
}
