// build: ltcg
// GoptRangeCmpFold: two compares of one value against the same label fold into a range check (globopt.obj).
// Follows the 2005 source of the same function (MSVC-2005-Decomp/c2/globopt.c) with the 2012 names and the
// 2012 additions: the type is rebuilt with Init, the operands are swapped with SwapSrcs, and the profile
// counts of the second branch are read through the pointer at +0x28.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
    char field_35[2];
    class Tuple *label;                             // 0x37
};
#pragma pack(pop)

struct tagSYM {
    char field_0[0x18];
    class Tuple *def;                               // 0x18
};

enum TyBaseType { TY_UNSIGNED = 2 };
enum TyFEAlign { TY_ALIGN_0 = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                                  // bits 12..16: the base type, 0..11: the size
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
};

// The counts of a branch, from the profile.
struct ProbeInfo {
    char field_0[0x20];
    __int64 taken;                                  // 0x20
    __int64 notTaken;                               // 0x28
};

struct tagBLOCK;
struct tagFUNC;

enum {
    TK_ICONST = 7,
    TK_BRANCH = 0x11,
    OPCMP = 0x53d,
    OPSUB = 0x52d,
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char cc : 5;                           // 0x0f: the condition code of a branch
    unsigned char ccUnsigned : 1;
    unsigned char field_f : 2;
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    int field_20;                                   // 0x20
    union {
        tagSYM *sym;                                // 0x24
        tagSYMBOL *symbol;
    };
    union {
        void *field_28;
        __int64 value;                              // 0x28: an integer constant's value
        ProbeInfo *probe;                           //         a branch's profile counts
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *nw);
    static void SwapSrcs(Tuple *t);
    static void Remove(Tuple *t, int);
    static void RemoveBranch(Tuple *t);
    static tagBLOCK *FindBlock(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
};

// Here for the register it leaves alone.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == 0x19)
            break;
        t = t->next;
    } while (t);
    return (tagBLOCK *)t->field_28;
}

struct ThreadState {
    char field_100[0x1073c - 0x100];
    int foldMode;                                   // 0x1073c: 1 no folding, 2 profile-guided
};
extern __declspec(thread) ThreadState tls_100;
extern const unsigned char TupCCReverse[];

void GoptDeleteFlowArc(tagBLOCK *src, tagBLOCK *dst, tagFUNC *func, int flag);
void GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b, unsigned char c, unsigned char d);
void PogoFixCBranch(Tuple *t, unsigned char cc);
int ItfKilledInRange(Tuple *first, Tuple *last, Tuple *value);

// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
// Whether the value a compare sets has one definition.
static __forceinline bool HasDef(Tuple *t)
{
    Tuple *dst = t->dst;
    return dst && IsSymLeaf(dst) && dst->sym->def;
}
static __forceinline unsigned long Opcode(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}
static __forceinline bool IsAssertion(Tuple *t)
{
    return Opcode(t) >= 0x53f && Opcode(t) <= 0x544;
}
static __forceinline Tuple *NextLabelOrInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if ((t->flags & 1) || t->kind == 0x1a)
            return t;
    return 0;
}

// @ 0x10155b40 forced 0,1,2,3,4,5,7,8,9,10,11,16,17,19,20,21,23,24,22,26,27,29,74,75,28,30,31,32,33,34,37,38,39,40,41,42,43,45,46,47,48,49,50,51,52,54,55,56,6,18,35,36,44,59,60,63,64,65,66,67,68,70,72,73,25,61,62,53,69,57,58/12,13,14,15,71; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _s$1 ecx; reg _c2$2#1 eax; reg _c2$1#3 ecx; reg _next2$1#1 edx; reg _next2$1#2 ecx; prio _k2$1 last; reg _k2$1#1 ecx; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
int GoptRangeCmpFold(Tuple *cmp, tagFUNC *f)
{
    if (tls_100.foldMode == 1)
        return 0;
    if (cmp->opcode != OPCMP || !HasDef(cmp))
        return 0;

    Tuple *s = cmp->src;
    Tuple *x = s->next;
    Tuple *k;
    int swapped;
    __int64 c1;
    if (s->kind == TK_ICONST) {
        c1 = s->value;
        k = s;
        swapped = 1;
    } else {
        if (x->kind != TK_ICONST)
            return 0;
        c1 = x->value;
        k = x;
        x = s;
        swapped = 0;
    }

    Tuple *br1 = Tuple::FindUseSym(cmp, cmp->dst->sym, 0);
    if (!br1 || br1->kind != TK_BRANCH)
        return 0;
    ProbeInfo *probe;
    if (tls_100.foldMode == 2) {
        probe = br1->probe;
        if (probe->taken > probe->notTaken)
            return 0;
    }
    unsigned char cc1 = swapped ? TupCCReverse[br1->cc] : br1->cc;
    Tuple *lab1 = br1->src->symbol->label;
    if (!lab1)
        return 0;

    Tuple *cmp2 = br1;
    do {
        cmp2 = NextLabelOrInstr(cmp2);
    } while (cmp2 && IsAssertion(cmp2));
    if (!cmp2 || Opcode(cmp2) != OPCMP || cmp->type.bits != cmp2->type.bits || !HasDef(cmp2))
        return 0;

    Tuple *s2 = cmp2->src;
    Tuple *next2 = s2->next;
    Tuple *k2;
    int swapped2;
    if (s2->kind == TK_ICONST) {
        if (Tuple::CmpLeafs(next2, x))
            return 0;
        k2 = s2;
        swapped2 = 1;
    } else {
        if (next2->kind != TK_ICONST || Tuple::CmpLeafs(s2, x))
            return 0;
        k2 = next2;
        swapped2 = 0;
    }
    __int64 c2 = k2->value;
    if (ItfKilledInRange(cmp, cmp2, x))
        return 0;
    Tuple *br2 = Tuple::FindUse(cmp2, 0);
    if (!br2 || br2->kind != TK_BRANCH)
        return 0;
    unsigned char cc2 = swapped2 ? TupCCReverse[br2->cc] : br2->cc;
    Tuple *lab2 = br2->src->symbol->label;
    if (!lab2 || lab1 != lab2)
        return 0;

    __int64 lo, hi;
    switch (cc1) {
    case 5:                                         // x <= c1
        c1++;
    case 3:                                         // x < c1
        switch (cc2) {
        case 6:                                     // x >= c2
            c2--;
        case 4:                                     // x > c2
            break;
        default:
            return 0;
        }
        lo = c1;
        hi = c2;
        break;
    case 6:                                         // x >= c1
        c1--;
    case 4:                                         // x > c1
        switch (cc2) {
        case 5:                                     // x <= c2
            c2++;
        case 3:                                     // x < c2
            break;
        default:
            return 0;
        }
        lo = c2;
        hi = c1;
        break;
    default:
        return 0;
    }
    if (lo > hi)
        return 0;

    Tuple *sub = Tuple::MakeTmpBinary(OPSUB, x->type, x, Tuple::MakeIntConst(x->type, lo), Tuple::InsertBefore, cmp);
    Tuple::ReplaceSrc(cmp, x, sub->dst);
    k->value = hi - lo;
    if (swapped)
        Tuple::SwapSrcs(cmp);
    if (tls_100.foldMode == 2) {
        ProbeInfo *probe2 = br2->probe;
        probe->taken += probe2->taken;
        probe->notTaken = probe2->notTaken;
        PogoFixCBranch(br1, 4);
    }
    cmp->type = TupleType(TY_UNSIGNED, (unsigned short)cmp->type.bits & 0xfff, TY_ALIGN_0);
    br1->cc = 4;                                    // above
    GoptDeleteFlowArc(Tuple::FindBlock(br2), Tuple::FindBlock(lab2), f, 0);
    Tuple::Remove(cmp2, 0);
    Tuple::RemoveBranch(br2);
    GoptRehashLexicalHelper(cmp, 0, 0, 0, 0);
    GoptRehashLexicalHelper(sub, 0, 0, 0, 0);
    return 1;
}
