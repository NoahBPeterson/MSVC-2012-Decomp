// build: ltcg
// Flow-graph optimisation helpers.
#include "fgopt_internal.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x35];
    unsigned char tag;                              // 0x35, 0x53 and 0x56 belong to exception blocks
    char field_36;
    Tuple *target;                                  // 0x37
    char field_3b[0x47 - 0x3b];
    unsigned short hasNonBranchRefs : 1;            // 0x47
    unsigned short field_47_1 : 1;
    unsigned short keep : 1;
};
#pragma pack(pop)

struct ThreadState {
    char field_0[0xdd20];
    int isManaged;                                  // 0xdd20
    char field_dd24[0x107f4 - 0xdd24];
    unsigned regionCount;                           // 0x107f4
    char field_107f8[0x113ec - 0x107f8];
    char *registers;                                // 0x113ec, the table of register symbols
};
// The thread's block. One variable, so that the link keeps the offsets.
struct FgThread {
    int field_0[2];
    ThreadState state;                              // 0x8
};
__declspec(thread) FgThread tls_0;

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char v = t->kind;
    __assume(t != 0);
    return v;
}
static __forceinline int Opcode(Tuple *t)
{
    int v = t->opcode;
    __assume(t != 0);
    return v;
}
static __forceinline Tuple *Next(Tuple *t)
{
    Tuple *v = t->next;
    __assume(t != 0);
    return v;
}
static __forceinline unsigned char Region(Tuple *t)
{
    unsigned char v = *(unsigned char *)&t->field_24;
    __assume(t != 0);
    return v;
}
static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

struct LabelArc {
    int field_0;
    LabelArc *next;                                 // 0x4
};
struct LabelBlock {
    int field_0[2];
    LabelArc *preds;                                // 0x8
};
static __forceinline bool KeepLabel(Tuple *t)
{
    unsigned v = ((LabelInfo *)t->field_2c)->keep;
    __assume(t != 0);
    return v != 0;
}
// @ 0x100484a0 forced 0,1,2,4,17,21,22,23,5,6,7,9,11,12,13,16,15,20,3,10,18,19,14/8; shrinkwrap off; reg _seen$1 ecx; slot _end$1 -4; slot _seen$1 -8
void __fastcall FgCoalesceLabelGroupBlks(Tuple *first, Tuple *last, Tuple *label, tagFUNC *func)
{
    int seen = 0;
    Tuple *end = last->next;
    Tuple *next;
    for (Tuple *t = first; t != end; t = next) {
        next = t->next;
        if (t == label) {
            seen = 1;
        } else if (Kind(t) == 0x1a) {
            LabelArc *nextArc;
            for (LabelArc *arc = ((LabelBlock *)t->field_28)->preds; arc; arc = nextArc) {
                nextArc = arc->next;
                LgTransferDest((tagARC *)arc, label, t, func);
            }
            Tuple *nextRef;
            for (Tuple *ref = t->src; ref; ref = nextRef) {
                nextRef = ref->next;
                Tuple::ReplaceBranchTarget(*(Tuple **)&ref->type, label, 0);
            }
            if (KeepLabel(t))
                ((LabelInfo *)label->field_2c)->keep = 1;
            if (!seen)
                Tuple::MoveAfter(label, t);
            if (((LabelInfo *)t->field_2c)->hasNonBranchRefs)
                FgCoalesceNBRefs(t, label);
            else
                Tuple::RemoveLabel(t);
        } else if (Opcode(t) == 0x59e) {
            if (!seen)
                Tuple::MoveAfter(label, t);
        }
    }
}

// The bodies of the callees stand here because the link knows what they leave alone: FindPrevInstr keeps edx,
// FgSafeLocation writes no memory.
__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & 1)
            return t;
    return 0;
}
static __declspec(noinline) int HasFallThrough(Tuple *t)
{
    if (t->kind == 0x11 && !t->field_3c && t->opcode != 0x54d) {
        unsigned op = t->opcode;
        if (op <= 0x5bb || op == 0x627 || op >= 0x71d ||
            op == 0x63f || op == 0x6ae || op == 0x6af)
            return 0;
    }
    if (t->kind == 0x13 || (!tls_0.state.isManaged && t->kind == 0xf))
        return 0;
    return 1;
}
__declspec(noinline) int __fastcall FgSafeLocation(Tuple *t)
{
    if ((t->flags & 8) && t->opcode != 0x54e && t->opcode != 0x54c && t->opcode != 0x548)
        return 0;
    if (t->opcode == 0x551 || HasFallThrough(t))
        return 0;
    return 1;
}
// @ 0x10049530 forced 0,1,2,3,30,31,4,6,7,8,9,10,11,12,13,14,16,19,17,18,20,25,26,29,15/5,21,22,23,24,27,28
Tuple *__fastcall FgCanMoveCode(Tuple *from, Tuple *to, tagFUNC *func)
{
    Tuple *prev = Tuple::FindPrevInstr(to);
    if (Kind(from->next) != 0x1a || from->next == to || !prev || !FgSafeLocation(prev))
        return 0;
    if (tls_0.state.regionCount > 0 && Region(to) != Region(from))
        return 0;
    Tuple *t;
    for (t = from->next; t; t = t->next)
        if (t == to)
            break;
    if (!t)
        return 0;
    for (t = to->next; t; t = t->next) {
        if ((t->flags & 1) && FgSafeLocation(t))
            break;
        if (t->opcode == 0x59f)
            break;
        if (FgStartsExceptBlock(t)) {
            t = FgSkipExceptBlock(t);
        } else if (Kind(t) == 0x1a) {
            unsigned char tag = ((LabelInfo *)t->field_2c)->tag;
            if (tag == 0x53 || tag == 0x56)
                break;
        }
    }
    if (!t) {
        if (tls_0.state.isManaged)
            return 0;
        t = func->graph->last->last->prev->prev;
        if (Kind(t) == 0x1a) {
            if (t == to)
                return 0;
            t = t->prev;
        }
    }
    if (t->opcode == 0x59f)
        return 0;
    if (Kind(t) == 0x1a) {
        unsigned char tag = ((LabelInfo *)t->field_2c)->tag;
        if (tag == 0x53 || tag == 0x56)
            return 0;
    }
    return t;
}

// Linking the list transfer keeps both tuple argument registers live
// from TransferSrcs to TransferDsts.
__declspec(noinline) void Tuple::TransferSrcs(Tuple *to, Tuple *from)
{
    Tuple *last = 0;
    for (Tuple *t = to->src; t; t = t->next)
        last = t;
    if (last)
        last->next = from->src;
    else
        to->src = from->src;
    unsigned char flag = (unsigned char)from->field_38;
    from->src = 0;
    ((unsigned char *)&to->field_38)[0] |= flag & 1;
}

// The default target of the branch; the read stays apart from the other compares with zero.
static __forceinline int DefaultTarget(Tuple *t)
{
    int v = t->field_3c;
    __assume(t != 0);
    return v;
}

// @ 0x100b4140 open 98% regalloc: with speed off, shrinkwrap off and counts entry=1000 bi@1.0=0:0:0 bi@41.0=0:0:0 fill one difference is left: the original sets ebx to 0 and pushes it before the test of HasBranchLabel's result, here each of the two arms does; order 8:6<1 makes both arms start alike and c2 still does not merge them
int __fastcall FgFixInvertedBranches(Tuple *t)
{
    Tuple *s = t->next;
    for (;;) {
        if (!s)
            return 0;
        if (s->kind == 0x11 && !DefaultTarget(s)) {
            unsigned op = s->opcode;
            if (op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op)) && !(s->flags & 8))
                break;
        }
        if ((s->flags & 1) || s->kind == 0x1a)
            return 0;
        s = s->next;
    }

    for (Tuple *c = s->next; c; c = c->next) {
        if (c->kind == 0x1a && c == ((LabelInfo *)t->src->field_24)->target && Kind(s->src) == 4) {
            Tuple::InvertCBranch(t);
            if (Tuple::HasBranchLabel(s)) {
                Tuple::ReplaceBranchTarget(t, ((LabelInfo *)s->src->field_24)->target, 0);
            } else {
                Tuple *label = Tuple::UnlinkSrc(s, s->src);
                Tuple::ReplaceBranchTarget(t, label, 0);
                Tuple::TransferSrcs(t, s);
                Tuple::TransferDsts(t, s);
                Tuple::AppendSrc(s, t->src);
            }
            if (!t->line)
                t->line = s->line;
            Tuple::RemoveBranch(s);
            return 1;
        }
        if ((c->flags & 1) || c->opcode == 0x59f)
            break;
    }
    return 0;
}

struct Symbol {
    char field_0[0xc];
    Symbol *base;                                   // 0xc
    char field_10[0x10];
    unsigned long number;                            // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
};
struct BitNode {
    unsigned first;                                 // 0x0
    unsigned bits[2];                               // 0x4
    BitNode *next;                                  // 0xc
};
struct BitMask {
    unsigned bits[2];
};
extern BitMask BIT_masks[64];
__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *set, unsigned long bit)
{
    BitNode *node = *(BitNode **)set;
    unsigned first = bit & ~63u;
    while (node && node->first < first)
        node = node->next;
    if (node && node->first != first)
        node = 0;
    if (!node)
        return 0;
    bit &= 63;
    return ((BIT_masks[bit].bits[0] & node->bits[0]) | (BIT_masks[bit].bits[1] & node->bits[1])) != 0;
}
static __forceinline bool Overlaps(Symbol *a, Symbol *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}
static __forceinline Tuple *FindDst(Tuple *instr, Symbol *sym)
{
    Tuple *p = instr->dst;
    if (p) {
        Symbol *base = sym->base;
        do {
            if (p->kind == 1) {
                Symbol *reg = (Symbol *)p->field_28;
                if (reg && reg->base == base && Overlaps(reg, sym))
                    break;
            } else if (p->kind == 10 && SbvTestBit((tagBV *)p->field_24, base->number)) {
                break;
            }
            p = p->next;
        } while (p);
        _ReadWriteBarrier();                        // the original tests the result again after the loop
    }
    return p;
}
static __forceinline int BranchKind(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool IsCondBranch(Tuple *t)
{
    if (t->kind != 0x11 || t->field_3c)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
}
static __forceinline Symbol *FlagsSym()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return (Symbol *)(state->registers + 0x89e4);
}

typedef Tuple *(__fastcall *FgStepFn)(Tuple *);
// @ 0x100b4400 forced 0,1,2,3,4,15,16,17,18,19,20,27,28,30,24,26,25~,29~,5,6,7,8,14~,21,22,23/9,10,11,12,13; speed off; frame align pad
Tuple *__fastcall FgFindCompare(Tuple *t, FgStepFn step)
{
    // Go on over instructions that neither branch away nor set the flags, and over labels that can go.
    do {
        t = step(t);
    } while (t && ((t->flags & 1) && t->kind != 0xf &&
                       !(BranchKind(t) && (t->kind != 0x11 || IsCondBranch(t) || (t->flags & 8))) &&
                       !FindDst(t, FlagsSym()) ||
                   t->kind == 0x1a && FgCanRemoveLabel(t)));
    return t;
}
