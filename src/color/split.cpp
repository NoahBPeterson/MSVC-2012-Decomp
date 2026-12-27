// build: ltcg /Zc:wchar_t-
// Splitting and folding of global registers in the old register allocator.
struct tagBV {
    void *head;                                         // 0x00
    unsigned char pool;                                 // 0x04
};

class TupleType {
public:
    unsigned bits;                                      // 0x00  size in bits 0..11, base type in 12..16
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

enum { OPND_REG = 1, TUPLE_SPLIT = 0x1b };
enum { SYM_GLOBREG = 2 };
enum { BLOCK_SPLIT = 1, BLOCK_SPLIT_CHANGED = 0x40000 };
enum GlobregFlags {
    GLOBREG_SPLIT = 2,
    GLOBREG_NO_FOLD = 4                                 // while the cheap definitions are looked for
};

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

struct tagSYM;
struct tagBLOCK;
struct tagCOBLOCKLIST;

class Tuple {
public:
    int field_0;                                        // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned short field_e;                             // 0x0e
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18
    unsigned flags2;                                    // 0x1c
    int field_20;                                       // 0x20
    union {
        tagSYM *sym;                                    // 0x24
        tagBV *killed;                                  // 0x24
    };
    union {
        tagSYM *reg;                                    // 0x28
        tagBV *splitSet;                                // 0x28
    };
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static int __fastcall CmpInstrs(Tuple *a, Tuple *b);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
};

struct tagSYM {
    int field_0;                                        // 0x00
    tagSYM *variable;                                   // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char flags;                                // 0x09
    unsigned char marks;                                // 0x0a
    unsigned char field_b;                              // 0x0b
    tagSYM *base;                                       // 0x0c
    int priority;                                       // 0x10
    union {
        tagSYM *phys;                                   // 0x14
        unsigned long bitMask;                          // 0x14
    };
    union {
        tagSYM *nextList;                               // 0x18
        Tuple *copyTuple;                               // 0x18
    };
    tagSYM *prevList;                                   // 0x1c
    unsigned long regno;                                // 0x20
    tagBV *available;                                   // 0x24
    int field_28;                                       // 0x28
    tagBLOCK *firstBlock;                               // 0x2c
    tagBLOCK *lastBlock;                                // 0x30
    tagSYM *classNext;                                  // 0x34
    int field_38;                                       // 0x38
    void *prefs;                                        // 0x3c
    Tuple *def;                                         // 0x40
    int benefit;                                        // 0x44
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    char pad_4[0x14];                                   // 0x04..0x17
    unsigned flags;                                     // 0x18
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0x1c];                                  // 0x24..0x3f
    tagBV *physIn;                                      // 0x40
    tagBV *physOut;                                     // 0x44
    tagBV *liveIn;                                      // 0x48
    tagBV *liveOut;                                     // 0x4c
    tagBV *touched;                                     // 0x50
    tagBV *physTouched;                                 // 0x54
};

struct tagCOBLOCKLIST {
    tagCOBLOCKLIST *next;                               // 0x00
    tagCOBLOCKLIST *prev;                               // 0x04
    tagBLOCK *block;                                    // 0x08
    tagBV *physIn;                                      // 0x0c
    tagBV *physOut;                                     // 0x10
};

struct tagFUNC {
    char pad_0[8];
    tagBLOCK **blocks;                                  // 0x08
};

struct CContext {
    char pad_8[0xca18];
    tagSYM *globregs[0x400];                            // 0xca20
    char pad_da20[0x2e8];
    int favorSpeed;                                     // 0xdd08
    char pad_dd0c[0x1f4];
    tagBV *globregsOfClass[8];                          // 0xdf00
};

struct ThreadBlock {
    int field_0[2];
    CContext context;
};

__declspec(thread) ThreadBlock tls_0;

void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);

void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall SbvNext(tagBV *bv);
unsigned char __fastcall SbvAnyCommon(tagBV *a, tagBV *b);
void __fastcall SbvCopy(tagBV *to, tagBV *from);
void __fastcall SbvMinus(tagBV *to, tagBV *from);
tagBV *__fastcall SbvCreateFrom(tagBV *from);
tagSYM *__fastcall ColGetGlobreg(unsigned long regno);
tagCOBLOCKLIST *__fastcall ColGetNewBlockList();
Tuple *__fastcall ColMakeSplitPointOne(Tuple *t, unsigned long reg);
int __fastcall CreateGenAndKill(tagCOBLOCKLIST *first, tagBV *split);
void __fastcall ComputeNewLiveness(tagCOBLOCKLIST *first, tagCOBLOCKLIST *last, int extra);
void __fastcall NewLiveRanges(tagSYM *list);
void __fastcall FlagSplitAppears(tagFUNC *func, tagCOBLOCKLIST *first);
void __fastcall RewriteSplitGlobregs(tagFUNC *func, tagCOBLOCKLIST *first, tagBV *globregs);
void __fastcall ColRemoveGlobregFromHashTable(tagSYM *sym, int flag);

// What the two functions call, as it is elsewhere in the program (tuple/list_edits.cpp, tuple/navigation.cpp,
// regasg/lists.cpp, fgopt/equivtype.cpp; MscIsTupCopy, 0x10067fe0, is finished nowhere yet and is read off the original). The link sees
// what these read and write: Remove ignores its second argument, FindPrevInstrBB keeps ecx, and the searches and tests
// change nothing in memory.
__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

__declspec(noinline) Tuple *__fastcall Tuple::FindPrevInstrBB(Tuple *t)
{
    for (Tuple *p = t->prev; p; p = p->prev) {
        if (p->flags & 1)
            return p;
        if (p->kind == 0x19)
            return 0;
    }
    return 0;
}

__declspec(noinline) Tuple *__fastcall RegFindInSrcList(tagSYM *reg, Tuple *t)
{
    for (Tuple *u = t->src; u; u = u->next)
        if (u->kind == OPND_REG && u->reg == reg)
            return u;
    return 0;
}

__declspec(noinline) bool __fastcall TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

// The accessors check what they are given with an assertion, which a release build compiles as __assume (blocksplits.cpp).
static __forceinline bool IsReg(Tuple *op)
{
    unsigned char kind = op->kind;
    __assume(kind < 32);
    return kind == OPND_REG;
}

static __forceinline tagSYM *RegOf(Tuple *op)
{
    __assume(op->kind == OPND_REG);
    return op->reg;
}

static __forceinline int IsRegOrMem(Tuple *op)
{
    int mask = (1 << op->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline tagSYM *SymOf(Tuple *op)
{
    __assume(IsRegOrMem(op));
    return op->sym;
}

static __forceinline CContext *Context()
{
    CContext *context = &tls_0.context;
    __assume(context != 0);
    return context;
}

// The live ranges of the global registers in `split` are computed again, 32 at a time (a bit of the words in each block
// for each), and every connected piece of them gets a number of its own.
// @ 0x101b7640 forced reg _next$1 ecx
void __fastcall ColProcessSplitGlobregs(tagFUNC *func, tagBV *split, int cls)
{
    tagSYM *head = ColGetGlobreg(SbvNext(split));
    head->flags &= ~GLOBREG_SPLIT;
    head->phys = 0;
    head->nextList = 0;
    tagSYM *tail = head;
    for (unsigned long r = SbvNext(0); r != (unsigned long)-1; r = SbvNext(0)) {
        tagSYM *sym = ColGetGlobreg(r);
        sym->phys = 0;
        sym->flags &= ~GLOBREG_SPLIT;
        sym->nextList = 0;
        tail->nextList = sym;
        tail = sym;
    }

    tagCOBLOCKLIST *last = 0;
    tagCOBLOCKLIST *first = 0;
    for (tagBLOCK *b = *func->blocks; b; b = b->next) {
        if (SbvAnyCommon(b->touched, split)) {
            tagCOBLOCKLIST *node = ColGetNewBlockList();
            node->next = 0;
            node->block = b;
            node->prev = last;
            if (!last) {
                last = node;
                first = node;
            } else {
                last->next = node;
                last = node;
            }
            b->flags &= ~BLOCK_SPLIT_CHANGED;
            SbvMinus(b->liveIn, split);
            SbvMinus(b->liveOut, split);
            node->physIn = b->physIn;
            node->physOut = b->physOut;
            b->flags |= BLOCK_SPLIT;
        } else {
            b->flags &= ~BLOCK_SPLIT;
            if (b->flags & BLOCK_SPLIT_CHANGED) {
                b->flags &= ~BLOCK_SPLIT_CHANGED;
                Tuple *next;
                for (Tuple *t = b->first; t != b->last; t = next) {
                    next = t->next;
                    if (t->kind == TUPLE_SPLIT) {
                        SbvFree(t->splitSet);
                        t->splitSet = 0;
                        Tuple::Remove(t, 0);
                    }
                }
            }
        }
    }

    tagSYM *cur = head;
    tagSYM *batch = head;
    for (;;) {
        unsigned long mask = 1;
        for (; cur; cur = cur->nextList) {
            cur->flags |= GLOBREG_SPLIT;
            cur->bitMask = mask;
            mask += mask;
            if (!mask)
                break;
        }
        cur = cur ? cur->nextList : 0;

        int extra = CreateGenAndKill(first, split);
        ComputeNewLiveness(first, last, extra);
        NewLiveRanges(batch);
        FlagSplitAppears(func, first);
        if (!cur)
            break;

        for (; batch != cur; batch = batch->nextList) {
            batch->bitMask = 0;
            batch->flags &= ~GLOBREG_SPLIT;
        }
    }

    for (tagCOBLOCKLIST *p = first; p; p = p->next) {
        tagBLOCK *b = p->block;
        b->physIn = p->physIn;
        b->physOut = p->physOut;
        SbvMinus(b->touched, split);
        b->flags &= ~BLOCK_SPLIT;
    }

    SbvFree(split);
    for (tagSYM *s = head; s; s = s->nextList)
        s->flags |= GLOBREG_SPLIT;

    RewriteSplitGlobregs(func, first, tls_0.context.globregsOfClass[cls]);

    do {
        tagSYM *sym = head;
        head = head->nextList;
        ColRemoveGlobregFromHashTable(sym, 0);
    } while (head);
}

// Meant to find the values that are cheap enough to compute again at each use. In this DLL it cannot finish on real input:
// the first definition of a global register ends in an internal error (0x1f2), as two other cases do (0x1fb, 0x203). The
// 2012 back end does not use this allocator.
// @ 0x101b8c80 forced 0,1,2,3,4,5,6,7,34,35,9,10,11,12,13,14,15,16,17,8,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,42,43,44,45,46,47,48,52,53,36,37,38,39,41,40,49,50,51,54,55,56,57
void __fastcall FoldTooCheapDefs(tagFUNC *func, tagBV *)
{
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *u = t->src; u; u = u->next) {
            if (!IsReg(u))
                continue;
            tagSYM *reg = u->reg;
            if (reg->kind != SYM_GLOBREG || (reg->flags & GLOBREG_NO_FOLD))
                continue;
            if (u->flags2 & 0x80) {
                if (reg->def)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x1fb);
                reg->flags |= GLOBREG_NO_FOLD;
            } else if (MscIsTupCopy(t, 0) && IsReg(t->dst) && !t->dst->next && !t->src->next && reg->def &&
                       Context()->favorSpeed && RegFindInSrcList(t->dst->reg, reg->def)) {
                reg->copyTuple = t;
            } else {
                reg->flags |= GLOBREG_NO_FOLD;
            }
        }
        for (Tuple *u = t->dst; u; u = u->next) {
            if (!IsReg(u) || RegOf(u)->kind != SYM_GLOBREG)
                continue;
            if (!RegOf(u)->def) {
                Tuple *prev = Tuple::FindPrevInstrBB(t);
                if (!MscIsTupCopy(t, 0) || !IsRegOrMem(t->src) || !SymOf(t->src)->copyTuple ||
                    SymOf(t->src)->copyTuple != prev)
                    RegOf(u)->def = t;
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x1f2);
            }
            if (!(RegOf(u)->flags & GLOBREG_NO_FOLD) &&
                (RegOf(u)->def->opcode != t->opcode || Tuple::CmpInstrs(RegOf(u)->def, t)))
                RegOf(u)->flags |= GLOBREG_NO_FOLD;
        }
    }

    for (int i = 0; i < 0x400; i++) {
        tagSYM *next;
        for (tagSYM *s = tls_0.context.globregs[i]; s; s = next) {
            next = s->classNext;
            if (!(s->flags & GLOBREG_NO_FOLD) && s->copyTuple) {
                tagBLOCK *block = s->lastBlock;
                if (SbvTestBit(block->liveOut, s->regno))
                    s->copyTuple = block->last;
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x203);
            }
        }
    }

    for (int i = 0; i < 0x400; i++) {
        for (tagSYM *s = tls_0.context.globregs[i]; s; s = s->classNext) {
            s->copyTuple = 0;
            s->def = 0;
            s->flags &= ~GLOBREG_NO_FOLD;
        }
    }
}
