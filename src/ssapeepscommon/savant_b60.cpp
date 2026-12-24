// Reconstructions for batch 60: PpCanPropagateForward (ssapeepscommon.obj),
// CleanSsaMdIsRedundantLoad (ssapeeps.obj) and SsaLoptRenameRval (ssa_alias.obj).

struct TupleType;
class Tuple;
struct tagSYM;
struct tagBLOCK;
struct tagBV;

// ---------------------------------------------------------------------------------------------------------------
// Types shared by the three functions.

enum TyBaseType { TYBASE_0 = 0, TYBASE_2 = 2 };
enum TyFEAlign { TYFE_0 = 0 };
enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    union {
        struct { unsigned short type; unsigned short field_2; };   // 0x00: low 12 bits: size, bits 12-16: base type
        unsigned bits;
    };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                                 // 0x08
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    char pad_b;
    tagSYM *field_c;                                    // 0x0c
    union { int field_10; tagSYM *next; };              // 0x10
    char pad_14[0x20 - 0x14];
    unsigned field_20;                                  // 0x20
    int field_24;                                       // 0x24
    int field_28;                                       // 0x28
    char pad_2c[0x44 - 0x2c];
    unsigned char field_44;                             // 0x44
};

union BitWord { unsigned __int64 bits; struct { unsigned low; unsigned high; }; };
struct tagBV { BitWord *words; };

struct tagARC {
    void *field_0;                                      // 0x00
    tagARC *next;                                       // 0x04
    tagBLOCK *child;                                    // 0x08
};

struct tagBLOCK {
    tagBLOCK *field_0;                                  // 0x00: link walked when the visit marks are cleared
    tagBLOCK *next;                                     // 0x04
    tagARC *arcs;                                       // 0x08: outgoing arcs
    char pad_c[0x18 - 0xc];
    int flags;                                          // 0x18
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0x9c - 0x24];
    tagBV *dom;                                         // 0x9c: dominator bit vector
    char pad_a0[0xb8 - 0xa0];
    unsigned bitNumber;                                 // 0xb8
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    unsigned field_14;                                  // 0x14
    union { Tuple *prev; unsigned field_18; };           // 0x18
    int field_1c;                                       // 0x1c
    unsigned field_20;                                  // 0x20
    union { void *field_24; tagSYM *inlineOp; tagSYM *sym; };  // 0x24
    union { tagSYM *reg; int field_28; };                // 0x28
    union { tagBLOCK *block; int field_2c; };            // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    Tuple *get_dst();
    Tuple *get_src();
    void set_ssa_DefNo(unsigned value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *PrependSrc(Tuple *t, Tuple *src);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static void Free(Tuple *t);
};

struct SsaState {                                       // the thread's SSA state, which starts at offset 8 of its block
    char pad_0[0x11cbc];
    int inSsaPeeps;                                     // 0x11cbc: non-zero during the SSA peephole pass
    char pad_11cc0[0x11cc8 - 0x11cc0];
    Tuple **tuples;                                     // 0x11cc8: def number -> tuple
    unsigned sets[(0x123e0 - 0x11ccc) / 4];             // 0x11ccc: symbol number -> register set
    unsigned *members;                                   // 0x123e0
};
struct ThreadBlock { char pad_0[8]; SsaState state; };
extern __declspec(thread) ThreadBlock tls_0;

extern const unsigned long long BIT_masks[];
extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern TupleType g_103e7368;

// ---------------------------------------------------------------------------------------------------------------
// Helpers of the SSA peepholes and of the SSA rename.

Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
Tuple *__fastcall ItfDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall MscIsTupCopy(Tuple *t, int arg);
int __fastcall CleanSsaProveDef1Eq2(unsigned a, unsigned b, unsigned width, unsigned bits);
int __fastcall CleanSsaProveDef1EqLeaf(unsigned def, unsigned width, unsigned val, Tuple *leaf);
unsigned __fastcall MapOpcode(unsigned opcode);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);

static __forceinline unsigned OpcodeOf(Tuple *t) { __assume(t != 0); return t->opcode; }
static __forceinline Tuple *PrevOf(Tuple *t) { __assume(t != 0); return t->prev; }
static __forceinline bool IsCallBoundary(Tuple *t) { return OpcodeOf(t) == 0x529 || OpcodeOf(t) == 0x52a; }
static __forceinline const TupleType &TypeOf(Tuple *t) { __assume(t != 0); return t->type; }
static __forceinline tagSYM *RegOf(Tuple *t) { __assume(t != 0); return t->reg; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *DstOf(Tuple *t) { __assume(t != 0); return t->dst; }
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline unsigned short WidthOf(Tuple *t) { unsigned short w = t->type.type & 0xfff; __assume(t != 0); return w; }
static __forceinline bool IsRealReg(Tuple *t) { return t->kind == 1 && t->reg && t->reg->kind == 1; }

// Whether the tuple is a register operand (or directly reads/writes one).
static __forceinline bool IsRenameReg(Tuple *t)
{
    if (t->kind == 1 && t->reg && t->reg->kind == 1)
        return true;
    if (t->kind == 6) {
        if (t->src && t->src->kind == 1 && t->src->reg && t->src->reg->kind == 1)
            return true;
        if (t->dst && t->dst->kind == 1 && t->dst->reg && t->dst->reg->kind == 1)
            return true;
    }
    return false;
}

static __forceinline int MemRefMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

// Whether the type is one of three known types, or a vector element type of at most 16 bytes.
static __forceinline bool IsShortVector(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368) ||
        (((type.bits >> 12) & 0x1f) == 0xc && (type.type & 0xfff) <= 16) ||
        (((type.bits >> 12) & 0x1f) == 0xd && (type.type & 0xfff) <= 16) ||
        (((type.bits >> 12) & 0x1f) == 0xe && (type.type & 0xfff) <= 16);
}

// @ 0x100dcb00 forced 0,2,3,4,16,17,18,19,49,50,51,52,53,62,63,71,72,73,86,87,88,89,91,90,97,101,102,106,107,103,104,108,109,92,96,93,95,64,65,66,67,68,69,70,54,60,61,55,58,56,57,59,105,1,48~,94,28,29,30,31,33,35,36,37,38,39,40,42,44,47/5,6,7,8,9,10,11,12,13,14,15,20,21,22,23,24,25,26,27,32,34,41,43,45,46,74,75,76,77,78,79,80,81,82,83,84,85,98,99,100; lines docs/forced/100dcb00.txt
int __fastcall PpCanPropagateForward(Tuple *t1, Tuple *t2, Tuple *t3)
{
    if (MemRefMask(t1))
        return 1;
    if (IsCallBoundary(t3))
        return 0;
    if (tls_0.state.inSsaPeeps == 0 && t1->kind == 1 && t1->reg && t1->reg->kind == 1) {
        unsigned base = (t1->type.bits >> 12) & 0x1f;
        if (base == 6 || base == 7)
            return 0;
        if (t1->sym->field_c->field_10 != 0)
            return 0;
        if (t1->sym->kind == 1)
            return 0;
        Tuple *def;
        if (!PpSsaFindDef(t1, &def))
            return 0;
        if (def->sym->kind == 1)
            return 0;
        if (t2->block != t3->block)
            return 0;
        return !ItfDefInRange(t2, t3->prev, t1);
    }

    // A move or conversion from a register to a register or memory operand.
    bool isRegisterStore = false;
    switch (t2->opcode) {
    case 0x151: case 0x33c:
        if (!IsShortVector(TypeOf(t2->src)) || !IsShortVector(TypeOf(t2->dst)))
            break;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if ((t2->type.type & 0xfff) >= 16)
            break;
        // fall through
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143: case 0x15e: case 0x15f:
    case 0x326: case 0x327: case 0x32a:
        isRegisterStore = KindOf(t2->src) == 1 && (KindOf(t2->dst) == 6 || KindOf(t2->dst) == 2);
        break;
    // Two groups with the same test: the original compares with 0x32a and 0x32b one by one, not as a range.
    case 0x32b: case 0x344: case 0x345:
        isRegisterStore = KindOf(t2->src) == 1 && (KindOf(t2->dst) == 6 || KindOf(t2->dst) == 2);
        break;
    }
    Tuple *from;
    if (isRegisterStore) {
        from = t2->next;
    } else if (t1->prev && t2 == t1->prev) {
        for (Tuple *dst = t2->dst; dst; dst = dst->next)
            for (Tuple *src = t2->src; src; src = src->next)
                if (ItfPartialInterf(dst, src))
                    return 0;
        from = t2->next;
    } else {
        from = t2;
    }

    tagBLOCK *const &target = t3->block;
    if (t2->block == target && !IsCallBoundary(t3)) {
        if (from != t3 && OpcodeOf(t3) != 0x51b)
            t3 = t3->prev;
        return !PpSsaDefInRange(from, t3, t1);
    }
    if (PpSsaDefInRange(from, t2->block->last, t1))
        return 0;
    if (OpcodeOf(t3) != 0x51b && !(tls_0.state.inSsaPeeps == 0 && IsRenameReg(t1)))
        t3 = t3->prev;
    if (PpSsaDefInRange(target->first, t3, t1))
        return 0;

    // Clear the visit marks of the blocks the walk may enter.
    if (tls_0.state.inSsaPeeps != 0) {
        for (tagBLOCK *b = t2->block->field_0; b; b = b->field_0)
            b->flags &= ~0x100000;
        for (tagBLOCK *later = t2->block->next; later; later = later->next) {
            unsigned bit = t2->block->bitNumber;
            if (later->dom->words[bit >> 6].bits & BIT_masks[bit & 63])
                later->flags &= ~0x100000;
        }
    } else {
        for (tagBLOCK *b = t2->block->field_0; b; b = b->field_0)
            b->flags &= ~0x100000;
    }
    t2->block->flags |= 0x100000;
    for (tagARC *arc = target->arcs; arc; arc = arc->next) {
        if (arc->child->flags & 0x100000)
            continue;
        if (!PpCanPropagateForwardStep(t1, arc->child))
            return 0;
    }
    return 1;
}

static __forceinline bool NoDef(unsigned def) { return def == -1 || def == 0; }

// Called at every use: the address then stays a lea and one pointer is kept, as in the original.
static __forceinline SsaState *State() { SsaState *state = &tls_0.state; __assume(state != 0); return state; }
static __forceinline unsigned MemberOf(unsigned def) { unsigned member = State()->members[def]; __assume(def != 0); return member; }

// Whether one of the definitions first..last-1 proves that the two definitions hold the same value.
static __forceinline bool AnyProvesEqual(Tuple *t, unsigned *defs, int first, int last, unsigned defB, unsigned defA)
{
    for (int i = first; i < last; i++) {
        if (defs[i] == -1 || defs[i] == 0)
            continue;
        if (CleanSsaProveDef1Eq2(0xfff, WidthOf(t->dst), defB, defA))
            return true;
    }
    return false;
}

// Whether one of the first 15 definitions proves that the definition holds the value of the leaf.
static __forceinline bool AnyProvesLeaf(Tuple *t, unsigned *defs, unsigned def, Tuple *const &leaf)
{
    for (int i = 0; i < 15; i++) {
        unsigned d = defs[i];
        if (d == -1 || d == 0)
            continue;
        unsigned value = MemberOf(d);
        if (CleanSsaProveDef1EqLeaf(value, WidthOf(t->dst), def, leaf))
            return true;
    }
    return false;
}

// @ 0x1013f110 open 95% regalloc: the same instructions but for a second test of the copy flag, the unread third argument of Init and ecx kept over get_dst; State() at every use gives the lea of the original
int __fastcall CleanSsaMdIsRedundantLoad(Tuple *t, tagBLOCK *block, unsigned *defs)
{
    unsigned defA;

    switch (t->opcode) {
    case 0x13b:
        if (t->dst->kind == 1 && t->src->kind == 1) {
            unsigned a = State()->sets[t->dst->reg->field_c->field_20];
            unsigned b = State()->sets[t->src->reg->field_c->field_20];
            defA = defs[a];
            unsigned defB = defs[b];
            if (NoDef(defA) || NoDef(defB))
                return 0;
            if (!AnyProvesEqual(t, defs, 0, 15, defB, defA))
                return 0;
        } else if (KindOf(SrcOf(t)) == 7 && IsRealReg(t->dst)) {
            unsigned number = t->dst->reg->field_c->field_20;
            defA = defs[State()->sets[number]];
            if (NoDef(defA))
                return 0;
            if (!AnyProvesLeaf(t, defs, defA, t->src))
                return 0;
        } else {
            if (MscIsTupCopy(t, (int)t->dst) && t->get_dst()->kind == 1)
                t->get_src();
            return 0;
        }
        break;
    case 0x2b5: {
        if (!IsRealReg(t->src) || !IsRealReg(t->src->next))
            return 0;
        tagSYM *reg = RegOf(t->src);
        if (reg != RegOf(NextOf(t->src)))
            return 0;
        unsigned number = reg->field_c->field_20;
        defA = defs[State()->sets[number]];
        if (NoDef(defA))
            return 0;
        Tuple *zero = Tuple::MakeIntConst(TupleType(TYBASE_2, WidthOf(t->dst), TYFE_0), 0);
        if (!AnyProvesLeaf(t, defs, defA, zero)) {
            Tuple::Free(zero);
            return 0;
        }
        Tuple::Free(zero);
        break;
    }
    case 0x154: case 0x159: case 0x33e: case 0x342: {
        int copy = MscIsTupCopy(t, (int)block);
        if (!copy)
            return 0;
        if (t->dst->kind == 1 && t->src->kind == 1) {
            unsigned a = State()->sets[t->dst->reg->field_c->field_20];
            unsigned b = State()->sets[t->src->reg->field_c->field_20];
            defA = defs[a];
            unsigned defB = defs[b];
            if (NoDef(defA) || NoDef(defB))
                return 0;
            if (!AnyProvesEqual(t, defs, 16, 31, defB, defA))
                return 0;
        } else {
            if (copy && t->get_dst()->kind == 1)
                t->get_src();
            return 0;
        }
        break;
    }
    default:
        return 0;
    }

    t->opcode = MapOpcode(0x53f);
    Tuple *source = Tuple::Copy(State()->tuples[defA], MEMPOOL_0);
    source->field_14 &= ~3u;
    source->set_ssa_DefNo(0);
    source->field_18 = (unsigned)State()->tuples[defA];
    SsaRemoveAllUses(t);
    Tuple::PrependSrc(t, source);
    SsaAddAllUses(t);
    return 1;
}



// ---------------------------------------------------------------------------------------------------------------
// SsaLoptRenameRval: the SSA rename of one rval.

enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };

struct tagOPTRENAME {
    int state;                                          // 0x00
    tagBLOCK *owner;                                    // 0x04
    Tuple *field_8;                                     // 0x08: the renamed tuple
    int field_c;                                        // 0x0c
    int field_10;                                       // 0x10
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

char *__fastcall getmem(unsigned fixed, unsigned size);
tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaOptCheckAssociateDef(tagOPTRENAME *def, Tuple *t, Tuple *t2, tagBLOCK *block, int kind);
int __fastcall SsaOptHshLeaf(Tuple *t);
int __fastcall SsaOptIsAliasedRenameCandidate(Tuple *t);
int __fastcall GrgIsDummyGlobreg(tagSYM *sym);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SsaOptWireRvalUse(Tuple *a, Tuple *b, int n, tagBLOCK *block, tagOPTRENAME *ren);

struct RenameSymbol {
    RenameSymbol *next;
    int hash;
    tagSYM *sym;
};
extern __declspec(thread) tagOPTRENAME **tls_11460;
extern __declspec(thread) tagOPTRENAME **tls_11464;
extern __declspec(thread) tagOPTRENAME **tls_11468;
extern __declspec(thread) RenameSymbol **tls_11490;
extern __declspec(thread) int tls_114a0;
extern __declspec(thread) int tls_114b8;

static __forceinline bool UnaliasedRval(Tuple *leaf)
{
    if (NoCodeGenPass)
        return leaf->kind == 1 || (leaf->kind == 2 && (leaf->sym->field_44 & 4));
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *s = leaf->sym;
    return !s->field_c->next &&
        (s->kind == 4 || s->kind == 3 || s->kind == 5 || s->kind == 6) &&
        !((s->field_9 & 2) && (s->field_a & 0x80));
}

static __forceinline bool Dominates(tagBLOCK *def, tagBLOCK *block)
{
    unsigned bit = def->bitNumber;
    return (block->dom->words[bit >> 6].bits & BIT_masks[bit & 63]) != 0;
}

// Recover the index of a covering definition by owner bucket, keying on the
// owner itself when the associate set is active.
static __forceinline int RenameHash(tagSYM *part)
{
    unsigned bucket = part->field_c->field_20 % 0xd3;
    for (RenameSymbol *entry = tls_11490[bucket]; entry; entry = entry->next) {
        if (tls_114b8) {
            if (part->field_c->field_20 != entry->sym->field_20 || part->field_c->kind != entry->sym->kind)
                continue;
        } else if (part->field_20 != entry->sym->field_20 || part->kind != entry->sym->kind)
            continue;
        return entry->hash;
    }
    RenameSymbol *entry = (RenameSymbol *)getmem(0x17, sizeof(RenameSymbol));
    entry->hash = ++tls_114a0;
    entry->sym = tls_114b8 ? part->field_c : part;
    entry->next = tls_11490[bucket];
    tls_11490[bucket] = entry;
    return tls_114a0;
}

// @ 0x1005d060 open 79% regalloc: frame size now agrees but the class and instruction use different registers and the alias checks and bucket misses need the profile split
void __fastcall SsaLoptRenameRval(Tuple *t1, Tuple *t2, tagBLOCK *block, SSACLASS cls)
{
    tagOPTRENAME *ren;
    int hash;
    int push;
    if (cls == SSACLASS_ONE || cls == SSACLASS_TWO)
        push = 1;
    else
        push = 0;
    if (t1->field_18 != 0 || (t1->field_14 & 3) != 0)
        return;

    switch (t2->opcode) {
    case 0x16d: {
        Tuple *src = t2->src;
        Tuple *n = src->next;
        if (n->kind != 7 || t1 != src)
            break;
        if (n->field_28 == -1 && n->field_2c == -1)
            return;
        unsigned short w = t2->type.type & 0xfff;
        if (w == 4 && n->field_28 == -1 && n->field_2c == 0)
            return;
        if (w == 2 && n->field_28 == 0xffff && n->field_2c == 0)
            return;
        break;
    }
    case 0x1ff: case 0x21b: case 0x2b5: case 0x2b6: case 0x2b7:
    case 0x3cc: case 0x3e8: case 0x3e9: {
        Tuple *src = t2->src;
        if (src->kind != 1 || !src->reg || src->reg->kind != 1)
            break;
        Tuple *n = src->next;
        if (n->kind != 1 || !n->reg || n->reg->kind != 1)
            break;
        if (src->reg->field_20 != n->reg->field_20)
            break;
        if (t1 == src || t1 == src->next)
            return;
        break;
    }
    }

    unsigned indirect = (1u << t1->kind) & 0x60;
    if (indirect) {
        if (cls == SSACLASS_TWO) {
            if (t1->src)
                SsaLoptRenameRval(t1->src, t2, block, SSACLASS_TWO);
            if (t1->dst)
                SsaLoptRenameRval(t1->dst, t2, block, SSACLASS_TWO);
        } else {
            if (t1->src && SsaOptIsAliasedRenameCandidate(t1->src))
                SsaLoptRenameRval(t1->src, t2, block, cls);
            if (t1->dst && SsaOptIsAliasedRenameCandidate(t1->dst))
                SsaLoptRenameRval(t1->dst, t2, block, cls);
        }
    }

    hash = SsaOptHshLeaf(t1);
    tagOPTRENAME **table;
    if (UnaliasedRval(t1))
        table = tls_11464;
    else if ((t1->flags & 1) || t1->kind == 5)
        table = tls_11468;
    else
        table = tls_11460;
    ren = table[hash];
    if (ren && ren->state != 3) {
        Tuple *def = ren->field_8;
        if ((def->field_14 & 3) == 2 && def->prev->opcode == 0x529 && push)
            SsaOptPushDefRename(t2, SSA_CONTEXT_ONE, t1, hash, block);
        if (!Dominates(ren->owner, block)) {
            if ((t1->field_14 & 3) != 1)
                SsaOptPushDefRename(t2, SSA_CONTEXT_ONE, t1, hash, block);
            return;
        }
        if (tls_114b8)
            ren = SsaOptCheckAssociateDef(ren, t1, t2, block, hash);
        if (ren && Dominates(ren->owner, block) && t1->prev != ren->field_8) {
            t1->prev = ren->field_8;
            ++ren->field_10;
        }
        return;
    }
    if (UnaliasedRval(t1)) {
        tagSYM *sym;
        if (t1->kind == 2 || (t1->kind == 1 && t1->reg && t1->reg->kind == 2 && GrgIsDummyGlobreg(t1->reg)))
            sym = t1->sym;
        else
            sym = t1->reg ? t1->reg : t1->sym;
        for (tagSYM *part = sym->field_c; part; part = part->next) {
            if (part->field_28 > sym->field_28 ||
                part->field_24 + part->field_28 < sym->field_24 + sym->field_28)
                continue;
            int index = RenameHash(part);
            tagOPTRENAME *cover = tls_11464[index];
            if (cover && cover->state != 3 && FbvTestBit(block->dom, cover->owner->bitNumber)) {
                SsaOptWireRvalUse(t1, t2, index, block, cover);
                return;
            }
        }
    }
    if (push)
        SsaOptPushDefRename(t2, SSA_CONTEXT_ONE, t1, hash, block);
}
