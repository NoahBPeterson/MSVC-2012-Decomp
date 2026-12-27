#include <map>
#include "tuple.h"
#include "pool.h"

struct tagSYM {
    char pad[8];
    unsigned char kind;
    tagSYM *base;
    char field_10[0x10];
    unsigned key;
    char field_24[0x20];
    tagBV *loads, *stores;
    unsigned char access;
    char field_4d[3];
    unsigned char flags;
    char field_51[0x13];
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    unsigned field_8;
    tagSYM items[1];
};
struct SymTable { char pad[0x10]; SymChunk *head; };
struct ThreadState { char pad[0x1152c]; SymTable *symbols; };
extern __declspec(thread) ThreadState tls_8;

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first, *last;
    char field_24[0x94];
    unsigned index;
    unsigned short field_bc;
    short depth;
};
struct BlockRange { tagBLOCK *first, *last; };
struct tagFUNC {
    char pad[8];
    BlockRange *blocks;
    char field_c[0x3c];
    unsigned lineBase;
};
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0;
extern __declspec(thread) int tls_dcf4;
struct ptrInfo {
    int field_0;
    int mode;                            // 0x4
    int field_8;
    int unused, readOnly;                // 0xc, 0x10
    int field_14[3];
    tagSYM *sym;                         // 0x20
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>, UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagInfoMap;
struct callStubInfo {
    char pad[0x20];
    int numberedBuffers;
    char field_24[0x24];
    unsigned tagCount;
    char field_4c[8];
    TagInfoMap *tagInfo;
    char field_58[0x34];
    tagSYM *field_8c;
};
callStubInfo *sub_102342d0();
tagSYM *sub_10230390();
int sub_10234a20(tagSYM *);
tagSYM *sub_10236040(Tuple *, int, TagInfoMap *);
tagSYM *sub_10236440(Tuple *, int, TagInfoMap *);
void sub_10236640(tagSYM *, Tuple *);
void SbvSetBit(tagBV *, unsigned long);

class PointsToAnalysis {
    tagFUNC *func;
    char pad[0xc];
    unsigned lastTag;
    void AssignTagToSym(tagSYM *);
    void TrackSym(tagSYM *);
    void WalkMBAssignSDSU(tagSYM *, tagSYM *);
    void WalkSrcs(tagSYM *, Tuple *, int, int);
    void WalkSDSU(tagSYM *, Tuple *, int, int);
public:
    void InitializeTags();
    void PostProcessBufAndTexInfoIntrinsics(tagFUNC *);
};

// @ 0x10234470 forced 0,5,7,8,9,6,10,1,2,4,11,14,21,22,18,19,20,23,16,17,15,12,3,13; frame align on; counts entry=1000 fill; speed off
void PointsToAnalysis::InitializeTags()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    for (SymChunk *chunk = state->symbols->head; chunk; chunk = chunk->next)
        for (tagSYM *s = chunk->items; s < chunk->end; ++s)
            if (s->kind != 0x10)
                s->flags &= ~8;

    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && (t->kind == 0xc || t->kind == 0x10)) {
            for (Tuple *p = t->src; p; p = p->next) {
                unsigned char kind = p->kind;
                __assume(kind <= 0xff);
                if (kind == 3) {
                    tagSYM *base = p->sym->base;
                    unsigned char flags = base->flags;
                    __assume(flags <= 0xff);
                    if (!(flags & 0xa))
                        AssignTagToSym(base);
                }
            }
        }
    }
    tagSYM *sym = sub_10230390();
    sub_102342d0()->field_8c = sym;
    AssignTagToSym(sub_102342d0()->field_8c);
    sub_102342d0()->tagCount = lastTag + 1;
}

// @ 0x10235440 forced frame align on; reg __tls_index$1 ecx; reg __tls_array$1 edx
void PointsToAnalysis::PostProcessBufAndTexInfoIntrinsics(tagFUNC *fn)
{
    if (!sub_102342d0()->numberedBuffers)
        return;
    Tuple *end = fn->blocks->last->last;
    for (Tuple *t = fn->blocks->first->first->next; t != end; ) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            tls_dcbc = t->line;
            if (t->line)
                tls_dcb0 = tls_dccc->lineBase + t->line;
            if (t->kind == 0x12) {
                unsigned op = t->intrinNum;
                __assume(op <= 0xffff);
                switch (op) {
                case 0x94c:
                    sub_10236640(sub_10236040(t, 0, sub_102342d0()->tagInfo), t);
                    break;
                case 0xb7b:
                    sub_10236640(sub_10236440(t, 0, sub_102342d0()->tagInfo), t);
                    break;
                }
            }
        }
        t = next;
    }
}

// @ 0x102379c0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,15,16,17,14; frame align pad; reg t301 ecx; reg t297 eax; conv ?WalkMBAssignSDSU@PointsToAnalysis@@AAEXPAUtagSYM@@0@Z dead=0
void PointsToAnalysis::WalkSDSU(tagSYM *target, Tuple *t, int store, int address)
{
    if (t->kind == 0x12)
        return;
    if (t->src->kind == 6) {
        tagSYM *sym = t->src->src->sym;
        sym->flags |= 1;
        sym->access |= 1;
        TrackSym(sym);
        if (store) {
            tagSYM *dest = t->dst->sym;
            if (!sub_10234a20(dest))
                return;
            TrackSym(dest);
            SbvSetBit(target->stores, dest->key);
            SbvSetBit(dest->loads, sym->key);
        } else {
            SbvSetBit(target->loads, sym->key);
        }
    } else {
        switch ((unsigned)t->opcode) {
        case 0x50d: case 0x510: case 0x52c: case 0x52d: case 0x552:
            if (sub_10234a20(t->dst->sym))
                WalkSrcs(target, t, store, address);
            break;
        case 0x525: {
            tagSYM *dest = t->dst->sym;
            SbvSetBit(target->stores, dest->base->key);
            TrackSym(dest->base);
            WalkMBAssignSDSU(dest->base, t->src->sym->base);
            break;
        }
        }
    }
}

struct tagLOOP {
    unsigned field_0;
    tagLOOP *child, *parent;
    char pad[8];
    tagBLOCK *first, *last;
};
struct LoopInfo { char pad[0x18]; int fast; char field_1c[0x14]; };
unsigned sub_10233c40(unsigned);
class DPCCodeEmitter {
    char pad[0xdc];
    LoopInfo *info;
public:
    void LoopFastOptCheck(tagLOOP *);
};

// @ 0x10234b40 exact
void DPCCodeEmitter::LoopFastOptCheck(tagLOOP *loop)
{
    if (!tls_dcf4) {
        info[loop->first->index].fast = 1;
        return;
    }
    if (!info[loop->first->index].fast) {
        unsigned total = 0;
        for (tagBLOCK *b = loop->first; b != loop->last->next; b = b->next) {
            total += sub_10233c40(b->index) + 1;
            if (total >= 8) {
                info[loop->first->index].fast = 1;
                for (tagLOOP *p = loop->parent; p; p = p->parent)
                    info[p->first->index].fast = 1;
                break;
            }
        }
    }
    if (!loop->child && loop->first->depth >= 3)
        for (tagLOOP *p = loop->parent; p; p = p->parent)
            if (p->first->depth <= loop->first->depth - 3)
                info[p->first->index].fast = 1;
}
