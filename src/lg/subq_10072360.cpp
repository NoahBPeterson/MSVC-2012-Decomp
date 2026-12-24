// build: ltcg
// LgFindLoops (lg.obj): builds the loop tree of a function from its blocks and arcs. The whole-program link is needed
// for the call of FgIsTransferTarget: the original counts on it leaving edx, the label, alone.
#include "tuple.h"

struct tagBV {
    unsigned __int64 *bits;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short references;           // 0x47: how a label is used
};
#pragma pack(pop)
struct tagLOOP;
struct tagARC {
    tagARC *nextOutgoing, *nextIncoming; // 0x00, 0x04
    tagBLOCK *source, *sink;             // 0x08, 0x0c
    char field_10[8];
    __int64 count;                       // 0x18: from the profile
    unsigned char hasCount;              // 0x20
};
struct tagBLOCK {
    tagBLOCK *next, *prev;               // 0x00, 0x04
    tagARC *incoming;                    // 0x08
    char field_c[0x10];
    Tuple *first, *last;                 // 0x1c, 0x20
    char field_24[0x78];
    tagBV *dominators;                   // 0x9c
    char field_a0[0xc];
    tagLOOP *loop;                       // 0xac
    char field_b0[8];
    int number;                          // 0xb8
    char field_bc[0x14];
    __int64 count;                       // 0xd0: from the profile
};
struct tagLOOP {
    tagLOOP *next;                       // 0x00
    tagLOOP *child;                      // 0x04
    tagLOOP *parent;                     // 0x08
    tagBLOCK *header;                    // 0x0c: of a loop with several entries
    int field_10;
    tagBLOCK *first, *last;              // 0x14, 0x18
    char field_1c[0x30];
    unsigned flags;                      // 0x4c
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK *blocks;                    // 0x08: the list's head, not a block of the code
    tagLOOP *loops;                      // 0x0c
    char field_10[0xd4];
    unsigned flags;                      // 0xe4
};

enum { LOOP_IRREDUCIBLE = 1, LOOP_HAS_TRY = 4 };
enum { FUNC_HAS_TRY = 0x4800000 };

extern const unsigned __int64 BIT_masks[];
// The thread's own data. One struct keeps the members at their places in the whole program.
struct ThreadBlock {
    char field_0[0x1073c];
    int profileMode;                         // 0x1073c, 2: compiling with a profile
    int field_10740;
    int field_10744;
    int field_10748;
    int field_1074c;
};
__declspec(thread) ThreadBlock tls_0;

char *getmem(unsigned pool, unsigned size);
unsigned char FbvTestBit(tagBV *, unsigned long);
tagSYMBOL *newlabel();
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
int LgTransferDest(tagARC *, Tuple *, Tuple *, tagFUNC *);
int LgB1ReachesB2(tagFUNC *, tagBLOCK *, tagBLOCK *);
void LgFindTryInLoop(tagLOOP *);
void LgMarkLoopBody(tagLOOP *, tagBLOCK *);
void LgMarkNRFLoopBody(tagLOOP *, tagBLOCK *, tagBLOCK *, tagBLOCK *);

// The body of src/fg/transfer_t192.cpp: does the branch or switch `t` go to the label `target`?
__declspec(noinline) Tuple *FgIsTransferTarget(Tuple *t, Tuple *target)
{
    switch (t->kind) {
    case 0x11: {
        Tuple *src = t->src;
        int label = src->kind == 4 ? src->field_24 : 0;
        return label == target->field_2c ? t : nullptr;
    }
    case 0x13: {
        if (target == t->condSetterList)
            return t;
        for (Tuple *p = (Tuple *)t->field_40; p; p = p->next) {
            if (target == p->prev)
                return p;
        }
        return nullptr;
    }
    }
    return nullptr;
}

static __forceinline tagLOOP *NewLoop() { return (tagLOOP *)getmem(3, sizeof(tagLOOP)); }

static __forceinline bool TestBit(tagBV *v, unsigned long n)
{
    return (v->bits[n >> 6] & BIT_masks[n & 63]) != 0;
}

// The block's number, read by itself: the comparison takes it from a register.
static __forceinline int NumberOf(tagBLOCK *block)
{
    int number = block->number;
    __assume(block != 0);
    return number;
}

static __forceinline bool IsBackArc(tagARC *arc, tagBLOCK *header)
{
    return FbvTestBit(arc->source->dominators, header->number) && header->number <= arc->source->number;
}

static __forceinline int ProfileHasCounts()
{
    if (tls_0.profileMode == 2 && !tls_0.field_1074c && tls_0.field_10744)
        return 1;
    return 0;
}

static __forceinline int IsSwitchOrTable(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

// Finds an arc back to the header from a block that it dominates.
static __forceinline bool FindBackArc(tagBLOCK *header, tagARC *&back)
{
    for (tagARC *arc = header->incoming; arc; arc = arc->nextIncoming) {
        tagBLOCK *source = arc->source;
        if (TestBit(source->dominators, header->number) && source->number >= header->number) {
            back = arc;
            return true;
        }
    }
    return false;
}

// Whether an arc from outside the loop comes from a jump that must be moved to a label of its own.
static __forceinline bool NeedsPreheader(tagBLOCK *header)
{
    tagARC *arc = header->incoming;
    if (arc) {
        Tuple *label = header->first->next;
        do {
            Tuple *jump = arc->source->last->prev;
            if (IsSwitchOrTable(jump) && label->kind == KIND_LABEL && FgIsTransferTarget(jump, label)
                && !IsBackArc(arc, header))
                return true;
            arc = arc->nextIncoming;
        } while (arc);
    }
    return false;
}

// Puts an empty block before the header, and makes the arcs from outside the loop go there.
static __forceinline tagBLOCK *MakePreheader(tagFUNC *func, tagBLOCK *header)
{
    int counts = ProfileHasCounts();
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple *old = header->first->next;
    ((tagSYMBOL *)old->indirectSym)->references |= 4;
    Tuple::InsertBefore(header->first, label);
    tagBLOCK *block = FgSplitBlock(func, header->prev, label);
    block->count = 0;
    tagARC *next;
    for (tagARC *arc = header->incoming; arc; arc = next) {
        next = arc->nextIncoming;
        if (FbvTestBit(arc->source->dominators, header->number) && arc->source->number >= NumberOf(header))
            continue;
        if (!LgTransferDest(arc, label, old, func))
            FgChangeSink(arc, block, func);
        if (counts)
            block->count += arc->count;
    }
    tagARC *entry = FgAddArc(func, block, header);
    if (counts) {
        entry->count = block->count;
        entry->hasCount = 1;
    }
    return block;
}

// @ 0x10072360 forced 0,1,2,3,6,7,10,11,81,19,36,37,38,39,32,20,4,5~,44,45,46,62,63,64,76,77,78,79,80,65,74,75,57,59,60,58,12,13,21,22,24,35,26,28,29,17,42,9,8,14,16,15,33,34,47,48,49,50,51,52,53,54,55,56~,69,70,30,31~,18,43,40,41,25,23,61,27/67,68,72,73,71,66; frame align pad; counts entry=1000 bi@97.0=0:0:0 fill; speed off; cse L30#7 off; reg t829#2 eax; reg t801 eax; slot _split$1$3867 -8; slot _last$1$3872 -12; slot _counts$1$3888 -12; slot _label$1$3885 -12; slot _source$1$3882 -12
int LgFindLoops(tagFUNC *func, int split)
{
    tagLOOP *tail = NewLoop();
    func->loops = tail;
    tagBLOCK *block;
    for (block = func->blocks->next; block; block = block->next)
        block->loop = 0;
    for (block = func->blocks->next; block; block = block->next) {
        tagLOOP *loop;
        tagBLOCK *before;
        tagARC *arc;
        tagBLOCK *last = block;
        for (arc = block->incoming; arc; arc = arc->nextIncoming) {
            tagBLOCK *source = arc->source;
            if (last->number < source->number && (last != block || !FbvTestBit(source->dominators, block->number))
                && LgB1ReachesB2(func, block, source))
                last = source;
        }
        if (last != block) {
            loop = NewLoop();
            loop->flags |= LOOP_IRREDUCIBLE;
            loop->header = block;
            before = block;
            loop->first = block;
            loop->last = last;
        } else {
            if (!FindBackArc(block, arc))
                continue;
            if (!split) {
                before = block->prev;
                if (before->loop != block->loop || NeedsPreheader(block))
                    split = 1;
            }
            if (split)
                before = MakePreheader(func, block);
            loop = NewLoop();
            loop->first = block;
            loop->last = arc->source;
            for (arc = block->incoming; arc; arc = arc->nextIncoming)
                if (arc->source->number > loop->last->number)
                    loop->last = arc->source;
        }
        if (!block->loop) {
            tail->next = loop;
            tail = loop;
        } else {
            tagLOOP **link = &block->loop->child;
            tagLOOP *child;
            while ((child = *link) != 0)
                link = &child->next;
            *link = loop;
            loop->parent = block->loop;
            if (split)
                before->loop = block->loop;
        }
        if (func->flags & FUNC_HAS_TRY)
            LgFindTryInLoop(loop);
        if (loop->flags & LOOP_IRREDUCIBLE)
            LgMarkNRFLoopBody(loop, block, loop->last, loop->last);
        else
            LgMarkLoopBody(loop, loop->last);
        if (loop->flags & LOOP_HAS_TRY)
            loop->flags |= LOOP_IRREDUCIBLE;
        if (loop->flags & LOOP_IRREDUCIBLE)
            for (tagLOOP *outer = loop->parent; outer; outer = outer->parent)
                outer->flags |= LOOP_IRREDUCIBLE;
    }
    func->loops = func->loops->next;
    return split;
}
