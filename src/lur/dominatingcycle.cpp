#include "tuple.h"

struct tagLOOP;
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[0x17];
    unsigned number;                     // 0x20
};
struct tagARC {
    tagARC *next;
    char pad_4[8];
    tagBLOCK *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[8];
    tagARC *succ;
    char pad_10[0xc];
    Tuple *first, *last;
    char pad_24[0x88];
    tagLOOP *loop;                       // 0xac
};
struct LurExit { tagBLOCK *block; LurExit *next; };
struct tagLOOP {
    char pad[0x14];
    tagBLOCK *header, *latch;
    char pad_1c[8];
    LurExit *exits;
};
enum tagMEMPOOL { Scratch = 8 };
struct tagBV { void *head; unsigned char pool; };
extern const unsigned long RegAttrib[];
int LurSymsEqual(tagSYM *, tagSYM *);
int LurDefPulled(Tuple *);
tagBLOCK *LurDeriveBlock(Tuple *);
int LurBlockDominatesAllExits(tagBLOCK *, tagLOOP *);
int LurMultipleExits(tagLOOP *);
tagBV *BvAllocPbv(tagMEMPOOL);
int LurSearchUse(Tuple *, tagBLOCK *, tagBV *);
void SbvFree(tagBV *);

static __forceinline int IsRegOrSym(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemory(unsigned char kind)
{
    // Keeps this mask apart from the one above: the original shifts twice.
    __assume(kind != 0xff);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// The assertion makes c2 load the kind before it compares it, as the original does.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Volatile, because the original reads the link again after testing it.
static __forceinline Tuple *Definition(Tuple *t)
{
    return *(Tuple *volatile *)&t->ud_link;
}

// @ 0x101d2380 forced 0,1,2,3,4,5,6,7,47,48,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,35,36,37,38,39,40,41,42,43,44,46,34,45; frame align pad; reg _loop$1#1 esi; reg _b$1 edi; reg t470 eax
int __fastcall LurDominatingCycle(tagLOOP *loop, Tuple *operand, Tuple *copy)
{
    tagBLOCK *header = loop->header;
    Tuple *phi = 0;
    for (Tuple *p = header->first->next; p != header->last; p = p->next) {
        if (p->opcode == 0x529 && LurSymsEqual(operand->sym, p->dst->sym)) {
            phi = p;
            break;
        }
        if ((p->flags & 1) && p->opcode != 0x529)
            break;
    }
    if (!phi || copy->opcode != 0x510)
        return 0;
    Tuple *src = copy->src;
    if (!IsRegOrSym(src->kind) && !IsMemory(src->kind))
        return 0;
    if (src->kind == 1 && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->number] & 4))
        return 0;
    if (!Definition(src))
        return 0;
    Tuple *def = Definition(src)->prev;
    tagBLOCK *stop = loop->latch->next;
    if (header != stop) {
        tagSYM *sym = operand->sym;
        for (tagBLOCK *b = header; b != stop; b = b->next) {
            for (Tuple *t = b->first->next; t != b->last; t = t->next) {
                if (t->kind != 0xc || t->opcode == 0x529 || LurDefPulled(t))
                    continue;
                for (operand = t->src; operand; operand = operand->next)
                    if (KindOf(operand) == 2 && LurSymsEqual(sym, operand->sym) && t != def)
                        return 0;
            }
        }
    }
    if (LurBlockDominatesAllExits(LurDeriveBlock(copy), loop) && !LurMultipleExits(loop))
        return 1;
    tagBV *visited = BvAllocPbv(Scratch);
    visited->pool = Scratch;
    for (LurExit *exit = loop->exits; exit; exit = exit->next) {
        for (tagARC *arc = exit->block->succ; arc; arc = arc->next) {
            if (arc->to->loop != loop && LurSearchUse(phi->dst, arc->to, visited)) {
                SbvFree(visited);
                return 0;
            }
        }
    }
    SbvFree(visited);
    return 1;
}
