// The induction variables of a loop: every plain integer variable that the loop assigns starts as a candidate, and
// those with an assignment that is not `iv = iv` or `iv = iv +- constant` are taken out until nothing changes.
#include "tuple.h"
#include "accessors.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

struct tagSYM {
    char field_0[0x18];
    void *aliasInfo;                // 0x18
    int field_1c;
    unsigned key;                   // 0x20
    char field_24[0x16];
    unsigned short flags;           // 0x3a
};

struct tagLOOP;

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x88];
    tagLOOP *loop;                  // 0xac
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *firstBlock;           // 0x14
    tagBLOCK *lastBlock;            // 0x18
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
};

// The last test of the function reads `kind` and `dst` again for every condition (accessors.h).
CHECKED_READ(kind)
CHECKED_READ(dst)

extern __declspec(thread) tagBV *tls_dd8c;     // the candidates
extern __declspec(thread) tagBV *tls_dd9c;     // variables known not to be induction variables
extern __declspec(thread) tagBV *tls_ddb8;     // the candidates before this loop

void SbvCopy(tagBV *to, tagBV *from);
void SbvMinus(tagBV *bv, tagBV *minus);
tagSBV *SbvAlloc(tagBV *bv);
void SbvFreeNode(tagBV *bv, tagSBV *node);
unsigned char GCAddIsInteriorPointer(Tuple *t);
unsigned char LoptIsInductionVariableSym(tagSYM *sym);
unsigned char LoptIsInductionVariableSafe(Tuple *t);
unsigned char LoptIsRegionConstant(Tuple *t);
int LoptClearInductionVariable(Tuple *t);
int LoptCheckEquivClassVars(tagLOOP *loop);
unsigned char LoptCanonInductionVariables(tagLOOP *loop);

enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_SUB = 0x52d };

// The mask is kept in a local and returned by value: the original has `and`, not `test` (docs/codegen.md).
static __forceinline int IsSymLeaf(Tuple *leaf)
{
    int mask = (1 << Read_kind(leaf)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsIntegerType(Tuple *t)
{
    int mask = (1 << ((t->type.bits >> 12) & 0x1f)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char SrcFlavor(Tuple *t) { __assume(t != 0); return ((unsigned char *)t)[0x25]; }

// SbvGetOrAddNode (0x10055a30), inlined.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

// SbvSetBit (0x10055950), inlined.
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

// SbvGetNode (0x100d3950), inlined.
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long word = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= word) {
            if (node->firstBit != word)
                return 0;
            return node;
        }
    return 0;
}

// SbvTestAndClrBit (0x10180940), inlined.
static __forceinline unsigned char TestAndClrBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    BitWord old = node->bits;
    BitWord mask = BIT_masks[bit & 63];
    node->bits = old & ~mask;
    if (!node->bits)
        SbvFreeNode(bv, node);
    if (old & mask)
        return 1;
    return 0;
}

// @ 0x1010fba0 forced 0,1,2,3,4,5,6,23,24,25,26,27,28,29,30,31,32,47,48,49,50,51,52,55,53,54,7,8,9,10,11,12,13,14,15,16,17,18,20,21,19,22,33,34,68,69,70,71,72,73,74,57,58,60,61,63,64,65,66,67,44,45,46,35,37,38,39,41,42,43,56,59,36,40/62; prio _t$1 1; prio _block$1 2; prio _first$1 3; prio _loop$1 7; reg t799 edx; reg t802 eax
int LoptFindInductionVariables(tagLOOP *loop)
{
    SbvCopy(tls_ddb8, tls_dd8c);

    for (tagBLOCK *block = loop->firstBlock; block != loop->lastBlock->next; block = block->next) {
        if (block->loop != loop)
            continue;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            switch ((unsigned long)t->opcode) {
            case OP_ASSIGN:
                if (SrcFlavor(t) == 1 || SrcFlavor(t) == 0xe)
                    break;
                // fall through
            case OP_ADD:
            case OP_SUB:
                if (SrcFlavor(t) == 0x12)
                    break;
                if (!IsIntegerType(t))
                    break;
                if (GCAddIsInteriorPointer(t))
                    break;
                if (Read_kind(t->dst) == 2 && !(t->dst->operandFlags & 0x20000) && !(t->dst->sym->flags & 2))
                    SetBit(tls_dd8c, t->dst->sym->key);
                break;
            }
        }
    }

    SbvMinus(tls_dd8c, tls_dd9c);
    unsigned char changed;
    do {
        changed = 0;
        for (tagBLOCK *body = loop->firstBlock; body != loop->lastBlock->next; body = body->next) {
            for (Tuple *instr = body->first->next; instr != body->last; instr = instr->next) {
                switch ((unsigned long)instr->opcode) {
                case OP_ASSIGN:
                    if (IsSymLeaf(instr->dst) && LoptIsInductionVariableSym(instr->dst->sym)
                        && !LoptIsInductionVariableSafe(instr->src))
                        changed |= LoptClearInductionVariable(instr);
                    break;
                case OP_ADD:
                case OP_SUB:
                    if (IsSymLeaf(instr->dst) && LoptIsInductionVariableSym(instr->dst->sym)) {
                        Tuple *src = instr->src;
                        unsigned char safe1 = LoptIsInductionVariableSafe(src);
                        unsigned char const1 = LoptIsRegionConstant(src);
                        unsigned char safe2 = LoptIsInductionVariableSafe(src->next);
                        unsigned char const2 = LoptIsRegionConstant(src->next);
                        // Kept: `iv + constant`, `constant + iv` and `iv - constant`.
                        if ((!safe1 && !const1) || (!safe2 && !const2) || (const1 && const2) || (safe1 && safe2)
                            || (instr->opcode == OP_SUB && !safe1))
                            changed |= LoptClearInductionVariable(instr);
                    }
                    break;
                default:
                    if ((instr->flags & TUPLE_IS_INSTR) && Read_dst(instr) && Read_kind(Read_dst(instr)) == 2
                        && !(IsSymLeaf(Read_dst(instr)) && Read_dst(instr)->sym->aliasInfo)
                        && TestAndClrBit(tls_dd8c, Read_dst(instr)->sym->key))
                        changed = 1;
                    break;
                }
            }
        }
    } while (changed || LoptCheckEquivClassVars(loop));

    return LoptCanonInductionVariables(loop);
}
