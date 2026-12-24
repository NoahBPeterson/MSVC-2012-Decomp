// Small walks of vect_vnf.obj: a loop's blocks get their loop, the copy that a loop makes of its variable, dead
// definitions, and the sinking of single-use expressions. None has a public name.
#include "tuple.h"
#include <intrin.h>

enum { KIND_BRANCH_1F = 0x1f, OPCODE_529 = 0x529 };

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *marker;                                  // 0x1c
    Tuple *end;                                     // 0x20
    char field_24[0x88];
    Tuple *loop;                                    // 0xac
};
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                            // 0x08
};
struct tagSYM {
    char field_0[0xc];
    int field_c;                                    // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18
};

// The record behind a do-loop's field_3c.
struct DoLoopInfo {
    char field_0[0x24];
    Tuple *bodyStart;                               // 0x24
    Tuple *preStart;                                // 0x28
    Tuple *postStart;                               // 0x2c
    char field_30[0x3c];
    Tuple *sibling;                                 // 0x6c
    Tuple *outer;                                   // 0x70
};

static __forceinline DoLoopInfo *Info(Tuple *t) { return (DoLoopInfo *)t->field_3c; }
static __forceinline tagBLOCK *BlockOf(Tuple *t) { return (tagBLOCK *)t->field_28; }

static __forceinline tagBLOCK *NextBlock(tagBLOCK *block, Tuple *end)
{
    unsigned char kind = end->prev->kind;
    _ReadWriteBarrier();                // the original reads the last tuple again below
    if (kind == KIND_BRANCH_1F)
        return BlockOf(end->prev->next);
    return block->next;
}

// @ 0x101639d0 forced 0,1,2,11,12,17,3,4,5,13,14,19,6,7,9,10,21,8,15,18,20/16; counts entry=1000 bi@17.0=0:0:0 bi@45.0=0:0:0 bi@65.0=0:0:0 fill; speed off; reg _stop$1 esi; reg _stop$3 esi; reg _stop$2 edi; reg _end$1#1 esi; reg _end$1#2 edi; reg _end$1#3 edi
Tuple *__fastcall sub_101639d0(tagFUNC *, Tuple *t)
{
    tagBLOCK *stop = BlockOf(Info(t)->bodyStart);
    tagBLOCK *block = BlockOf(Info(t)->preStart);
    while (block != stop) {
        Tuple *end = block->end;
        block->loop = Info(t)->outer;
        block = NextBlock(block, end);
    }
    stop = BlockOf(Info(t)->postStart);
    block = BlockOf(Info(t)->bodyStart);
    while (block != stop) {
        Tuple *end = block->end;
        block->loop = t;
        block = NextBlock(block, end);
    }
    stop = BlockOf(t->next);
    block = BlockOf(Info(t)->postStart);
    while (block != stop) {
        Tuple *end = block->end;
        block->loop = Info(t)->outer;
        block = NextBlock(block, end);
    }
    return Info(t)->sibling;
}

// The next assignment to the leaf's symbol before the end of the block.
// @ 0x10086ef0 forced 0,1,4,5,6,2,3; counts entry=1000 bi@1.0=0:0:0 fill; speed off; reg t154 ecx; reg t153 eax; reg t155 ecx
Tuple *__fastcall sub_10086ef0(Tuple *t, Tuple *leaf)
{
    int key = leaf->sym->field_c;
    for (;;) {
        t = t->next;
        if (t->kind == KIND_BLOCK)
            return 0;
        if (t->opcode == OPCODE_529 && t->dst->sym->field_c == key)
            return t;
    }
}

void SsaRemoveAllUses(Tuple *);
Tuple *SduMoveExpr(Tuple *);
__declspec(noreturn) void assert(const unsigned short *, int);

// Is the tuple a register or symbol leaf?
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
#define IsSsaLeaf(t) (LeafMask(t) && (t)->sym->definition)

// Remove the definition of a leaf, and those of its operands.
// @ 0x100873f0 forced 0,1,2,4,6,8,9,5~,10,11,7/3; frame align on
void __fastcall sub_100873f0(Tuple *t)
{
    if (!IsSsaLeaf(t))
        return;
    Tuple *def = t->ud_link;
    if (def->kind != 0xc) {
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\vect_vnf.cpp", 0x18e);
    }
    for (Tuple *s = def->src; s; s = s->next) {
        if (((1 << s->kind) & 6) && s->sym->definition)
            sub_100873f0(s->ud_link);
    }
    SsaRemoveAllUses(def);
    Tuple::RemoveEx(def);
}

// Move the expressions of the function that are used once to their use, and count the variables read and written.
// @ 0x100b7390 forced 0,1,2,3,4,5,10,16,17,23,11,12,13,18,19,24,14,15,6,7,8,9,20,21,22,25,26,27,28; counts entry=1000 bi@9.0=0:0:0 fill; speed off; reg _src$1 ebx; reg _defines$1 ch; reg _sym$1 eax
void __fastcall sub_100b7390(tagFUNC *func)
{
    int balance = 0;
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *src = t->src;
        for (Tuple *s = src; s; s = s->next) {
            if (IsSsaLeaf(s))
                balance--;
        }
        bool defines = false;
        for (Tuple *d = t->dst; d; d = d->next) {
            if (IsSsaLeaf(d)) {
                balance++;
                defines = true;
            }
        }
        if (defines)
            continue;
        if (t->kind == 0x11) {
            // The original reads the second source again after the test.
            if (src->next) {
                _ReadWriteBarrier();
                Tuple *second = src->next;
                tagSYM *sym;
                if (LeafMask(second) && (sym = second->sym)->definition) {
                    _ReadWriteBarrier();        // and the symbol's definition
                    SduMoveExpr(sym->definition);
                }
            }
        } else {
            SduMoveExpr(t);
        }
    }
    __assume(balance <= 0);             // an assertion on the balance is what keeps the count alive
}
