// build: /O2
// SSA setup and web marking, from ssa_alias.obj.
#include "tuple.h"
#include <intrin.h>
#include "context.h"

struct tagARC {
    tagARC *nextOut;        // 0x0
    tagARC *nextIn;         // 0x4
    tagBLOCK *source;       // 0x8
    tagBLOCK *destination;   // 0xc
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x0
    tagBLOCK *prev;         // 0x4
    tagARC *incoming;       // 0x8
    tagARC *outgoing;       // 0xc
    char field_10[8];       // 0x10
    int flags;              // 0x18
    Tuple *first;           // 0x1c
    Tuple *last;            // 0x20
    char field_24[0x48];    // 0x24
    int field_6c;           // 0x6c
    int field_70;           // 0x70
    int field_74;           // 0x74
    char field_78[0x20];    // 0x78
    int field_98;           // 0x98
};

struct tagFLOWGRAPH {
    tagBLOCK *first;        // 0x0
    tagBLOCK *last;         // 0x4
};

struct tagFUNC {
    char field_0[8];        // 0x0
    tagFLOWGRAPH *graph;    // 0x8
};

struct tagSYM {
    int field_0;            // 0x0
    int field_4;            // 0x4
    unsigned char kind;     // 0x8
    unsigned char field_9;  // 0x9
    unsigned char field_a;  // 0xa
    unsigned char field_b;  // 0xb
    void *field_c;          // 0xc
    int field_10;           // 0x10
    int field_14;           // 0x14
    int field_18;           // 0x18
    int field_1c;           // 0x1c
    unsigned field_20;      // 0x20
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern const unsigned long RegAttrib[];

void __fastcall SsaOptInitializeInstr(Tuple *t, int n);
void __fastcall SsaComputeDomTree(tagFUNC *func);

// Whether the operand's kind is one of those in the mask. The mask is kept in a local: the original tests it with an `and`.
static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10084820 forced counts entry=1000 fill L15=1/10 L20=1/2 L32#2=9/1 L32#3=1/0 L38=1/0 L48#2=1/0 L50#1=1/0 L68=1/9 L24#1=1/10 L26=1/20 L27=1/10 L28=9/1 L24#2=2/1 L48#1=999/1 L62=20/1 L32#1=9999/1 L37=9999/1 L43=99/1 L44=1/1; cse L48#1 off; cse L48#2 off; reg block edi; reg t esi; reg u edx; reg v ebx; reg w ebx; reg flag ebx; reg max edx; reg func ebx; reg out2#1 ecx; reg out2#2 eax; prio max last
void __fastcall SsaOptInitialize(tagFUNC *func, int *firstOut, int *secondOut, int flag)
{
    // __restrict: the original moves the accesses to *out2 past stores to the thread's block and to *out1.
    int *__restrict out1 = firstOut;
    int *__restrict out2 = secondOut;
    tlsContext.pathLength = 0;
    tlsContext.tls_114d8 = 0;
    *out2 = 0;
    int max = 0;
    tlsContext.phiCount = 0;
    tlsContext.tls_114a8 = 0;
    tlsContext.nameCount = 0;
    tlsContext.tls_114b0 = 0;
    tlsContext.tls_114b4 = 0;
    tlsContext.tls_11498 = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        block->field_6c = 0;
        block->field_74 = 0;
        block->field_70 = 0;
        int count = 0;
        for (tagARC *arc = block->incoming; arc; arc = arc->nextIn)
            ++count;
        block->flags &= ~0x10;
        block->field_98 = count;
        if (block->incoming && block->incoming->nextIn)
            *out2 = 1;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->flags & 1) {
                if (t->kind == 0xe)
                    block->flags |= 0x10;
                SsaOptInitializeInstr(t, flag);
                if (t->kind == 0x15 && t->opcode != 0x521 && t->opcode != 0x520 &&
                    t->opcode != 0x522 && t->opcode != 0x523) {
                    for (Tuple *v = t->condSetterList; v; v = v->next)
                        if (v->flags & 1)
                            SsaOptInitializeInstr(v, flag);
                }
                if (t->opcode == 0x58d) {
                    for (Tuple *w = t->condSetterList; w; w = w->next)
                        if (w->flags & 1)
                            SsaOptInitializeInstr(w, flag);
                }
            }
            if (t->kind == 0x17) {
                for (Tuple *u = t->parameters; u; u = u->next) {
                    u->prev = 0;
                    u->field_14 = 0;
                    unsigned char k = u->kind;
                    if (KindIn(k, 6) || KindIn(k, 0x60)) {
                        if (k != 1 || !u->reg || u->reg->kind != 1 ||
                            !(RegAttrib[u->reg->field_20] & 4))
                            ++max;
                    }
                }
            }
        }
    }
    tlsContext.tls_114a8 += max + 0x20;
    _ReadWriteBarrier();
    tlsContext.tls_114a8 *= 2;
    tlsContext.nameCount = tlsContext.tls_114a8 / 2;
    _ReadWriteBarrier();
    if (flag)
        tlsContext.tls_114a8 *= 2;
    _ReadWriteBarrier();
    tlsContext.tls_11498 = tlsContext.tls_114a8;
    tlsContext.tls_114e4 = 0;
    *out1 = tlsContext.pathLength;
    if (*out2) {
        SsaComputeDomTree(func);
        *out1 = tlsContext.pathLength;
    }
}
