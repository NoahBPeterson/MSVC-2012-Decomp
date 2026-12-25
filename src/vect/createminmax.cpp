// Min/max statement creation in the vectoriser.
// build: ltcg /O2
#include "vect.h"
#include "accessors.h"

// The uses of one SSA definition; the table of them is indexed by the definition's number.
struct CmmSsaUses {
    unsigned int count;             // 0x00
    int field_4;                    // 0x04
    struct {
        Tuple **link;
        Tuple *instr;               // 0x04
    } *list;                        // 0x08
};

struct CmmEdge {
    CmmEdge *next;                  // 0x00
    int field_4;
    int field_8;
    int target_num;                 // 0x0c
};

struct CmmBlock {
    CmmBlock *next;                 // 0x00
    int field_4;
    int field_8;
    CmmEdge *succ;                  // 0x0c
    int field_10[6];
    int num;                        // 0x28
};

#pragma pack(push, 1)
struct CmmLabelSym {
    char pad[0x37];
    CmmBlock *block;                // 0x37
};
#pragma pack(pop)

struct CmmListNode {
    CmmListNode *next;              // 0x00
    int field_4;
    Tuple *tup;                     // 0x08
};

struct CmmListBucket {
    CmmListNode *head;              // 0x00
    int count;                      // 0x04
    char pad[0x18];
};

struct CmmLoopInfo {
    char pad_0[0x70];
    Tuple *outer;                   // 0x70
    char pad_74[0x30];
    char *data_a4;                  // 0xa4
};

struct CmmChainNodeA {
    char pad_0[8];
    CmmChainNodeA *next;            // 0x08
    char pad_c[0x20];
    unsigned char flag_2c;          // 0x2c
};

struct CmmChainNodeB {
    char pad_0[0x10];
    CmmChainNodeB *next;            // 0x10
    char pad_14[0x18];
    unsigned char flag_2c;          // 0x2c
};

struct CmmListsPair {
    CmmChainNodeA *listA;           // 0x00
    CmmChainNodeB *listB;           // 0x04
};

struct CmmSubOwner {
    char pad[0x10];
    CmmListsPair *pair;             // 0x10
};

struct CmmGraph;
struct CmmFunc {
    char pad[8];
    CmmGraph *graph;                // 0x08
};

struct CmmTls {
    char pad_0[0xdccc];
    CmmFunc *dccc;                  // 0xdccc
    char pad_1[0x114cc - 0xdcd0];
    CmmSsaUses *uses;               // 0x114cc
};
__declspec(thread) CmmTls cmm_tls;

struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagFUNC;
struct tagBLOCK;
struct tagARC;

void __fastcall GrDeleteEdge(tagGRAPH *g, tagGRAPHEDGE *e);
tagARC *__fastcall FgAddArc(tagFUNC *f, tagBLOCK *from, tagBLOCK *to);
void __fastcall MscQuestionRemoveBranch(QuestionInfo &q);
void __fastcall SduMoveTreeBefore(Tuple *a, Tuple *b);

// Read again at every use in the original.
CHECKED_READ(outer)

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

static __forceinline int IsSymLeaf(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

struct CmmSym {
    char pad[0x18];
    Tuple *def;                     // 0x18
};
static __forceinline Tuple *DefOf(Tuple *leaf) { return ((CmmSym *)leaf->sym)->def; }

CHECKED_READ(next)
CHECKED_READ(prev)
static __forceinline void UnlinkAndFree(Tuple *t)
{
    Read_prev(t)->next = Read_next(t);
    Read_next(t)->prev = Read_prev(t);
    Tuple::Free(t);
}

static __forceinline CmmEdge *FindEdge(CmmBlock *from, CmmBlock *to)
{
    int num = to->num;
    for (CmmEdge *e = from->succ; e; e = e->next)
        if (e->target_num == num)
            return e;
    return 0;
}

static __forceinline CmmBlock *BlockOf(Tuple *t)
{
    __assume(t != 0);
    return (CmmBlock *)t->field_2c;
}
static __forceinline CmmBlock *TargetOf(Tuple *t) { return ((CmmLabelSym *)t->src->sym)->block; }
static __forceinline CmmLoopInfo *LoopOf(Tuple *t)
{
    __assume(t != 0);
    return (CmmLoopInfo *)t->field_3c;
}
static __forceinline CmmSubOwner *OwnerOf(Tuple *leaf)
{
    __assume(leaf != 0);
    return (CmmSubOwner *)leaf->prev;
}
static __forceinline CmmListsPair *PairOf(Tuple *leaf)
{
    CmmSubOwner *owner = OwnerOf(leaf);
    return owner ? owner->pair : 0;
}

// @ 0x101ea2a0 forced frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; cse L20 off; reg t864 edx; prio t886 first
void __fastcall VECT_CreateMinMaxStmt(Tuple *t, QuestionInfo &q, unsigned long op, Tuple *loopTuple)
{
    Tuple *src1 = Tuple::UnlinkSrc(t, t->src);
    Tuple *src2 = Tuple::UnlinkSrc(t, t->src);
    Tuple *tmp = Tuple::MakeTmpBinary(op, t->type, src1, src2, Tuple::InsertBefore, t);
    int block = t->field_2c;
    Tuple *dstStmt = q.field_14;
    tmp->field_2c = block;
    Tuple::Unlink(dstStmt);
    dstStmt->next = tmp->next;
    tmp->next = dstStmt;
    dstStmt->prev = tmp;
    dstStmt->next->prev = dstStmt;

    Tuple::ReplaceSrc(dstStmt, dstStmt->src, tmp->dst);

    Tuple *dstLeaf = dstStmt->dst;
    if (KindOf(dstLeaf) == 6) {
        // The original reads the leaf and its symbol again for the call.
        if (IsSymLeaf(dstLeaf->src) && DefOf(dstLeaf->src))
            SduMoveTreeBefore(dstStmt, DefOf(dstLeaf->src));
    }

    Tuple *u = q.field_18;
    if (u) {
        Tuple *ud = u->dst;
        Tuple *dd = dstStmt->dst;
        if (ud->kind == 6) {
            if (CmmListsPair *pair = PairOf(ud)) {
                for (CmmChainNodeA *n = pair->listA; n; n = n->next) {
                    if (!n->flag_2c)
                        n->flag_2c = 1;
                }
            }
            if (CmmListsPair *pair = PairOf(ud)) {
                for (CmmChainNodeB *n = pair->listB; n; n = n->next) {
                    if (!n->flag_2c)
                        n->flag_2c = 1;
                }
            }
            while (Read_outer(LoopOf(loopTuple)))
                loopTuple = Read_outer(LoopOf(loopTuple));
            CmmListBucket *bkt = (CmmListBucket *)(LoopOf(loopTuple)->data_a4 + 0x40);
            bool found = false;
            while (bkt->count && !found) {
                CmmListNode *prev = 0;
                for (CmmListNode *n = bkt->head; n; prev = n, n = n->next) {
                    if (n->tup == u) {
                        if (!prev)
                            bkt->head = n->next;
                        else
                            prev->next = n->next;
                        found = true;
                        break;
                    }
                }
                bkt++;
            }
        } else if (ud->kind == 2 && (dd->field_14 & 3)) {
            CmmSsaUses *uses = &cmm_tls.uses[(unsigned)dd->field_14 >> 2];
            Tuple *use;                 // the original leaves it unset too when there is no use
            if (uses->count > 0)
                use = uses->list[0].instr;
            Tuple::ReplaceDst(dstStmt, dd, Tuple::UnlinkDst(use, use->dst));
            dstStmt->dst->prev = dstStmt;
            Tuple::Remove(use, 0);
        }
    }
    UnlinkAndFree(t);

    Tuple **branches = (Tuple **)q.field_0;
    Tuple *first = branches[0];
    tmp->field_28 = first->field_28;
    first->field_28 = 0;
    if (first->kind == 0x11) {
        CmmBlock *from = BlockOf(first);
        GrDeleteEdge((tagGRAPH *)cmm_tls.dccc->graph, (tagGRAPHEDGE *)FindEdge(from, TargetOf(first)));
        Tuple *second = branches[1];
        if (second) {
            CmmBlock *from = BlockOf(second);
            GrDeleteEdge((tagGRAPH *)cmm_tls.dccc->graph, (tagGRAPHEDGE *)FindEdge(from, TargetOf(second)));
            FgAddArc((tagFUNC *)cmm_tls.dccc, (tagBLOCK *)from, (tagBLOCK *)from->next);
        }
        MscQuestionRemoveBranch(q);
    } else {
        UnlinkAndFree(first);
    }
}
