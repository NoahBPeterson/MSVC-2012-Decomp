// The candidate assignment `*a = *b` can become a block move when the two ranges cannot overlap (lur.obj).
#include "tuple.h"
#include "accessors.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
};

struct tagLUR {
    char field_0[8];
    int f08;                        // 0x08
};

struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                // 0x08
    char field_c[0x34];
    tagLUR *lur;                    // 0x40
};

Tuple *SduReplicatePureTree(tagSYM *t, Tuple **outList, Tuple **outTail);
Tuple *OptExpr(Tuple *t);
extern __declspec(thread) int tls_114e4;  // SsaFormIsValid

static __forceinline int IsVarLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    __assume(t != 0);
    return mask;
}

CHECKED_READ(def)
CHECKED_READ(dst)

// @ 0x101783d0 forced 0,1,4,5,6,7,8,9,10,11,12,13,15,17,20,21,2,3,14,18,16~,19; reg k1 edi; recalc k1#1 off; recalc k1#2 on; reg _def$1 ecx; reg s559 edx; reg s558 eax
int __fastcall LurBlockCandidateValid(Tuple *instr, tagLOOP *loop)
{
    tagLUR *lur = loop->lur;
    Tuple *srcM;
    Tuple *dstB;
    Tuple *srcB;
    Tuple *blk;
    Tuple *last;
    Tuple *sub;
    Tuple *r;

    if (lur->f08 != 0) {
        if (loop->parent == 0) {
            if (((unsigned short)instr->type.bits & 0xfff) >= 8)
                return 0;
        }
    }
    srcM = instr->src;
    if (IsVarLeaf(srcM) && Read_def(srcM->sym) != 0) {
        Tuple *def = Read_def(srcM->sym);
        if (def->opcode == 0x512 && def->src->kind == 6) {
            dstB = instr->dst->src;     // the base of an indirection is its src at +0x30
            srcB = def->src->src;
            if (IsVarLeaf(dstB) && dstB->sym->def != 0 && IsVarLeaf(srcB) &&
                srcB->sym->def != 0) {
                blk = Tuple::MakeBlock();
                {
                    Tuple *list, *outA, *outB;
                    SduReplicatePureTree(dstB->sym, &list, &outA);
                    Tuple::InsertListAfter(blk, list, 0);
                    SduReplicatePureTree(srcB->sym, &list, &outB);
                    Tuple::InsertListAfter(blk, list, 0);
                    Tuple *tmp = Tuple::MakeTmpVar(dstB->type);
                    last = Tuple::GetListTail(list);
                    sub = Tuple::MakeBinary(0x52d, dstB->type, tmp, Read_dst(outA), Read_dst(outB), Tuple::InsertListAfter, last);
                }
                Tuple *end = Tuple::MakeBlock();
                Tuple::InsertListAfter(sub, end, 0);
                tls_114e4 = 0;
                r = OptExpr(sub);
                tls_114e4 = 1;
                if (r->opcode != 0x52d || (IsVarLeaf(r->src) && r->src->sym->def != 0) ||
                    (((1 << r->src->next->kind) & 6) && r->src->next->sym->def != 0)) {
                    Tuple::FreeList(blk);
                    return 0;
                }
                Tuple::FreeList(blk);
            } else
                return 1;           // the original has this exit's value apart from the last return
        }
    }
    return 1;
}
