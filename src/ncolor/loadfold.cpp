// build: ltcg
// Folding loads and stores for a memory-backed candidate region.
#include "context.h"

enum tagMEMPOOL { MP_0 = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagSYM {
    TupleType type;                 // 0x0
    char pad_4[0x20];
    unsigned long size;             // 0x24
    long offset;                    // 0x28
};

class Tuple {
public:
    char pad_0[0x4];
    Tuple *next;                    // 0x4
    unsigned opcode;                // 0x8
    unsigned char kind;             // 0xc
    char pad_d[0x3];
    TupleType type;                 // 0x10
    char pad_14[0x10];
    tagSYM *sym;                    // 0x24
    char pad_28[0x8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long memDisp;                   // 0x38

    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;            // 0x0
    int field_4;
    unsigned start;                 // 0x8
    unsigned end;                   // 0xc
};

struct NCOLUSE {
    NCOLUSE *next;                  // 0x0
    unsigned position;              // 0x4
};

struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;          // 0x10
    NCOLUSE *defs;                  // 0x14
    NCOLUSE *uses;                  // 0x18
    char pad_1c[0x1c];
    unsigned flags;                 // 0x38
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                    // 0x4
    char pad_8[0x28];
    Tuple *memLeaf;                 // 0x30
    char pad_34[0x18];
    unsigned flags;                 // 0x4c
};

Tuple *__fastcall NColFindAppearOnList(Tuple *, tagSYM *);
void __fastcall NColTupRemove(Tuple *, unsigned, int);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void __fastcall NColCombineStoreRegion(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned);
void __fastcall MscIsTupCopyClobber(Tuple *);

// Stand-in for /LTCG: ignores its second argument and clobbers eax/ecx/edx like the real MscIsTupCopy.
__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
{
    MscIsTupCopyClobber(t);
    return (int)t->opcode;
}

// Matched body of NColTupInRegion (0x100c7b90) so /LTCG sees it leaves edx untouched.
__declspec(noinline) tagNCOLTUPRGN *__fastcall NColTupInRegion(tagNCOLREGION *region, unsigned pos)
{
    for (tagNCOLTUPRGN *r = region->ranges; r; r = r->next) {
        if (pos < r->start)
            return 0;
        if (pos <= r->end)
            return r;
    }
    return 0;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char k = t->kind;
    __assume(k <= 31);
    return k;
}

// @ 0x101b3e30 forced 0,25,26,27,33,38,39,40,41/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,28,29,30,31,32,34,35,37,36; recalc k1399 on; reg _memLeaf$1#1 esi; reg _memLeaf$1#2 esi; prio _repl$1#2 last; reg t628 edx
void __fastcall NColDoLoadFold(tagNCOLREGION *region, tagNCOLLIFETIME *life)
{
    tagSYM *sym = life->sym;
    Tuple *memLeaf = life->memLeaf;

    for (NCOLUSE *def = region->defs; def; def = def->next) {
        CContext *tls = &tlsContext;
        __assume(tls != 0);
        unsigned pos = def->position;
        Tuple *t = tls->tuples[pos];
        if (MscIsTupCopy(t, 0) &&
            t->dst->kind == 1 &&
            (t->src->kind == 2 || t->src->kind == 6) &&
            t->dst->next == 0 &&
            !Tuple::CmpLeafs(t->src, memLeaf)) {
            NColTupRemove(t, pos, 0);
        } else {
            Tuple *appear = NColFindAppearOnList(t->dst, sym);
            tagSYM *appearSym = appear->sym;
            Tuple *copy = Tuple::Copy(memLeaf, MP_0);
            Tuple *repl = Tuple::ReplaceDstMemOpt(t, appear, copy);
            if (appearSym != sym) {
                repl->type = appearSym->type;
                if (KindOf(memLeaf) == 2) {
                    repl->sym = SymMakeEquiv(memLeaf->sym, appearSym->type, appearSym->size, appearSym->offset);
                } else {
                    repl->memDisp += appearSym->offset;
                }
            }
            Tuple *nextTup = t->next;
            unsigned nextPos = pos;
            while (nextTup->opcode == 0x577) {
                nextTup = nextTup->next;
                nextPos++;
            }
            if (MscIsTupCopy(nextTup, 0) &&
                KindOf(nextTup->src) == 1 &&
                (nextTup->dst->kind == 2 || nextTup->dst->kind == 6) &&
                !Tuple::CmpLeafs(nextTup->dst, memLeaf) &&
                !NColTupInRegion(region, nextPos + 1)) {
                NColCombineStoreRegion(life, region, nextPos + 1);
            }
        }
        life->flags |= 8;
    }

    for (NCOLUSE *use = region->uses; use; use = use->next) {
        CContext *tls = &tlsContext;
        __assume(tls != 0);
        unsigned pos = use->position;
        Tuple *t = tls->tuples[pos];
        if (MscIsTupCopy(t, 0) &&
            KindOf(t->src) == 1 &&
            (t->dst->kind == 2 || t->dst->kind == 6) &&
            !Tuple::CmpLeafs(t->dst, memLeaf)) {
            NColTupRemove(t, pos, 0);
        } else {
            Tuple *appear = NColFindAppearOnList(t->src, sym);
            tagSYM *appearSym = appear->sym;
            Tuple *copy = Tuple::Copy(memLeaf, MP_0);
            Tuple *repl = Tuple::ReplaceSrcMemOpt(t, appear, copy);
            if (appearSym != sym) {
                repl->type = appearSym->type;
                if (KindOf(memLeaf) == 2) {
                    repl->sym = SymMakeEquiv(memLeaf->sym, appearSym->type, appearSym->size, appearSym->offset);
                } else {
                    repl->memDisp += appearSym->offset;
                }
            }
        }
    }

    region->flags |= 8;
}

// Placed after NColDoLoadFold so linked.py bounds the hot piece separately from .text$zy.
void __fastcall MscIsTupCopyExtern(Tuple *);
__declspec(noinline) void __fastcall MscIsTupCopyClobber(Tuple *t)
{
    MscIsTupCopyExtern(t);
}
