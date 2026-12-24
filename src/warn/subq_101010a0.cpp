// @ 0x101010a0 forced 0,1,2,14,15,16,26,27,21,22,23,30,37,3,4,5,6,17,18,24,28,29,25,8,9,10,11,12,13,7,31,32,33,34,35,36,42,47,19,20,43/38,39,40,41,44,45,46; speed on; prio t first; prio cmp 1; reg b esi; reg e ecx; reg reached edx; reg back eax; reg never edi; reg second ebx; reg srcs ecx; reg label edx; reg kind cl; reg l0 edi; reg t eax; reg res ecx; reg cmp edx; reg t460 eax; reg t477 ecx; reg s580 ecx; slot srcs -4; slot second -8; headmerge L25#1 off; ftail L27#1 off; counts entry=1000 @101=10 @102=100000 fill
// WrnVirtualConstantFoldCompareMarkArcs from warn.obj (also in the 2005 compiler, warn.c): mark the
// arcs a virtual constant fold can prove untaken, then mark the arcs the flow keeps.
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
    unsigned flags;                 // 0x10
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[8];
    unsigned flags;                 // 0x18
    Tuple *marker, *last;
    char field_24[0x94];
    int number;                     // 0xb8
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;              // 0x18
};

#pragma pack(push, 1)
struct BranchInfo { char field_0[0x37]; Tuple *target; };
#pragma pack(pop)

struct tagGRAPHNODE;
struct tagGRAPHEDGE;
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isSigned, unsigned size, unsigned char cond);

// Whether the arc goes back in the block order.
static __forceinline int IsBackArc(tagARC *arc, tagBLOCK *from)
{
    if (arc->destination->number > from->number)
        return 0;
    return 1;
}

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// The original reads the same field again for every test instead of once.
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
// The original loads the kind into a register and reads the operand again after it: the barrier does that.
static __forceinline unsigned char KindOf(Tuple *t) 
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }

void __fastcall WrnVirtualConstantFoldCompareMarkArcs(tagFUNC *func, int second)
{
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        tagARC *never = 0;
        Tuple *t;
        for (t = b->last->prev; t; t = t->prev) {
            if (!(t->flags & 1)) {
                if (t->kind == 0x19)
                    break;
                continue;
            }
            if (t->kind == 0x11 &&
                (t->condSetterList != 0 || t->opcode == 0x54d ||
                 ((unsigned)t->opcode > 0x5bb && !IsBranchOpcode(t->opcode))) &&
                !(t->flags & 8)) {
                Tuple *srcs = t->src;
                Tuple *cmp = SymOf(NextOf(srcs))->definition;
                if (cmp->opcode == 0x53d && KindOf(cmp->src) == 7 && KindOf(cmp->src->next) == 7) {
                    Tuple *l0 = SrcOf(cmp);
                    int res = GoptIntCmpEval(*(__int64 *)&l0->field_28,
                                            *(__int64 *)&l0->next->field_28,
                                            (cmp->type.bits & 0x1f000) == 0x1000,
                                            *(unsigned short *)&cmp->type.bits & 0xfff,
                                            t->condition & 0x1f);
                    Tuple *label = ((BranchInfo *)srcs->sym)->target;
                    if (res == 0)
                        never = (tagARC *)GrFindEdge((tagGRAPHNODE *)b, (tagGRAPHNODE *)label->field_28);
                    else
                        never = (tagARC *)GrFindEdge((tagGRAPHNODE *)b, (tagGRAPHNODE *)b->next);
                }
            }
            break;
        }
        unsigned reached = b->flags & 1;
        for (tagARC *e = b->outgoing; e; e = e->nextOut) {
            int back;
            if (e->destination->number > b->number)
                back = 0;
            else
                back = 1;
            if (reached && e != never && (second != 0 || !back))
                e->flags |= 1;
            else
                e->flags &= ~1u;
            if (back && reached)
                e->flags |= 0x200;
            else
                e->flags &= ~0x200u;
        }
    }
}
