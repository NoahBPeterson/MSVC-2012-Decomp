// Min/max statement creation in the vectoriser.
// build: ltcg /O2
#include "vect.h"
#include "accessors.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct CmmSsaEntry {
    unsigned int count;             // 0x00
    int field_4;                    // 0x04
    struct {
        int field_0;
        Tuple *def;                 // 0x04
    } *first;                       // 0x08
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
    CmmSsaEntry *ssa_114cc;         // 0x114cc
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
CHECKED_READ(sym)
CHECKED_READ(def)
static __forceinline Tuple *DefOf(Tuple *leaf) { return Read_def((CmmSym *)*(tagSYM *volatile *)&leaf->sym); }

static __forceinline void CmmFreeTuple(Tuple *t)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}
static __forceinline void CmmFreeTuple2(Tuple *t)
{
    t->prev->next = t->next;
    Tuple *prev = t->prev;
    _ReadWriteBarrier();
    t->next->prev = prev;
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

static __forceinline CmmBlock *BlockOf(Tuple *t) { return *(CmmBlock **)((char *)t + 0x2c); }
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

// @ 0x101ea2a0 open 92% regalloc: with frame align on, Remove dead=1 and 13 reg/prio lines four things are left: the copy "mov eax, edx" before the second read of the leaf's symbol, q reloaded into eax and then ebx (ours: ebx at once), and the order of two blocks; order lines change nothing; the copy does not come from __assume in DefOf, from reading dstLeaf->src again, or from a plain first read of the symbol (that merges both reads)
void __fastcall VECT_CreateMinMaxStmt(Tuple *t, QuestionInfo &q, unsigned long op, Tuple *loopTuple)
{
    Tuple *src1 = Tuple::UnlinkSrc(t, t->src);
    Tuple *src2 = Tuple::UnlinkSrc(t, t->src);
    Tuple *tmp = Tuple::MakeTmpBinary(op, t->type, src1, src2, Tuple::InsertBefore, t);
    void *block = *(void **)((char *)t + 0x2c);
    Tuple *dstStmt = q.field_14;
    *(void **)((char *)tmp + 0x2c) = block;
    Tuple::Unlink(dstStmt);
    dstStmt->next = tmp->next;
    tmp->next = dstStmt;
    dstStmt->prev = tmp;
    dstStmt->next->prev = dstStmt;

    Tuple::ReplaceSrc(dstStmt, dstStmt->src, tmp->dst);

    Tuple *dstLeaf = dstStmt->dst;
    if (KindOf(dstLeaf) == 6) {
        Tuple *sub = dstLeaf->src;
        if (IsSymLeaf(sub) && DefOf(sub))
            SduMoveTreeBefore(dstStmt, DefOf(sub));
    }

    Tuple *u = q.field_18;
    if (u) {
        Tuple *ud = u->dst;
        Tuple *dd = dstStmt->dst;
        if (ud->kind == 6) {
            if (CmmListsPair *pair = PairOf(ud)) {
                for (CmmChainNodeA *n = pair->listA; n; n = n->next) {
                    if (n->flag_2c)
                        break;
                    n->flag_2c = 1;
                }
            }
            if (CmmListsPair *pair = PairOf(ud)) {
                for (CmmChainNodeB *n = pair->listB; n; n = n->next) {
                    if (n->flag_2c)
                        break;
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
                        if (prev)
                            prev->next = n->next;
                        else
                            bkt->head = n->next;
                        found = true;
                        break;
                    }
                }
                bkt++;
            }
        } else if (ud->kind == 2 && (dd->field_14 & 3)) {
            CmmSsaEntry *ent = &cmm_tls.ssa_114cc[(unsigned)dd->field_14 >> 2];
            Tuple *def;                 // the original leaves it unset too when there is no entry
            if (ent->count > 0)
                def = ent->first->def;
            Tuple::ReplaceDst(dstStmt, dd, Tuple::UnlinkDst(def, def->dst));
            dstStmt->dst->prev = dstStmt;
            Tuple::Remove(def, 0);
            CmmFreeTuple2(t);
        }
    }

    Tuple *q0 = *(Tuple **)(q.field_0);
    tmp->field_28 = q0->field_28;
    q0->field_28 = 0;
    if (q0->kind == 0x11) {
        GrDeleteEdge((tagGRAPH *)cmm_tls.dccc->graph, (tagGRAPHEDGE *)FindEdge(BlockOf(q0), TargetOf(q0)));
        Tuple *q4 = *(Tuple **)(q.field_0 + 4);
        if (q4) {
            CmmBlock *from = BlockOf(q4);
            GrDeleteEdge((tagGRAPH *)cmm_tls.dccc->graph, (tagGRAPHEDGE *)FindEdge(from, TargetOf(q4)));
            FgAddArc((tagFUNC *)cmm_tls.dccc, (tagBLOCK *)from, (tagBLOCK *)from->next);
        }
        MscQuestionRemoveBranch(q);
    } else {
        CmmFreeTuple(q0);
    }
}
