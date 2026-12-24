// build: ltcg
// The PAS index for dereferencing a symbol, keyed by its reaching definitions.
struct tagSYMBOL;
struct tagBLOCK;
enum tagMEMPOOL { MEMPOOL_SETS = 9 };
struct tagBV {
    tagBV *next;            // 0x00: of a free list
    char pool;              // 0x04
};
#pragma pack(push, 4)
typedef unsigned __int64 BitWord;
struct tagSBV {
    tagSBV *next;           // 0x00
    BitWord bits;           // 0x04
};
#pragma pack(pop)
struct tagSBVNEXTPOS { int field_0[3]; };
struct tagPASRDLIST {
    tagPASRDLIST *next;     // 0x00
    unsigned pas;           // 0x04
    tagBV *defs;            // 0x08
    tagBLOCK *blk;          // 0x0c
    char pad_10[4];
    unsigned flags;         // 0x14
};
struct tagPASINFO {
    tagBV *defs;            // 0x00
    char pad_4[4];
    tagPASRDLIST *pairs;    // 0x08
};
struct tagSYM {
    unsigned field_0;       // 0x00
    tagSYMBOL *fe;          // 0x04
    unsigned char kind;     // 0x08
    unsigned char flags;    // 0x09
    char pad_a[2];
    tagSYM *base;           // 0x0c
    tagSYM *sibling;        // 0x10
    char pad_14[0x10];
    int size;               // 0x24
    int offset;             // 0x28
    char pad_2c[8];
    tagSYM *next;    // 0x34
    tagPASINFO *info;       // 0x38
};
struct CopySource {
    char pad_0[0xc];
    unsigned char kind;     // 0x0c
    char pad_d[0x17];
    tagSYM *sym;            // 0x24
};
struct CopyTuple {
    char pad_0[8];
    unsigned opcode;        // 0x08
    char pad_c[0x24];
    CopySource *src;        // 0x30
};
struct DefEntry {
    char pad_0[8];
    tagBV *defs;            // 0x08
    char pad_c[4];
    CopyTuple *tuple;       // 0x10
    char pad_14[4];
};
struct InterfState {
    char pad_0[0xebd8];
    unsigned worstPasIndex;        // 0xebd8
    char pad_ebdc[0xec20 - 0xebdc];
    DefEntry *definitions;         // 0xec20
    char pad_ec24[0xec40 - 0xec24];
    unsigned nextPasIndex;         // 0xec40
    char pad_ec44[0x10];
    tagSYM *genericTmpSym;         // 0xec54
    char pad_ec58[0x98];
    tagBV *pasNodes;               // 0xecf0
};
struct ThreadBlock {
    char pad_0[8];
    InterfState state;
};
struct FreeVectors {
    char pad_0[0x5c8];
    tagBV *byPool[16];             // 0x5c8: free bit vectors by pool
};
__declspec(thread) union {
    ThreadBlock block;
    FreeVectors freeVectors;
} tls_0;

// The __assume keeps the address a value of its own, which the original computes once and keeps on the stack.
static __forceinline InterfState *State()
{
    InterfState *state = &tls_0.block.state;
    __assume(state != 0);
    return state;
}

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void __fastcall SbvFreeList(tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
int __fastcall ItfSameValue(tagPASRDLIST *, tagBLOCK *, tagBV *, int);

// The body of the function in getcopy.cpp, kept a call: the whole-program build sees that it does not keep `out`.
// So `from`, whose address it gets, shares its stack slot with values that are done with before the call.
__declspec(noinline) tagBV *__fastcall GetCopy(tagSYM **out, int index)
{
    DefEntry *entry = &tls_0.block.state.definitions[index];
    if (entry->defs) {
        CopyTuple *copy = entry->tuple;
        if (copy && copy->opcode == 0x510 && copy->src->kind == 2 && (copy->src->sym->flags & 8)) {
            *out = copy->src->sym;
            return entry->defs;
        }
    }
    return 0;
}

int __fastcall WpaSymIsUserRestrict(tagSYM *);
int __fastcall WpaSymCanBeRestrict(tagSYM *);
unsigned __fastcall SSGetIsWpaNoRestrict(tagSYMBOL *);
char *__fastcall getmem(unsigned pool, unsigned size);
extern const BitWord BIT_masks[];

tagPASRDLIST *__fastcall NewIndexDefsPair(unsigned, tagBV *, tagBLOCK *, tagPASRDLIST *, int);

static __forceinline tagBV *SbvCreate(int pool)
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)pool);
    bv->pool = pool;
    return bv;
}

static __forceinline void SbvFree(tagBV *bv)
{
    SbvFreeList(bv);
    int pool = bv->pool;
    bv->next = tls_0.freeVectors.byPool[pool];
    tls_0.freeVectors.byPool[pool] = bv;
}

static __forceinline tagBV *SbvClone(tagBV *from)
{
    tagBV *bv = SbvCreate(from->pool);
    SbvCopy(bv, from);
    return bv;
}

static __forceinline int SymOverlaps(tagSYM *a, tagSYM *b)
{
    return a == b || a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

// The definitions of a symbol, and of those that overlap it, that are in reaching.
static __forceinline tagBV *SymReachingDefs(tagSYM *s, tagBV *reaching)
{
    tagBV *all = SbvCreate(9);
    for (tagSYM *other = s->base; other; other = other->sibling) {
        if (SymOverlaps(s, other)) {
            tagBV *defs = SbvClone(other->info->defs);
            SbvAnd(defs, reaching);
            SbvOr(all, defs);
            SbvFree(defs);
        }
    }
    return all;
}

static __forceinline tagPASRDLIST *FindIndexDefsPair(tagSYM *s, tagBLOCK *blk, tagBV *defs, int multiple)
{
    tagPASRDLIST *p;
    for (p = s->info->pairs; p; p = p->next)
        if (ItfSameValue(p, blk, defs, multiple))
            break;
    return p;
}

static __forceinline tagPASRDLIST *MakeIndexDefsPair(unsigned pas, tagBV *defs, tagBLOCK *blk, tagPASRDLIST *next,
                                                     int flag)
{
    tagPASRDLIST *p = (tagPASRDLIST *)getmem(8, sizeof(tagPASRDLIST));
    p->next = next;
    p->pas = pas;
    p->defs = defs;
    p->blk = blk;
    if (flag)
        p->flags |= 1;
    return p;
}

// A pointer parameter marked restrict by the user or the whole-program pass.
static __forceinline int ItfIsRestrict(tagSYM *s)
{
    if (WpaSymIsUserRestrict(s))
        return 1;
    if (!WpaSymCanBeRestrict(s))
        return 0;
    if (SSGetIsWpaNoRestrict(s->base->fe))
        return 0;
    return 1;
}

// @ 0x100d3340 forced 0,1,2,3,14,20,15,16,17,4,5,6,7,8,9,28,29,23,24,25,26,27,10,11,12,13,40,41,42,32,33,34,35,36,37,39,43,44,45,46,47,48,49,50,30,31,21,51,52,53,54,22,38,57,55,56,18,19~,59,58; frame align pad; speed off; counts entry=10000000 fill @1=7530742 @2=7589372 @5=5630375 @6=14233036 @7=4478850 @8=8976 @23=561373 @24=9438627 L12#1=9438627/1359350 @21=8158597 @22=3051691 L18#1=9419750/18877 @3=2898304 @4=6687887 L29#1=506602/2457084 L29#2=4914/2452170 L29#4=206712/2161234 L30#1=5514/2751460 L31#1=586355/2165105 L21#1=194918/6456064 L22#1=12912/6443152 @107=39937 @108=166775 L40#1=166775/43450 @105=123325 @106=43450 L46#1=166441/334 L52#1=33214/110715 L49#1=14393/22512; conv ?SbvCreateFrom@@YIPAUtagBV@@PAU1@@Z align; reg _p$1#2 ecx; spill _many$1#2
unsigned __fastcall GetDerefIndex(tagSYM *s, tagBV *rd, tagBV *bv, tagBLOCK *blk, int flag, int *isNew)
{
    unsigned def = -1;
    int manyCopied = 0;
    tagSBVNEXTPOS it;
    unsigned n;
    if (isNew)
        *isNew = 0;
    if (!rd)
        rd = SymReachingDefs(s, bv);
    int many = 0;
    for (n = SbvNextEx(rd, &it); n != -1; n = SbvNextEx(0, &it)) {
        if (def != -1) {
            many = 1;
            break;
        }
        def = n;
    }
    if (def == -1)
        return 6;
    tagPASRDLIST *p = FindIndexDefsPair(s, blk, rd, many);
    if (p) {
        if (rd)
            SbvFree(rd);
        return p->pas;
    }
    unsigned pas;
    tagSYM *from;
    tagBV *copy;
    if (many || s == State()->genericTmpSym || ItfIsRestrict(s) || (copy = GetCopy(&from, def)) == 0) {
        if (State()->nextPasIndex < 0x17b8) {
            if (isNew)
                *isNew = 1;
            pas = State()->nextPasIndex++;
        } else {
            State()->worstPasIndex = pas = 1;
        }
    } else {
        int copied = -1;
        for (n = SbvNextEx(copy, &it); n != -1; n = SbvNextEx(0, &it)) {
            if (copied != -1) {
                manyCopied = 1;
                break;
            }
            copied = n;
        }
        if (copied == -1)
            return 6;
        p = FindIndexDefsPair(from, blk, copy, manyCopied);
        if (p) {
            pas = p->pas;
        } else {
            if (isNew)
                *isNew = 1;
            pas = State()->nextPasIndex++;
            from->info->pairs = NewIndexDefsPair(pas, SbvCreateFrom(copy), blk, from->info->pairs, flag);
        }
    }
    s->info->pairs = MakeIndexDefsPair(pas, rd, blk, s->info->pairs, flag);
    tagSBV *node = SbvGetOrAddNode(State()->pasNodes, pas);
    node->bits |= BIT_masks[pas & 63];
    return pas;
}
