// build: ltcg /O2
// The driver of the lowering: every instruction of a function, last to first, then the legalization and the
// condition codes.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;
struct tagFUNC;
enum tagMEMPOOL { MEMPOOL_9 = 9 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType &operator=(const TupleType &other) { bits = other.bits; return *this; }
    __forceinline unsigned Base() const { return bits >> 12 & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
    char field_35[6];
    unsigned flags_3b;
};
#pragma pack(pop)
// A symbol, or a register.
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYM *root;                                   // 0x0c
    int field_10;                                   // 0x10
    int field_14;
    Tuple *def;                                     // 0x18: its one definition
    char field_1c[8];
    int size;                                       // 0x24
    int offset;                                     // 0x28: in its root
};

class Tuple {
public:
    int vtable;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind, flags;                      // 0x0c, 0x0d
    unsigned char field_e, condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short symbolTag;                       // 0x22: the key of a symbol, or 0xffff
    union { tagSYM *sym; tagSYMBOL *symbol; };      // 0x24
    tagSYM *reg;                                    // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *ReassociateSymbolTagSearchBackward(Tuple *t, tagSYM *sym, tagSYM *tag);
    static void Remove(Tuple *t, int);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *firstTuple;                              // 0x1c
    Tuple *lastTuple;                               // 0x20
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct RegionItem { char field_0[0x14]; unsigned char flags; };
struct RegionList { RegionItem *item; RegionList *next; };
struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    char field_4[4];
    tagFLOWGRAPH *graph;                            // 0x08
    char field_c[0x24];
    RegionList *regions;                            // 0x30
    char field_34[0x14];
    int firstLine;                                  // 0x48
    char field_4c[0x98];
    unsigned flags_e4;
    unsigned flags_e8;
};
struct tagMOD { char field_0[0x394]; unsigned flags_394; };
struct tagBV { tagBV *next; signed char pool; };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa6fc;

// The thread's state, from offset 8 of its block.
struct LowerState {
    char field_8[0x5c8 - 8];
    tagBV *freeSets[(0x850 - 0x5c8) / 4];           // 0x5c8: free bit vectors, by pool
    tagMOD *module;                                 // 0x850
    char field_854[0xdcb0 - 0x854];
    int line;                                       // 0xdcb0: the current line
    char field_dcb4[8];
    int lineInFunction;                             // 0xdcbc
    char field_dcc0[0xdcdc - 0xdcc0];
    int field_dcdc;                                 // 0xdcdc
    char field_dce0[0xdcf4 - 0xdce0];
    int managed;                                    // 0xdcf4
    char field_dcf8[0xed60 - 0xdcf8];
    tagBV *set_ed60;                                // 0xed60
    tagBV *set_ed64;                                // 0xed64
    char field_ed68[0x1073c - 0xed68];
    int field_1073c;                                // 0x1073c
    char field_10740[0x116a8 - 0x10740];
    int realConstants;                              // 0x116a8: real constants other than zero seen
    int field_116ac;                                // 0x116ac
    int field_116b0;                                // 0x116b0
    int field_116b4;                                // 0x116b4
    int field_116b8;                                // 0x116b8
};
struct ThreadBlock {
    char field_0[8];
    LowerState state;                               // 0x8
};
__declspec(thread) ThreadBlock tls_block;

tagBV *BvAllocPbv(tagMEMPOOL pool);
// A stand-in for bitvect.obj's (0x100d7150): its body tells the link that it leaves ecx alone.
__declspec(noinline) void SbvFreeList(tagBV *bv)
{
    if (bv->next) {
        tls_block.state.freeSets[bv->pool] = bv->next;
        bv->next = 0;
    }
}
void freemem(tagMEMPOOL pool);
void FgBuildFlowGraphMinimal(tagFUNC *func, bool);
void RgnPropagateRegionsThruFlowGraph(tagFUNC *func);
void PogoPreLower(tagFUNC *func);
void LoTurnFloatIntoInt(tagFUNC *func);
void MscAssignWarning(Tuple *dst, __int64 size);
int LoTrulySmallMB(Tuple *t);
void SymSetSyDef(tagSYM *sym, Tuple *def);
tagSYM *SymKeyToSym(unsigned long key);
Tuple *LoLowerTuple(Tuple *t);
void LoLegalize(Tuple *t);
void CCSetUse(Tuple *t);

static __forceinline tagBV *NewSbv(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

// The two sets are freed alike, but the original adds the 8 of the state's own offset at each use for the first one.
static __forceinline LowerState *State()
{
    LowerState *state = &tls_block.state;
    __assume(state != 0);
    return state;
}

static __forceinline void FreeFirstSbv(tagBV *bv)
{
    if (bv) {
        SbvFreeList(bv);
        int pool = bv->pool;
        bv->next = State()->freeSets[pool];
        State()->freeSets[pool] = bv;
    }
}

static __forceinline void FreeSbv(tagBV *bv)
{
    if (bv) {
        SbvFreeList(bv);
        int pool = bv->pool;
        bv->next = tls_block.state.freeSets[pool];
        tls_block.state.freeSets[pool] = bv;
    }
}

// The assumption keeps the mask a value (and eax, 6), as in the original.
static __forceinline unsigned KindIn(unsigned char kind, unsigned kinds)
{
    unsigned mask = 1u << kind & kinds;
    __assume(mask <= kinds);
    return mask;
}

static __forceinline unsigned Bit(unsigned bits, int n)
{
    unsigned bit = bits >> n & 1;
    __assume(bit <= 1);
    return bit;
}

static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(line <= 0xffff);
    return line;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_block.state.lineInFunction = LineOf(t);
    _ReadWriteBarrier();                            // the original reads the line a second time
    unsigned short number = t->line;
    if (number)
        tls_block.state.line = number + func->firstLine;
}

static __forceinline bool SymOverlap(tagSYM *a, tagSYM *b)
{
    if (a->root != b->root)
        return false;
    return a == b || a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

// An operand whose definition is kept with its symbol: after the lowering that is no longer true.
static __forceinline void ForgetDef(Tuple *src)
{
    unsigned char kind = src->kind;
    if (!KindIn(kind, 6))
        return;
    tagSYM *sym = src->sym;
    if (!sym->def)
        return;
    if (src->type.bits == g_103fa6fc.bits)
        return;
    if ((src->type.Base() == 6 || src->type.Base() == 7) && !LoTrulySmallMB(src))
        return;
    Tuple *def = sym->def;
    if (def->opcode == 0x50d || def->opcode == 0x524)
        return;
    if (kind == 1 && src->reg && src->reg->kind != kind) {
        Tuple *other;
        for (other = def->dst; other; other = other->next)
            if (KindIn(other->kind, 6) && SymOverlap(other->sym, sym))
                break;
        other->reg = 0;
        src->reg = 0;
    }
    if (sym->root->field_10)
        SymSetSyDef(sym, 0);
    else
        sym->def = 0;
}

static __forceinline tagSYM *TagSym(Tuple *t)
{
    unsigned long key = t->symbolTag;
    if (key == 0 || key == 0xffff)
        return 0;
    return SymKeyToSym(key);
}

static __forceinline tagSYMBOL *SymbolOf(Tuple *t)
{
    if (t->kind == 4)
        return t->symbol;
    if (KindIn(t->kind, 0x1e)) {
        tagSYMBOL *symbol = t->sym->root->symbol;
        if (symbol && Bit(symbol->flags_3b, 10))
            return symbol;
    }
    return 0;
}

// @ 0x10144c70 forced 0,68,69,88,89,106,2,70,85,86,87,71,82,83,3,4,5,6,7,8,9,10,16,18,19,23,24,25,36,37,39,20,21,31,33,34,35,29,30,12,13,14,56,74,92,93,94,57,59,15,60,61,76,77,78,62,63,64,65,66,67,22,28,40,41,42,46,50,51,52,53,54,55,95,47,49,17,32,45,79,98,113,99,100,101,102,110,111,43,44,11,80,103,104,105,112~,1,72,73,90,91,107,48,108,109,114,115,96,97,26,27,38,75,58/81,84; lines docs/forced/10144c70.txt
void Lower(tagFUNC *func)
{
    tls_block.state.field_116b0 = 0;
    tls_block.state.field_116ac = 0;
    tls_block.state.field_116b4 = 0;
    tls_block.state.realConstants = 0;
    tls_block.state.field_116b8 =
        tls_block.state.module->flags_394 & 0x8000000 || tls_block.state.field_dcdc || RTC_GZFlag.value;
    tls_block.state.set_ed60 = NewSbv(MEMPOOL_9);
    tls_block.state.set_ed64 = NewSbv(MEMPOOL_9);

    if (!(func->flags_e4 & 0x80000)) {
        for (RegionList *list = func->regions; list; list = list->next) {
            if (list->item->flags & 1) {
                FgBuildFlowGraphMinimal(func, false);
                RgnPropagateRegionsThruFlowGraph(func);
                break;
            }
        }
    }
    if (!(func->flags_e4 & 0x80000) && tls_block.state.field_1073c)
        PogoPreLower(func);
    if (tls_block.state.managed && !FWvmSafe.value && func->flags_e4 & 0x80)
        LoTurnFloatIntoInt(func);

    for (Tuple *t = func->graph->last->lastTuple; t; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        SetLine(func, t);
        if (t->opcode == 0x510 || t->opcode == 0x525)
            MscAssignWarning(t->dst, t->type.Size());
        for (Tuple *src = t->src; src; src = src->next)
            ForgetDef(src);

        Tuple *dst = t->dst;
        tagSYM *dstSym = 0, *tag = 0;
        Tuple *next;
        if (!dst) {
            next = 0;
        } else if (dst->kind == 1 || dst->kind == 2) {
            tag = TagSym(t);
            dstSym = dst->sym;
            next = t->next;
        } else {
            next = (Tuple *)tag;                    // zero too, but the original copies it from the tag here
        }
        t = LoLowerTuple(t);
        if (tag)
            Tuple::ReassociateSymbolTagSearchBackward(next->prev, dstSym, tag);
    }

    Tuple *lastRaw = func->graph->last->lastTuple;
    for (Tuple *raw = func->graph->first->firstTuple->next, *nextRaw; raw != lastRaw; raw = nextRaw) {
        nextRaw = raw->next;
        if (!(raw->flags & 1))
            continue;
        if (raw->opcode == 0x4f6) {
            Tuple::Remove(raw, 0);
            continue;
        }
        SetLine(func, raw);
        LoLegalize(raw);
    }

    Tuple *lastLegal = func->graph->last->lastTuple;
    for (Tuple *legal = func->graph->first->firstTuple->next, *nextLegal; legal != lastLegal; legal = nextLegal) {
        nextLegal = legal->next;
        if (!(legal->flags & 1))
            continue;
        SetLine(func, legal);
        CCSetUse(legal);
        if (legal->kind == 0xe) {
            func->flags_e4 |= 0x4000;
            tagSYMBOL *symbol = SymbolOf(legal->src);
            if (symbol && symbol->kind == 4 && Bit(symbol->flags_3b, 15) && symbol == func->symbol)
                func->flags_e8 |= 0x1000;
        }
    }

    FreeFirstSbv(tls_block.state.set_ed60);
    FreeSbv(tls_block.state.set_ed64);
    freemem(MEMPOOL_9);
}
