// PpCanPropagateForward (ssapeepscommon.obj) and SsaLoptRenameRval (ssa_alias.obj).

struct TupleType;
class Tuple;
struct tagSYM;
struct tagBLOCK;
struct tagBV;

// ---------------------------------------------------------------------------------------------------------------
// Types shared by the two functions.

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
    union { __int64 value; struct { int valueLow; int valueHigh; }; struct { tagSYM *reg; union { tagBLOCK *block; int field_2c; }; }; };  // 0x28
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
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;

// ---------------------------------------------------------------------------------------------------------------
// Helpers of the SSA peepholes and of the SSA rename.

Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
Tuple *__fastcall ItfDefInRange(Tuple *a, Tuple *b, Tuple *c);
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

static __forceinline bool IsRegister(Tuple *t) { return KindOf(t) == 1 && t->reg && t->reg->kind == 1; }
static __forceinline unsigned short SizeOf(Tuple *t) { return (unsigned short)(t->type.bits & 0xfff); }
static __forceinline __int64 ValueOf(Tuple *t) { return t->value; }
static __forceinline int IsIndirect(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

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

// The same test as UnaliasedRval; the original compares the kinds in another order here.
static __forceinline bool UnaliasedLeaf(Tuple *leaf)
{
    if (NoCodeGenPass)
        return leaf->kind == 1 || (leaf->kind == 2 && (leaf->sym->field_44 & 4));
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *s = leaf->sym;
    return !s->field_c->next &&
        (s->kind == 4 || s->kind == 5 || s->kind == 3 || s->kind == 6) &&
        !((s->field_9 & 2) && (s->field_a & 0x80));
}

static __forceinline bool Dominates(tagBLOCK *def, tagBLOCK *block)
{
    unsigned bit = def->bitNumber;
    return (block->dom->words[bit >> 6].bits & BIT_masks[bit & 63]) != 0;
}

// Recover the index of a covering definition by owner bucket, keying on the
// owner itself when the associate set is active.
static __forceinline tagSYM *OwnerOf(tagSYM *part) { __assume(part != 0); return part->field_c; }
static __forceinline tagSYM *SymOf(RenameSymbol *entry) { __assume(entry != 0); return entry->sym; }
static __forceinline int RenameHash(tagSYM *part)
{
    unsigned bucket = part->field_c->field_20 % 0xd3;
    for (RenameSymbol *entry = tls_11490[bucket]; entry; entry = entry->next) {
        int byOwner = tls_114b8;
        tagSYM *owner = SymOf(entry);
        if (byOwner) {
            if (OwnerOf(part)->field_20 != owner->field_20 || part->field_c->kind != entry->sym->kind)
                continue;
        } else if (part->field_20 != SymOf(entry)->field_20 || part->kind != SymOf(entry)->kind)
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

static __forceinline unsigned NumberOf(tagSYM *s)
{
    unsigned number = s->field_20;
    __assume(s != 0);
    return number;
}

// @ 0x1005d060 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,92,88,93,89,90,91,26,27,28,29,30,31,32,33,34,35,59,60,61,62,63,64,65,66,67,36,37,38,39,85,86,40,41,53,54,55,56,57,58,75,76,77,78,79,80,81,82,83,84,42,43,44,100,101,102,103,96,97,45,94,95,46,47,48,49,50,51,52,73,74,104,105,106,107,98,99,87,68,69,70,71,72,108,109,110,118,119,111,112,113,114,115,116,117/120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147; lines docs/forced/1005d060.txt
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
    case 0x16d:
        if (KindOf(NextOf(t2->src)) != 7 || t1 != t2->src)
            break;
        if (NextOf(t2->src)->valueLow == -1 && NextOf(t2->src)->valueHigh == -1)
            return;
        if (4 == SizeOf(t2) && ValueOf(NextOf(t2->src)) == 0xffffffff)
            return;
        if (2 == SizeOf(t2) && ValueOf(NextOf(t2->src)) == 0xffff)
            return;
        break;
    case 0x1ff: case 0x21b: case 0x2b5: case 0x2b6: case 0x2b7:
    case 0x3cc: case 0x3e8: case 0x3e9:
        if (!IsRegister(t2->src) || !IsRegister(NextOf(t2->src)))
            break;
        if (NumberOf(RegOf(t2->src)) != NumberOf(RegOf(NextOf(t2->src))))
            break;
        if (t1 == t2->src || t1 == NextOf(t2->src))
            return;
        break;
    }

    if (IsIndirect(t1)) {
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
    if (UnaliasedLeaf(t1)) {
        tagSYM *sym;
        if (t1->kind == 2 || (t1->kind == 1 && t1->reg && t1->reg->kind == 2 && GrgIsDummyGlobreg(t1->reg)))
            sym = t1->sym;
        else
            sym = t1->reg ? t1->reg : t1->sym;
        for (tagSYM *part = sym->field_c; part; part = part->next) {
            if (part->field_28 > sym->field_28)
                continue;
            int partEnd = part->field_24 + part->field_28;
            int symEnd = sym->field_24 + sym->field_28;
            if (partEnd < symEnd)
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
