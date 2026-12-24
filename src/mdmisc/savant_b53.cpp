// Batch 53: prolog-byte counting, argument-size recalculation and the argument-area frame trim.
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// ---- what these functions walk ----------------------------------------------------------------

struct tagBLOCK;
struct tagFLOWGRAPH {
    tagBLOCK *first;                 // +00
    tagBLOCK *last;                  // +04
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                    // +1c
    Tuple *last;                     // +20
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;             // +08
    char field_c[0x2c - 0xc];
    tagSYM *field_2c;                // +2c: the symbol being tracked
    void *field_30;                  // +30: a list of nodes
    char field_34[0x70 - 0x34];
    int frameSize;                   // +70
    char field_74[0x7c - 0x74];
    tagSYM *field_7c;                // +7c: a register symbol
    char field_80[0x88 - 0x80];
    void *field_88;                  // +88: saved register-argument info
    char field_8c[0xa4 - 0x8c];
    int field_a4;                    // +a4: largest argument size
    char field_a8[0xe4 - 0xa8];
    unsigned field_e4;               // +e4: flags
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[4];
    tagSYM *field_4;                 // +04
    unsigned char field_8;           // +08
    unsigned char used;              // +09: the register is in use
    char field_a[2];
    union {
        unsigned char kind;          // +0c: the kind of a leaf
        tagSYM *field_c;             // +0c: a symbol, elsewhere
    };
    tagSYM *field_10;                // +10
    char field_14[0x18 - 0x14];
    int field_18;                    // +18
    int field_1c;                    // +1c
    int field_20;                    // +20: register number
    void *field_24;                  // +24
    tagSYM *field_28;                // +28
    int field_2c;                    // +2c
    char field_30[0x47 - 0x30];
    unsigned short field_47;         // +47
};
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

extern __declspec(thread) char *tls_113f4;

int __fastcall MdmWillSavePrologBytes(tagFUNC *func, Tuple *t, Tuple *t2, unsigned long arg4, long arg5,
                                      long *out);
bool __fastcall StackHasOnlyArgumentArea(tagFUNC *func);
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);
void __fastcall LoFinalOptimizeRet(Tuple *t);
int __fastcall FgFixInvertedBranches(Tuple *t);

// The barrier makes the kind be read before the value, as the original does.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char k = t->kind;
    _ReadWriteBarrier();
    return k;
}


// The constant of an immediate operand. The original reads both halves and stores the upper one,
// which nothing uses: hence the volatile read here and the barrier where it is called.
static __forceinline __int64 ValueOf(Tuple *t) { return *(volatile __int64 *)&t->field_28; }

static __forceinline unsigned IsMarked(tagSYM *s)
{
    unsigned marked = s->field_47 & 1;
    __assume(marked <= 1);
    return marked;
}

// The frame register is set.
static __forceinline bool SetsFrameRegister(Tuple *t, tagFUNC *func)
{
    Tuple *dst = t->dst;
    return dst->kind == 1 && dst->reg == func->field_7c;
}

// Count how many prolog bytes can be saved by folding register saves into pushes.
// @ 0x100b2560 forced 0,1,2,5,9,10,11,12,20,21,22,23,26,27,31,32,33,34,35,36,37,38,39,40,44,45,8,46,47,50,51,52,28,29,30,6,13,14,15,16,17,18,19,42,41,24,25,43,3,4~,48,49/7; reg _d$1 ecx; reg _dst$1 ecx; speed off; corder _pass$1 < _savings$1 < _func$1 < _list$1; counts entry=1000 fill @0=0 bi@113.0=0:0:0
int __fastcall MdmCountPrologSavings(tagFUNC *func, Tuple **list, int flags, int *out1, Tuple **out2,
                                     unsigned long reg)
{
    int savings = -3;
    int count = 0;
    int offset = 0;
    Tuple *end = 0;
    int pass;
    long out;

    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0xe)
            break;
        if (t->kind == 0x1a && (t->src || IsMarked((tagSYM *)t->field_2c)))
            break;
        unsigned op = t->opcode;
        if (op == 0x595) {
            if ((func->field_e4 & 0x1000) && !end)
                break;
            continue;
        }
        if (!(t->flags & 1) || op == 0x577)
            continue;
        if (Tuple::FindSrcRegInterf(t, (tagSYM *)(tls_113f4 + reg * 0x64)))
            break;

        bool moves = false;          // the instruction moves the stack pointer
        if (op == 0x29e) {
            Tuple *d = t->dst;
            if (d->kind == 1) {
                tagSYM *s = d->reg;
                if (s && s->field_8 == 1 && s->field_20 == 5) {
                    if (end)
                        return 0;
                    Tuple *src = t->src;
                    if (KindOf(src->next) != 7)
                        return 0;
                    __int64 amount = ValueOf(src->next);
                    offset += (int)amount;
                    end = t;
                    _ReadWriteBarrier();
                    moves = true;
                }
            }
        } else if (op == 0x81 || op == 0x1fd || op == 0x1fe) {
            offset += 8;
            moves = true;
        } else if (op == 0x114 && SetsFrameRegister(t, func)) {
            // Nothing to save here.
        } else {
            Tuple *leaf = t->dst;
            for (Tuple *d = leaf; d; d = d->next)
                if (d->kind == 1 && d->reg->field_20 == 5)
                    break;
            pass = 0;
            for (;;) {
                if (!leaf) {
                    if (pass++)
                        break;
                    leaf = t->src;
                    if (!leaf)
                        break;
                }
                int r = MdmWillSavePrologBytes(func, t, leaf, reg, offset, &out);
                if (r > 0) {
                    savings += r;
                    list[count++] = t;
                    break;
                }
                leaf = leaf->next;
            }
            if (count == 0x80)
                break;
        }
        if (moves) {
            list[count++] = t;
            if (count == 0x80)
                break;
        }
        if (Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + reg * 0x64)))
            break;
    }
    *out1 = count;
    *out2 = end;
    return savings;
}

// ---- finlower.obj -----------------------------------------------------------------------------

// A tuple of the argument-area list, and the symbol chain it points into.
struct ArgTuple {
    char field_0[4];
    ArgTuple *next;                  // +04
    char field_8[0x1c];
    tagSYM *sym;                     // +24
};

// The branches whose condition can be turned round.
static __forceinline bool IsConditional(unsigned op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    if (op >= 0x71d)
        return false;
    return op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// What these walks use of the thread's block.
struct FrameTls {
    char field_0[0xebdc];
    int overlays;                    // +ebdc: some symbols share a stack slot
    char field_ebe0[0x113f4 - 0xebe0];
    char *regSyms;                   // +113f4: the register symbols, 0x64 bytes each
    char field_113f8[0x115b4 - 0x113f8];
    struct ArgSave *argSave;         // +115b4
};
struct ArgSave {
    char field_0[0x18];
    int size;                        // +18
};

extern __declspec(thread) FrameTls tls_0;

static __forceinline tagSYM *StackPointer() { return (tagSYM *)(tls_0.regSyms + 5 * 0x64); }
static __forceinline Tuple *DstOf(Tuple *t)
{
    Tuple *d = t->dst;
    __assume(d != 0);
    return d;
}
static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char k = t->kind;
    __assume(k < 0x20);
    return k;
}
static __forceinline tagSYM *RegOf(Tuple *t)
{
    tagSYM *r = t->reg;
    __assume(r != 0);
    return r;
}
static __forceinline tagSYM *StackPtr()
{
    tagSYM *r = StackPointer();
    __assume(r != 0);
    return r;
}

// @ 0x1016d6d0 forced 0,4,5,21,22,32,60,6,7,8,10,15,16,19,20,11,12,13,14,33,34,45,46,47,57,58,50,51,52,53,59~,17,29,30,31,36,37,40,41,44,49,18,2,1,3,48,35,42,69,43,61,62,63,54,55,23,25,26,24,27,28,39,38/9,56,64,65,66,67,68; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?FindNextOpcode@Tuple@@SIPAV1@PAV1@KK@Z dead=1,2; frame align pad; reg _size$1 ecx; speed off; copyprop L6#2 off; counts entry=8000 fill L53#2=1/9 L54#1=3/1
void __fastcall TryRemoveArgumentAreaFromStackFrame(tagFUNC *func)
{
    if (!StackHasOnlyArgumentArea(func))
        return;

    Tuple *first = func->graph->first->first;
    for (Tuple *t = first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe)
            return;
        if (!Tuple::FindSrcRegInterf(t, StackPointer()))
            continue;
        unsigned op = t->opcode;
        if (op != 3) {
            if (op == 0x103 || op == 0x104)
                continue;
            if (op != 0x29e)
                return;
        }
        Tuple *s = t->src;
        if (s->kind != 1 || s->reg != StackPointer())
            return;
        if (KindOf(s->next) != 7)
            return;
        if (s->next->field_28 != func->frameSize)
            return;
    }

    Tuple::Remove(Tuple::FindNextOpcode(first, 0x29e), 0);

    if (tls_0.argSave) {
        _ReadWriteBarrier();
        ArgSave *save = tls_0.argSave;
        int size = save->size - func->frameSize;
        _ReadWriteBarrier();
        save->size = size;
    }

    Tuple *end = (Tuple *)((tagBLOCK *)func->graph->last)->last;
    Tuple *nxt;
    for (Tuple *cur = func->graph->first->first->next; cur != end; cur = nxt) {
        nxt = cur->next;
        if (cur->opcode != 3)
            continue;
        if (Kind(DstOf(cur)) != 1 || RegOf(DstOf(cur)) != StackPtr())
            continue;
        Tuple::Remove(cur, 0);
        Tuple *x = Tuple::FindNextOpcode(nxt->prev, 0, 0);
        if (x)
            LoFinalOptimizeRet(x);
        if (nxt->opcode == 0x103 || nxt->opcode == 0x104) {
            Tuple *q = Tuple::FindPrevInstr(nxt);
            if (q && q->kind == 0x11 && (q->field_3c != 0 || IsConditional(q->opcode))) {
                if (Tuple::HasBranchLabel(q) && FgFixInvertedBranches(q))
                    nxt = q->next;
            }
        }
    }

    Tuple *t2 = Tuple::FindNext(((tagBLOCK *)func->graph->first)->first, 0x17);
    for (ArgTuple *e = (ArgTuple *)t2->field_2c; e; e = e->next) {
        tagSYM *s = e->sym->field_c;
        if (tls_0.overlays) {
            for (tagSYMLIST *l = StkGetOverlayedSyms(s); l; l = l->next) {
                tagSYM *q = l->sym;
                if (q->field_8 == 5)
                    continue;
                if (q->field_8 == 3)
                    q->field_2c -= func->frameSize;
                else
                    q->field_4->field_18 -= func->frameSize;
            }
        }
        s->field_4->field_18 -= func->frameSize;
    }
    func->frameSize = 0;
}

// ---- register-argument bookkeeping ------------------------------------------------------------

// A node of the list at tagFUNC+0x30, and the chains it holds.
struct MdmNode {
    void *data;                      // +00
    MdmNode *next;                   // +04
};

// One entry of the register-argument chain (tagFUNC+0x2c and a tuple's +0x1c).
struct MdmArgNode {
    char field_0[4];
    int field_4;                     // +04: a class
    char field_8[8];
    MdmArgNode *field_10;            // +10: next in the chain
    char field_14[8];
    unsigned long *field_1c;         // +1c: saved register-argument info
    int field_20;                    // +20
    struct tagBV *field_24;          // +24
    tagSYM *field_28;                // +28
};

// A tuple, as far as these walks look at one.
struct MdmTuple {
    char field_0[4];
    MdmTuple *next;                  // +04
    int opcode;                      // +08
    unsigned char kind;              // +0c
    unsigned char flags;             // +0d
    char field_e[0x1c - 0xe];
    MdmArgNode *args;                // +1c
    char field_20[4];
    tagSYM *sym;                     // +24
    tagSYM *reg;                     // +28
    char field_2c[4];
    MdmTuple *src;                   // +30
    MdmTuple *dst;                   // +34
    char field_38[0x48 - 0x38];
    int field_48;                    // +48
};

extern "C" unsigned char _BitScanForward(unsigned long *index, unsigned long mask);
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;

// A set of numbers: a list of nodes with 64 bits each.
#pragma pack(push, 4)
struct tagSBV {
    unsigned firstBit;               // +00
    BitWord bits;                    // +04
    tagSBV *next;                    // +0c
};
struct tagSBVNEXTPOS {
    tagSBV *node;                    // +00
    BitWord remaining;               // +04: the bits not visited yet
};
#pragma pack(pop)

extern const unsigned long RegAttrib[];
extern const BitWord BIT_clear_masks[];

unsigned long *__fastcall MdmRegArgInfoAlloc();
void __fastcall MdmRegArgInfoSave(unsigned long *regs);
void __fastcall MdmRegArgInfoClear();
void __fastcall MdmRegArgInfoRestore(unsigned long *regs);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool b);
void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *func);
// noalias: the call does not keep the address of the cursor, so the walk can hold it in registers.
__declspec(noalias) unsigned long __fastcall SbvNextEx(struct tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int n);

// SbvNextEx(0, pos), inlined: the next member of the set, or ~0.
static __forceinline unsigned long NextOf(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long word, base;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = low + 32;             // low is 0
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long bit, next;
    if (_BitScanForward(&bit, word)) {
        bit += base;
        next = pos->node->firstBit + bit;
        pos->remaining &= BIT_clear_masks[next & 63];
    } else {
        next = ~0UL;
    }
    return next;
}

static __forceinline tagSYM *SymAt(unsigned offset)
{
    tagSYM *s = (tagSYM *)(tls_0.regSyms + offset);
    __assume(s != 0);
    return s;
}
static __forceinline tagSYM *RegSym(unsigned reg) { return (tagSYM *)(tls_0.regSyms + reg * 0x64); }

// Recompute the argument size and which registers the arguments use.
// @ 0x1006cb90 forced 0,1,2,3,4,5,6,7,8,9,16,17,18,19,20,21,22,23,24,25,26,27,28,36,30,31,38,12,13,43,14,15,29,55,56,57,58,59,63,69,65,66,67,68,64,60,61,75,32,33,34,10,35,11,62,37,71,40,41,42,48,49,50,53,54,72,73,74,44,52,45,51,46,47,70/76,77,78,79,39,80,81; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; shrinkwrap off; reg _leaf$1 esi; prio _cur$1 last; reg s899 ecx; counts entry=1000 fill L21#1=30/10 L24#1=1000/100 L26#1=30/0 L32#1=3/1000 L38#1=30/3 L39#1=300/100 L52#1=100/1 L60#2=0/1000 L60#3=10/30 L64#2=300/1 L66#1=300/1 L66#2=30/1 L91#1=30/3 L96#1=1000/1 L69#1=1000/0 L83#1=1000/0 L68#1=1/10
void __fastcall MdmRecalcArgSizeAndRegUsage(tagFUNC *func)
{
    MdmArgNode *cur = (MdmArgNode *)func->field_2c;
    MdmArgNode *leaf = cur;
    unsigned long *regs = MdmRegArgInfoAlloc();
    func->field_88 = regs;
    MdmRegArgInfoSave(regs);

    for (MdmNode *node = (MdmNode *)func->field_30; node; node = node->next) {
        leaf = (MdmArgNode *)node->data;
        leaf->field_1c = 0;
    }

    if (!(func->field_e4 & 0x80000)) {
        FgBuildFlowGraphMinimal(func, false);
        RgnPropagateRegionsThruFlowGraph(func);
    }
    MdmRegArgInfoClear();
    func->field_a4 = 0;

    for (MdmTuple *t = (MdmTuple *)func->graph->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        int op = t->opcode;
        if (op == 0x3eb)
            continue;
        if (op == 0x3ea) {
            for (unsigned r = 150; r <= 159; r++)
                SymAt(r * 0x64)->used |= 0x10;
            continue;
        }
        if (!(func->field_e4 & 0x80000)) {
            for (leaf = t->args; leaf; leaf = leaf->field_10) {
                int k = leaf->field_4;
                if (k == 2 || k == 8 || k == 6 || k == 5 || k == 7)
                    break;
            }
        }
        if (leaf != cur) {
            if (!cur->field_1c)
                cur->field_1c = MdmRegArgInfoAlloc();
            MdmRegArgInfoSave(cur->field_1c);
            if (leaf->field_1c)
                MdmRegArgInfoRestore(leaf->field_1c);
            else
                MdmRegArgInfoClear();
            cur = leaf;
        }

        int pass = 0;
        for (MdmTuple *l = t->src;; l = l->next) {
            if (!l) {
                if (pass++)
                    break;
                l = t->dst;
                if (!l)
                    break;
            }
            unsigned char kind = l->kind;
            tagSYM *s;
            if (kind == 1 && (s = l->reg) != 0 && s->field_8 == 1) {
                char *syms = tls_0.regSyms;
                int xmm = MscGetCorrespondingXMMRegister((tagSYM *)(syms + s->field_20 * 0x64), 1)->field_20;
                unsigned attr = RegAttrib[xmm];
                if (!(attr & 2) && (attr & 1))
                    ((tagSYM *)(syms + xmm * 0x64))->used |= 0x10;
            } else if (l->kind == 0xa && t->opcode != 0x10e) {  // read again: the original tests this after a failed kind 1 too
                tagSBVNEXTPOS pos;
                for (unsigned long reg = SbvNextEx((struct tagBV *)l->sym, &pos); reg != ~0UL; reg = NextOf(&pos)) {
                    if (RegAttrib[reg] & 1)
                        SymAt(MscGetCorrespondingXMMRegister(RegSym(reg), 1)->field_20 * 0x64)->used |= 0x10;
                }
            }
        }

        if (t->kind == 0xe) {
            unsigned size = t->field_48;
            if (size <= 0x20)
                size = 0x20;
            int most = size;
            if (most <= func->field_a4)
                most = func->field_a4;
            func->field_a4 = most;
        } else if (t->opcode == 0x549) {
            int most = func->field_a4;
            if (most < 0x10)
                most = 0x10;
            func->field_a4 = most;
        }
    }

    if (!cur->field_1c)
        cur->field_1c = MdmRegArgInfoAlloc();
    MdmRegArgInfoSave(cur->field_1c);
    unsigned long *used = ((MdmArgNode *)func->field_2c)->field_1c;
    MdmRegArgInfoClear();
    for (int i = 0; used[i]; i++)
        RegSym(used[i])->used |= 0x10;
}
