// Replaces a loop that sets or copies a block of memory by one block instruction (globlopt.obj).
// build: ltcg

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagBLOCK;
struct tagGOPTLIST;

class TupleType {
public:
    unsigned bits;                  // bits 0 to 11: the size, 12 to 16: what kind of type it is
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    int CanEnreg() const;
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 6 a memory reference, 7 an integer constant, 0xb a symbol set
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { tagSYM *sym; unsigned symSet; };                // 0x24
    union { __int64 value; struct { unsigned offset; int field_2c; }; };    // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    unsigned char align;            // 0x3c
    unsigned char field_3d[0xb];
    unsigned short intrinNum;       // 0x48
    unsigned char isVolatile;       // 0x4a

    static tagBLOCK *FindBlock(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static void Remove(Tuple *t, int);
};

struct tagSYM {
    unsigned char field_0[0x18];
    Tuple *def;                     // 0x18
    unsigned char field_1c[0x60 - 0x1c];
    tagGOPTLIST *uses;              // 0x60
};

struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *item;
};

struct tagFUNC {
    unsigned char field_0[0x48];
    int firstLine;                  // 0x48
};

struct tagLOOP {
    unsigned char field_0[0x28];
    Tuple *count;                   // 0x28: how often the loop runs, or none
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The thread's block.
struct ThreadBlock {
    unsigned char field_0[0xdcb0];
    int sourceLine;                 // 0xdcb0
    unsigned char field_dcb4[8];
    int line;                       // 0xdcbc
    unsigned char field_dcc0[0x100];
    tagGOPTLIST *candidates;        // 0xddc0
    tagGOPTLIST *scratch;           // 0xddc4
    tagGOPTLIST *field_ddc8;
    tagGOPTLIST *field_ddcc;
    int field_ddd0;
    int field_ddd4;
    unsigned char field_ddd8[0x7c];
    Tuple *insertPoint;             // 0xde54
    unsigned char field_de58[0x10754 - 0xde58 - 0x18];
    int pogoMode;                   // 0x1073c: 2 while a recorded profile is used
    unsigned char field_10740[0x14];
    int pogoFlow;                   // 0x10754
    unsigned char field_10758[0x123f4 - 0x10758];
    int wvm;                        // 0x123f4: managed code
};
__declspec(thread) ThreadBlock tls_block;

int InDPStubProcessing();
int CgiIntrinProducesFlow(unsigned intrin);
tagGOPTLIST *LoptFindCandidates(tagLOOP *loop, int kind);
Tuple *LoptGetCandidate();
unsigned char LoptBlockDominatesAllExits(tagBLOCK *block, tagLOOP *loop);
Tuple *LoptFindIncrementAddSub(tagSYM *sym);
Tuple *LoptGetRegionConstantValue(Tuple *t, tagLOOP *loop);
unsigned char LoptIsRegionConstant(Tuple *t);
unsigned char GoptInstrDominates(Tuple *a, Tuple *b);
unsigned char LoptCheckBlockMoveInitInterf(Tuple *dst, Tuple *src, Tuple *instr, tagLOOP *loop, unsigned char *isVolatile);
int ItfInterferenceOffset(Tuple *a, Tuple *b, long *offset);
Tuple *LoptCalcBlockLength(tagLOOP *loop, __int64 size, tagFUNC *func);
TupleType LoptGetBlockMoveInitType(Tuple *t, unsigned char *out);
Tuple *LoptGenerateBlockMoveInit(Tuple *dst, unsigned dstSet, unsigned char dstAlign, Tuple *src, unsigned srcSet,
                                 unsigned char srcAlign, TupleType type, unsigned char flag, Tuple *length, Tuple *where);

// Matched in src/globlopt/lists.cpp, src/globlopt/symset.cpp, src/globopt/list.cpp and src/pogo/pogo.cpp. They stand
// here too because LoptBlockMoveInit relies on the registers they leave alone and drops arguments they do not read.
// A shorter stand-in for the real one (src/tupleType/subq_100a2ad0.cpp). What counts here is only that it reads *this and
// does not keep its address: c2 then lets dstType share a stack slot with other variables.
__declspec(noinline) int TupleType::IsCompatibleWith(TupleType other) const
{
    if (bits == other.bits)
        return 1;
    if ((1 << Base()) & 0x1e)
        return ((1 << other.Base()) & 0x1e) && Size() == other.Size();
    return other.Size() == 4 && other.CanEnreg();
}

__declspec(noinline) Tuple *LoptGetArg(int n, Tuple *call)
{
    Tuple *arg = call->src;
    switch (n) {
    case 1: break;
    case 2: arg = arg->next; break;
    case 3: arg = arg->next->next; break;
    case 4: arg = arg->next->next->next; break;
    default: arg = arg->next->next->next->next; break;
    }
    return arg->sym->def->src;
}

__declspec(noinline) Tuple *LoptFindSymSet(Tuple *t)
{
    while (t && t->kind != 0xb)
        t = t->next;
    return t;
}

__declspec(noinline) tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *item)
{
    tagGOPTLIST *prev = 0;
    for (tagGOPTLIST *p = list; p; p = p->next) {
        if (p->item == item) {
            if (prev)
                prev->next = p->next;
            else
                list = p->next;
            break;
        }
        prev = p;
    }
    return list;
}

__declspec(noinline) void PogoLoptBlockMoveInit(Tuple *a, Tuple *b, __int64 count, tagLOOP *loop)
{
    if (CgiIntrinProducesFlow(a->intrinNum))
        tls_block.pogoFlow = 1;
}

// The barrier keeps c2 from joining two reads, or a read and the compare after it.
static __forceinline unsigned short LineOf(Tuple *t) { unsigned short line = t->line; _ReadWriteBarrier(); return line; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; _ReadWriteBarrier(); return kind; }
static __forceinline unsigned short IntrinOf(Tuple *t) { unsigned short intrin = t->intrinNum; _ReadWriteBarrier(); return intrin; }
static __forceinline Tuple *InsertPoint() { return tls_block.insertPoint; }

// Whether the leaf is a symbol or a register.
static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char AlignOf(unsigned long bytes)
{
    int log = 0;
    while (bytes >>= 1)
        log++;
    return (unsigned char)(log + 1);
}

// @ 0x10158ea0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,30,60,61,85,63,64,68,69,82,86,87,92,48,49,50,51,52,53,54,55,56,57,58,59,67,65,66,88,90,70,71,72,83,91,73,74,75,76,77,78,79,80,81,89,62,84/93,94,95,96,97,98,99,100,101,102,103,104,105,106; lines docs/forced/10158ea0.txt
void LoptBlockMoveInit(tagLOOP *loop, tagFUNC *func)
{
    unsigned char dstAlign = 1, srcAlign = 1;

    if (InDPStubProcessing())
        return;
    if (tls_block.wvm && FWvmSafe.value)
        return;
    if (!loop->count)
        return;
    tls_block.candidates = 0;
    tls_block.scratch = 0;
    tls_block.field_ddc8 = 0;
    tls_block.field_ddcc = 0;
    tls_block.field_ddd0 = -1;
    tls_block.field_ddd4 = -1;
    if (!LoptFindCandidates(loop, 3))
        return;

    while (Tuple *cand = LoptGetCandidate()) {
        tls_block.line = LineOf(cand);
        unsigned short line = LineOf(cand);
        if (line)
            tls_block.sourceLine = line + func->firstLine;
        if (!LoptBlockDominatesAllExits(Tuple::FindBlock(cand), loop))
            continue;

        Tuple *copy, *instr;            // the candidate, as an assignment or as an intrinsic call
        Tuple *dstBase, *srcBase;       // the two addresses
        Tuple *srcInstr;                // the load the assignment takes its value from
        Tuple *value;                   // what the block is set to
        unsigned dstSet, srcSet;
        TupleType dstType, srcType, type;
        __int64 size;
        unsigned char isSet, flag;
        tagSYM *dstSym, *srcSym;
        Tuple *dstInc, *srcInc;         // the additions that step the addresses
        unsigned long dstIncOp, srcIncOp;
        Tuple *dstStep, *srcStep;
        tagBLOCK *dstIncBlock, *srcIncBlock;

        if (cand->opcode == 0x510) {
            Tuple *dst = cand->dst;
            instr = 0;
            dstSet = dst->offset;
            dstBase = dst->src;
            dstAlign = dst->align;
            type = dst->type;
            size = (int)type.Size();
            tagSYM *sym = dstBase->sym;
            copy = cand;
            flag = 0;
            dstType = type;
            dstInc = LoptFindIncrementAddSub(dstSym = sym);
            if (!dstInc)
                continue;
            dstIncOp = dstInc->opcode;
            dstStep = LoptGetRegionConstantValue(dstInc->src->next, loop);
            dstIncBlock = Tuple::FindBlock(dstInc);
            Tuple *src = cand->src;
            if (LoptIsRegionConstant(src)) {
                srcInstr = 0;
                srcBase = 0;
                isSet = 1;
                srcSet = dstSet;
                srcInc = dstInc;
                srcIncOp = dstIncOp;
                value = src;
                srcStep = dstStep;
                srcType = type;
                srcSym = dstSym;
                srcIncBlock = dstIncBlock;
            } else {
                unsigned base = cand->type.Base();
                if (base == 6 || base == 7) {
                    srcInstr = 0, value = 0;
                } else {
                    srcInstr = cand->prev;
                    value = 0;
                    src = srcInstr->src;
                }
                isSet = 0;
                srcBase = src->src;
                srcSet = src->offset;
                srcAlign = src->align;
                srcType = src->type;
                srcSym = srcBase->sym;
                srcInc = LoptFindIncrementAddSub(srcSym);
                if (!srcInc)
                    continue;
                srcIncOp = srcInc->opcode;
                srcStep = LoptGetRegionConstantValue(srcInc->src->next, loop);
                srcIncBlock = Tuple::FindBlock(srcInc);
            }
            if (tls_block.wvm && isSet && (unsigned short)srcType.Size() != 1) {
                if (value->kind != 7 || value->value != 0)
                    continue;
            }
        } else {
            copy = 0;
            instr = cand;
            srcInstr = 0;
            flag = 0;
            dstBase = LoptGetArg(1, cand);
            Tuple *bytes = LoptGetRegionConstantValue(LoptGetArg(3, cand), loop);
            type = LoptGetBlockMoveInitType(cand, &flag);
            if (bytes->kind != 7)
                continue;
            size = bytes->value;
            dstSet = LoptFindSymSet(cand->dst)->symSet;
            Tuple *arg = cand->src->next->next->next;
            if (arg->next && IsSymLeaf(arg) && arg->sym->def) {
                __int64 align = LoptGetArg(4, cand)->value;
                dstAlign = AlignOf((unsigned long)align);
            }
            srcType = dstBase->type;
            tagSYM *sym = dstBase->sym; dstType = srcType;
            dstInc = LoptFindIncrementAddSub(dstSym = sym);
            if (!dstInc)
                continue;
            dstIncOp = dstInc->opcode;
            dstStep = LoptGetRegionConstantValue(dstInc->src->next, loop);
            dstIncBlock = Tuple::FindBlock(dstInc);
            if (IntrinOf(cand) == 0xad) {
                isSet = 1;
                value = LoptGetArg(2, cand);
                srcBase = 0;
                srcSet = dstSet;
                srcInc = dstInc;
                srcIncOp = dstIncOp;
                srcStep = dstStep;
                srcSym = dstSym;
                srcIncBlock = dstIncBlock;
            } else {
                value = 0;
                isSet = 0;
                srcBase = LoptGetArg(2, cand);
                srcSet = LoptFindSymSet(cand->src)->symSet;
                Tuple *arg = cand->src->next->next->next->next;
                if (arg && IsSymLeaf(arg) && arg->sym->def) {
                    __int64 align = LoptGetArg(5, cand)->value;
                    srcAlign = AlignOf((unsigned long)align);
                }
                srcType = srcBase->type;
                srcSym = srcBase->sym;
                srcInc = LoptFindIncrementAddSub(srcSym);
                if (!srcInc)
                    continue;
                srcIncOp = srcInc->opcode;
                srcStep = LoptGetRegionConstantValue(srcInc->src->next, loop);
                srcIncBlock = Tuple::FindBlock(srcInc);
            }
        }

        if (!dstType.IsCompatibleWith(srcType))
            continue;
        if (Tuple::CmpLeafs(dstStep, srcStep))
            continue;
        if (dstIncOp != srcIncOp)
            continue;
        if (dstIncBlock != srcIncBlock)
            continue;
        if (KindOf(dstStep) != 7)
            continue;
        if (!LoptBlockDominatesAllExits(dstIncBlock, loop))
            continue;
        if (!GoptInstrDominates(cand, dstInc))
            continue;
        if (!GoptInstrDominates(cand, srcInc))
            continue;

        Tuple *dstRef = copy ? copy->dst : LoptFindSymSet(instr->dst);
        Tuple *srcRef = isSet ? 0 : srcInstr ? srcInstr->src : copy ? copy->src : LoptFindSymSet(instr->src);
        unsigned char isVolatile;
        if (tls_block.wvm) {
            if (isSet) {
                unsigned base = value->type.Base();
                if (base == 6 || base == 7)
                    continue;
            } else {
                long offset;
                if (ItfInterferenceOffset(dstRef, srcRef, &offset) > 0)
                    continue;
            }
            isVolatile = 1;
        } else {
            isVolatile = instr ? instr->isVolatile : 0;
        }
        if (LoptCheckBlockMoveInitInterf(dstRef, srcRef, cand, loop, &isVolatile))
            continue;

        __int64 step = dstStep->value;
        if (step < 0) {
            if (size != -step)
                continue;
        } else if (size != step) {
            continue;
        }
        if (dstIncOp != 0x52c)
            continue;
        if (step < 1)
            continue;

        Tuple *length = LoptCalcBlockLength(loop, size, func);
        Tuple *where = InsertPoint();
        Tuple *result;
        if (isSet) {
            result = LoptGenerateBlockMoveInit(dstBase, dstSet, dstAlign, value, 0, 0, type, flag, length,
                                               where);
        } else {
            result = LoptGenerateBlockMoveInit(dstBase, dstSet, dstAlign, srcBase, srcSet, srcAlign, type, flag, length,
                                               where);
            if (srcInstr) {
                srcSym->uses = GoptListRemove(srcSym->uses, srcInstr);
                Tuple::Remove(srcInstr, 0);
            }
        }
        if (tls_block.pogoMode == 2)
            PogoLoptBlockMoveInit(result, copy, size, loop);
        result->isVolatile = isVolatile;
        if (copy) {
            dstSym->uses = GoptListRemove(dstSym->uses, copy);
            Tuple::Remove(copy, 0);
        } else {
            Tuple::Remove(instr->src->next->next->sym->def, 0);
            Tuple *def = instr->src->next->sym->def;
            if (!isSet)
                srcSym->uses = GoptListRemove(srcSym->uses, def);
            Tuple::Remove(def, 0);
            def = instr->src->sym->def;
            dstSym->uses = GoptListRemove(dstSym->uses, def);
            Tuple::Remove(def, 0);
            Tuple::Remove(instr, 0);
        }
    }
}
