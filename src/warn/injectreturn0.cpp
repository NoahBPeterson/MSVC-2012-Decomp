// build: ltcg
#include "accessors.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Warning passes (warn.obj): give a function whose end can be reached without a return value a "return 0".
struct tagSYM;
struct tagBV;
class TupleType {
public:
    unsigned bits;                                      // 0x00: size in bits 0..11, base type in 12..16
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    struct tagBLOCK *block;                             // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;

    static Tuple *FindPrev(Tuple *t, unsigned char kind);
    static Tuple *FindPrevInstrBB(Tuple *t);
    static Tuple *MakeLabel(struct tagSYMBOL *label);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeBranch(unsigned long op, unsigned char cond, Tuple *target, Tuple *a, Tuple *b,
        void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeReturn(unsigned long op, TupleType type, Tuple *a, Tuple *value,
        void (*insert)(Tuple *, Tuple *), Tuple *where);
    static void ReplaceBranchTarget(Tuple *branch, Tuple *target, int);
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned bits;                                      // 0x3b: the kind of symbol in bits 0..4
    char field_3f[5];
    unsigned long field_44;                             // 0x44
};
#pragma pack(pop)
struct tagEDGE {
    int field_0;
    tagEDGE *next;                                      // 0x04
    struct tagBLOCK *block;                             // 0x08
    int field_c;
    unsigned flags;                                     // 0x10
};
struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    int field_4;
    tagEDGE *preds;                                     // 0x08
    char field_c[0x10];
    Tuple *marker;                                      // 0x1c
    Tuple *last;                                        // 0x20
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    int field_4;
    tagFLOWGRAPH *graph;                                // 0x08
    char field_c[0x48 - 0x0c];
    int lineBase;                                       // 0x48
};
// The thread block; the whole program is one link, so the places in it are constants.
struct ThreadBlock {
    char field_0[0xdcb0];
    int line;                                           // 0xdcb0
    char field_dcb4[8];
    int relLine;                                        // 0xdcbc
};
__declspec(thread) ThreadBlock tls_0;

extern TupleType g_103f9838, g_103f983c;                // void, and the int a return 0 gets

enum { OP_GOTO = 0x547, OP_RETURN = 0x528 };
enum { KIND_EXIT = 0x18, KIND_BLOCK = 0x19 };
#define KIND_BIT(t) (1 << (t)->kind)
#define BASE_TYPE(t) (((t).bits >> 12) & 0x1f)

TupleType p2type(unsigned kind, unsigned long size, unsigned short a, unsigned short b);
tagBLOCK *FgSplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *t);
tagSYMBOL *newlabel();
void WrnFixUpReturnGotoLabels(tagFUNC *func, tagBV *blocks, Tuple *label);

// Defined in tuple.obj; it stands here because the original knows that it leaves ecx (its argument) alone.
__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & 1)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

CHECKED_READ(line)
static __forceinline unsigned KindOf(tagSYMBOL *symbol)
{
    unsigned bits = symbol->bits;
    __assume(symbol != 0);
    return bits & 0x1f;
}
static __forceinline int BranchKind(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short line = t->line;
    __assume(t != 0);
    return line;
}
static __forceinline bool IsType(TupleType a, const TupleType &b)
{
    return TupleType::EquivType(a, b);
}

// @ 0x101ec810 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2
void WrnInjectReturn0(tagFUNC *func, tagBLOCK *exit, int returns, tagBV *visited)
{
    tagBLOCK *pred = exit->preds->block;
    Tuple *end = Tuple::FindPrev(func->graph->last->last, KIND_EXIT);
    unsigned short line = LineOf(end);
    _ReadWriteBarrier();
    tls_0.relLine = line;
    _ReadWriteBarrier();
    if (LineOf(end))
        tls_0.line = LineOf(end) + func->lineBase;
    TupleType type;
    type = p2type(KindOf(func->symbol), func->symbol->field_44, 0, 0);
    if (IsType(type, g_103f9838))
        type = g_103f983c;
    else if (!(1 << BASE_TYPE(type) & 0x1e))
        return;
    if (returns && !Tuple::FindPrevInstrBB(pred->last)) {
        tagBLOCK *retBlock = FgSplitBlock(func, pred, pred->last);
        tagBLOCK *joinBlock = FgSplitBlock(func, retBlock, retBlock->last);
        Tuple *join = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(joinBlock->marker, join);
        Tuple::MakeBranch(OP_GOTO, 0, join, 0, 0, Tuple::InsertAfter, pred->last->prev);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(retBlock->marker, label);
        Tuple::MakeReturn(OP_RETURN, type, 0, Tuple::MakeIntConst(type, 0), Tuple::InsertAfter, label);
        WrnFixUpReturnGotoLabels(func, visited, join);
        for (tagEDGE *edge = pred->preds; edge; edge = edge->next) {
            if (edge->flags & 0x40 || edge->flags & 0x1000)
                continue;
            Tuple *branch = edge->block->last->prev;
            if (KIND_BIT(branch) & 0xa0000)
                Tuple::ReplaceBranchTarget(branch, label, 0);
            else
                Tuple::MakeBranch(OP_GOTO, 0, label, 0, 0, Tuple::InsertAfter, branch);
        }
    } else {
        Tuple *where = pred->last->prev;
        if (BranchKind(where))
            where = FgSplitBlock(func, pred, pred->last)->marker;
        Tuple::MakeReturn(OP_RETURN, type, 0, Tuple::MakeIntConst(type, 0), Tuple::InsertAfter, where);
    }
}
