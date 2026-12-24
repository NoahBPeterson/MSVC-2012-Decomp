// build: ltcg /O2
// The driver of the lowering: every instruction of a function, last to first, then the legalization and the
// condition codes.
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
    unsigned field_3b_0 : 10, field_3b_10 : 1, field_3b_11 : 4, field_3b_15 : 1, field_3b_16 : 16;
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

// The thread's state.
struct ThreadBlock {
    char field_0[0x5c8];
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
__declspec(thread) ThreadBlock tls_block;

tagBV *BvAllocPbv(tagMEMPOOL pool);
// A stand-in for bitvect.obj's (0x100d7150): its body tells the link that it leaves ecx alone.
__declspec(noinline) void SbvFreeList(tagBV *bv)
{
    if (bv->next) {
        tls_block.freeSets[bv->pool] = bv->next;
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

static __forceinline void FreeSbv(tagBV *bv)
{
    if (bv) {
        SbvFreeList(bv);
        int pool = bv->pool;
        bv->next = tls_block.freeSets[pool];
        tls_block.freeSets[pool] = bv;
    }
}

// The assumption keeps the mask a value (and eax, 6), as in the original.
static __forceinline unsigned KindIn(Tuple *t, unsigned kinds)
{
    unsigned mask = 1u << t->kind & kinds;
    __assume(mask <= kinds);
    return mask;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_block.lineInFunction = t->line;
    if (t->line)
        tls_block.line = func->firstLine + t->line;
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
    if (!KindIn(src, 6))
        return;
    tagSYM *sym = src->sym;
    if (!sym->def)
        return;
    if (src->type.bits == g_103fa6fc.bits)
        return;
    if ((src->type.Base() == 6 || src->type.Base() == 7) && !LoTrulySmallMB(src))
        return;
    Tuple *def = sym->def;
    if (def->opcode != 0x50d) {
        if (def->opcode == 0x524)
            return;
        if (src->kind == 1 && src->reg && src->reg->kind != 1) {
            Tuple *dst;
            for (dst = def->dst; dst; dst = dst->next)
                if (KindIn(dst, 6) && SymOverlap(dst->sym, sym))
                    break;
            dst->reg = 0;
            src->reg = 0;
        }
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
    if (KindIn(t, 0x1e)) {
        tagSYMBOL *symbol = t->sym->root->symbol;
        if (symbol && symbol->field_3b_10)
            return symbol;
    }
    return 0;
}

// @ 0x10144c70 open 82%
void Lower(tagFUNC *func)
{
    tls_block.field_116b0 = 0;
    tls_block.field_116ac = 0;
    tls_block.field_116b4 = 0;
    tls_block.realConstants = 0;
    tls_block.field_116b8 = tls_block.module->flags_394 & 0x8000000 || tls_block.field_dcdc || RTC_GZFlag.value;
    tls_block.set_ed60 = NewSbv(MEMPOOL_9);
    tls_block.set_ed64 = NewSbv(MEMPOOL_9);

    if (!(func->flags_e4 & 0x80000)) {
        for (RegionList *list = func->regions; list; list = list->next) {
            if (list->item->flags & 1) {
                FgBuildFlowGraphMinimal(func, false);
                RgnPropagateRegionsThruFlowGraph(func);
                break;
            }
        }
    }
    if (!(func->flags_e4 & 0x80000) && tls_block.field_1073c)
        PogoPreLower(func);
    if (tls_block.managed && !FWvmSafe.value && func->flags_e4 & 0x80)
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
        tagSYM *tag = 0, *dstSym = 0;
        Tuple *next = 0;
        if (dst && (dst->kind == 1 || dst->kind == 2)) {
            tag = TagSym(t);
            dstSym = dst->sym;
            next = t->next;
        }
        t = LoLowerTuple(t);
        if (tag)
            Tuple::ReassociateSymbolTagSearchBackward(next->prev, dstSym, tag);
    }

    Tuple *next;
    Tuple *last = func->graph->last->lastTuple;
    for (Tuple *t = func->graph->first->firstTuple->next; t != last; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x4f6) {
            Tuple::Remove(t, 0);
            continue;
        }
        SetLine(func, t);
        LoLegalize(t);
    }

    last = func->graph->last->lastTuple;
    for (Tuple *t = func->graph->first->firstTuple->next; t != last; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        SetLine(func, t);
        CCSetUse(t);
        if (t->kind == 0xe) {
            func->flags_e4 |= 0x4000;
            tagSYMBOL *symbol = SymbolOf(t->src);
            if (symbol && symbol->kind == 4 && symbol->field_3b_15 && symbol == func->symbol)
                func->flags_e8 |= 0x1000;
        }
    }

    FreeSbv(tls_block.set_ed60);
    FreeSbv(tls_block.set_ed64);
    freemem(MEMPOOL_9);
}
