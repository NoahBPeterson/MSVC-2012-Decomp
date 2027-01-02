// build: ltcg
// Track whether a block has dirty upper halves of vector registers.
#include "block.h"
#include "func.h"
#include "fesymbol.h"
#include "bitvector.h"
#include "context.h"
#include "symbol.h"
#include "tuple.h"
enum tagMEMPOOL { POOL_1 = 1 };
struct tagBlkInfo { char pad[0xc]; int hasXmmDef; };

// LTCG drops the unused removal mode.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline bool WideReg(Tuple *op)
{
    if (op->kind != 1)
        return false;
    tagSYM *sym = op->sym28;
    return ((sym->number >= 0x70 && sym->number <= 0x7f) ||
            (sym->number >= 0x90 && sym->number <= 0x15f)) && op->type.size() > 16;
}

extern const TupleType g_103fa2c0;
extern TupleType g_103fa2b8;
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
#pragma pack(push, 1)
#pragma pack(pop)

extern const TupleType g_103fa2b4, g_103fa2ac;
extern TupleType g_103fa2b0;
TupleType p2type(unsigned, unsigned long, unsigned short, unsigned short);

// Accessors with an assertion (accessors.h): the original reads these again at each use.
static __forceinline tagSYM *Register(unsigned number)
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    tagSYM *sym = &block->registers[number];
    __assume(sym != 0);
    return sym;
}

static __forceinline unsigned ReturnKind()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block->func->symbol->returnType & 31;
}

static __forceinline unsigned long ReturnSize()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block->func->symbol->returnSize;
}

static __forceinline bool AnyWideReg(Tuple *op)
{
    for (; op; op = op->next)
        if (WideReg(op))
            return true;
    return false;
}

static __forceinline void InsertClear(Tuple *t, tagBV *&set)
{
    Tuple *clear = Tuple::MakeInstr(0x3eb, g_103fa2c0, Tuple::InsertBefore, t);
    for (unsigned r = 0x80; r <= 0x8f; ++r)
        Tuple::AppendDst(clear, Tuple::MakeReg(0x4fb, g_103fa2b8, Register(r), Register(r)));
    if (!set) {
        set = BvAllocPbv(POOL_1);
        set->pool = 1;
        for (unsigned r = 0x70; r <= 0x7f; ++r)
            SbvSetBit(set, r);
    }
    Tuple::AppendSrc(clear, Tuple::MakeRegSet(set));
}

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

static __forceinline bool WideType(const TupleType &type, const TupleType &a,
                                   const TupleType &b, const TupleType &c)
{
    return (TupleType::EquivType(type, a) || TupleType::EquivType(type, b) ||
            TupleType::EquivType(type, c) || (type.BaseType() == 12 && type.size() <= 16) ||
            (type.BaseType() == 13 && type.size() <= 16) || (type.BaseType() == 14 && type.size() <= 16))
           && type.size() > 16;
}

// The return type of the function being compiled. WideType written out: the original reads the packed word once,
// right after the first comparison, and keeps it for all the later tests.
static __forceinline bool WideReturn()
{
    unsigned long size = ReturnSize(); // read before the kind
    unsigned kind = ReturnKind();
    TupleType type = p2type(kind, size, 0, 0);
    bool same = TupleType::EquivType(type, g_103fa2b4);
    unsigned bits = type.bits;
    return (same || TupleType::EquivType(type, g_103fa2b0) || TupleType::EquivType(type, g_103fa2ac) ||
            (TupleType(bits).BaseType() == 12 && TupleType(bits).size() <= 16) ||
            (TupleType(bits).BaseType() == 13 && TupleType(bits).size() <= 16) ||
            (TupleType(bits).BaseType() == 14 && TupleType(bits).size() <= 16))
           && TupleType(bits).size() > 16;
}

static __forceinline bool WideResult(Tuple *t)
{
    Tuple *dst = t->dst;
    return WideType(t->type, g_103e7370, g_103e736c, g_103e7368) || (dst && WideReg(dst));
}

// The two groups of cases leave the switch differently (`continue` and `break`): the original has a block of its own
// where the paths through the first case and the default meet.
// @ 0x1021e6e0 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; reg _t$1 edi; reg _dst$1 ebx; cse L11#21 off; cse L13#8 off; cse L17#21 off; prio _set$1 91
int LgoEvaluateUpperBits(tagBLOCK *blk, tagBlkInfo *info, int dirty)
{
    tagBV *set = 0;
    Tuple *pending = 0;
    Tuple *end = blk->last;
    for (Tuple *t = blk->first->next, *next; t != end; t = next) {
        next = t->next;
        switch (t->opcode_u32) {
        case 0x18:
            pending = 0;
            if (dirty) {
                if (!WideResult(t))
                    dirty = 0;
                if (!AnyWideReg(t->src->next))
                    InsertClear(t, set);
                continue;
            }
            if (WideResult(t)) {
                dirty = 1;
                continue;
            }
            // A narrow call result still passes through the definition check.
        default:
            if (!dirty && (t->flags & 1)) {
                if (WideType(t->type, g_103e7370, g_103e736c, g_103e7368) || AnyWideReg(t->dst))
                    dirty = 1;
            }
            break;
        case 0x103:
            if (!blk->succs_int && dirty) {
                for (Tuple *op = t->src->next; ; op = op->next) {
                    if (!op) {
                        InsertClear(t, set);
                        return 0;
                    }
                    if (WideReg(op))
                        break;
                }
            }
            break;
        case 0x3ea:
            if (!dirty && pending)
                Tuple::Remove(pending, 0);
            pending = t == pending ? pending : 0;
            dirty = 0;
            continue;
        case 0x3eb:
            if (!dirty)
                Tuple::Remove(t, 0);
            else {
                pending = t;
                dirty = 0;
            }
            continue;
        case 0x592:
            for (Tuple *op = t->args; op; op = op->next)
                if (WideReg(op)) {
                    dirty = 1;
                    break;
                }
            break;
        case 0x82: case 0x212: case 0x597:
            if (dirty && !WideReturn()) {
                InsertClear(t, set);
                return 0;
            }
            return dirty;
        }
    }
    return dirty;
}
