// Lowers what is left of exception handling in one function: the leave tuples that the region pass kept (0x548), the
// calls of finally handlers (0x549) and the end markers of handlers (0x577).
// build: ltcg

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short addressTaken : 1;                // 0x47
};
#pragma pack(pop)
struct tagBV;
class Tuple;
struct tagSYM {
    char field_0[0x20];
    unsigned long reg;                              // 0x20
};
enum { KIND_LABEL = 0x1a };
class Tuple {
public:
    void *field_0;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[3];
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    struct tagREGION *region;                       // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union { tagSYMBOL *sym; tagBV *regs; };         // 0x24
    int field_28, field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    typedef void (__fastcall *INSERT)(Tuple *, Tuple *);
    void set_region(tagREGION *region);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int how);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *sym);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, INSERT insert, Tuple *where);
    static Tuple *MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, INSERT insert,
                             Tuple *where);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *target, unsigned char flag,
                           INSERT insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *target, Tuple *b, Tuple *c,
                             INSERT insert, Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
};
enum REGIONKIND { RK_FUNCTION = 2, RK_TRY, RK_EXCEPT, RK_FINALLY, RK_FILTER, RK_7, RK_CATCH };
struct tagREGION {
    int id;                                         // 0x00
    int kind;                                       // 0x04
    Tuple *start;                                   // 0x08
    void *children;                                 // 0x0c
    tagREGION *parent;                              // 0x10
    char field_14[0x10];
    tagREGION *owner;                               // 0x24
    union { tagREGION *partner; Tuple *end; };      // 0x28
    char field_2c[0xc];
    int frameOffset;                                // 0x38
    char field_3c[0xc];
    struct tagFUNC *funclet;                        // 0x48
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;                            // 0x1c
};
struct FLOWGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    tagSYMBOL *sym;                                 // 0x00
    int field_4;
    FLOWGRAPH *graph;                               // 0x08
    char field_c[0x20];
    tagREGION *region;                              // 0x2c
    char field_30[0x18];
    int firstLine;                                  // 0x48
    char field_4c[0x30];
    tagSYM *frame;                                  // 0x7c
};
struct ThreadState {
    char pad_0[0xdcb0];
    int sourceLine;                                 // 0xdcb0
    char pad_dcb4[8];
    int line;                                       // 0xdcbc
    char pad_dcc0[0xc];
    tagFUNC *function;                              // 0xdccc
    char pad_dcd0[0x1073c - 0xdcd0];
    int instrument;                                 // 0x1073c
    char pad_10740[0x123f4 - 0x10740];
    int managed;                                    // 0x123f4
};
// Defined here, so that the link puts it at the start of the thread block.
__declspec(thread) ThreadState tls_0;
extern TupleType g_103fa83c, g_103fa848, g_103fa84c;

void RgnMdHandleFuncletIssues(tagREGION *, tagFUNC *mainFunc);
void LoAddCallSrcDst(Tuple *);
void SbvSetAll(tagBV *, unsigned long count);
void SbvClrBit(tagBV *, unsigned long bit);
void PogoMdProbeFinallyCall(Tuple *, Tuple *);
int PogoMdTupIsProbe(Tuple *);
tagSYMBOL *newlabel();

// The callees below are kept as calls; their bodies tell the link which arguments they read and which registers
// they leave alone.
__declspec(noinline) void Tuple::set_region(tagREGION *r)
{
    region = tls_0.managed ? 0 : r;
}

void Free(Tuple *);
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.line = t->line;
    _ReadWriteBarrier();        // the original reads the line again
    unsigned short number = t->line;
    if (number)
        tls_0.sourceLine = number + func->firstLine;
}

// The region around the try that a handler belongs to.
static __forceinline tagREGION *OuterRegion(tagREGION *r)
{
    if (r->kind == RK_TRY || r->kind == RK_FUNCTION || r->kind == RK_7)
        return r->parent;
    return r->parent->parent;
}

static __forceinline tagREGION *FindFuncletRegion(tagREGION *r)
{
    while (r) {
        if (r->kind == RK_FINALLY || r->kind == RK_FILTER || r->kind == RK_7 || r->kind == RK_CATCH ||
            r->kind == RK_FUNCTION)
            break;
        r = r->parent;
    }
    return r;
}

static __forceinline Tuple *FindReturn(tagFUNC *func)
{
    Tuple *ret;
    for (ret = func->graph->last->last; ret; ret = ret->prev)
        if (ret->kind == 0x16 && ret->opcode == 0x597)
            break;
    return ret;
}

// @ 0x101041b0 forced 0,1,2,21,9,22,3,4,5,6,7,8,10,20,11,12,16,19,17,13,18,14,15,66/67,68,69,36,37,47,48,49,60,61,62,64,65,38,39,50,51,57,40,41,52,53,58,59,42,43,54,55,56,63,44,45,46,23,24,25,32,33,26,27,28,34,35,29,30,31; speed off; counts entry=1000 fill L2=1/10 L4#1=1/1 L4#2=1/1 L9=1/50 L18=1/1 vflags@1=2 v@1=1:30000,2:3000,5:30000,7:30000 bi@249.0=0:0:0; frame align pad; reg _number$1 ecx; reg _number$1#2 edx; reg _ret$1 esi; reg t870 eax; reg __tls_index$1#1 ecx; reg __tls_index$1#2 ecx; reg __tls_index$1#3 ecx; reg __tls_index$1#4 ecx; reg __tls_array$1#1 edx; reg __tls_array$1#2 edx; reg __tls_array$1#3 edx; reg __tls_array$1#4 edx; reg __tls_array$1#5 ecx; order 8 2 < 1; order 16 2 < 1
void RgnMdLowerRemainingEH(tagFUNC *func, tagFUNC *mainFunc)
{
    if (func != mainFunc)
        RgnMdHandleFuncletIssues(func->region, mainFunc);
    if (!func->region->children && func->region->kind != RK_CATCH)
        return;
    Tuple *returnLabel = 0;
    Tuple *last = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != last; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x548: {
            SetLine(func, t);
            t->src->sym->addressTaken = 1;
            Tuple *load = Tuple::MakeUnary(0x114, g_103fa848, Tuple::MakePhysReg(1, g_103fa83c),
                                           Tuple::MakeCodeAddr(0x505, t->src->sym), Tuple::InsertAfter, t);
            load->set_region(t->region);
            if (!returnLabel) {
                returnLabel = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(FindReturn(func), returnLabel);
            }
            Tuple *leave = Tuple::MakeBranch(0x103, 0, returnLabel, 0, 0, Tuple::InsertAfter, load);
            leave->set_region(t->region);
            Tuple::Remove(t, 0);
            break;
        }
        case 0x549: {
            SetLine(func, t);
            tagREGION *handler = t->region->partner;
            tagFUNC *funclet = handler->funclet;
            Tuple *frameArg = Tuple::MakePhysReg(3, g_103fa848);
            Tuple *frame = Tuple::MakePhysReg(tls_0.function->frame->reg, g_103fa848);
            // Pushes a register, for the alignment of the stack.
            Tuple *push = Tuple::MakeBinary(0x2b5, g_103fa848, Tuple::MakePhysReg(2, g_103fa83c),
                                            Tuple::MakePhysReg(2, g_103fa83c), Tuple::MakePhysReg(2, g_103fa83c),
                                            Tuple::InsertBefore, t);
            push->set_region(handler->owner);
            tagREGION *outer = FindFuncletRegion(handler->parent);
            Tuple *move;
            if (outer->kind == RK_FUNCTION && outer->frameOffset)
                move = Tuple::MakeUnary(0x114, g_103fa848, frameArg,
                                        Tuple::MakeEa(0x4fe, g_103fa848, 0, -outer->frameOffset, frame, 0),
                                        Tuple::InsertBefore, t);
            else
                move = Tuple::MakeUnary(0x13b, g_103fa848, frameArg, frame, Tuple::InsertBefore, t);
            move->set_region(OuterRegion(handler));
            Tuple *target = Tuple::MakeCodeAddr(0x505, funclet->sym);
            Tuple *call = Tuple::MakeCall(0x18, g_103fa83c, Tuple::MakePhysReg(0x161, g_103fa84c), target, 0,
                                          Tuple::InsertBefore, t);
            call->set_region(OuterRegion(handler));
            LoAddCallSrcDst(call);
            Tuple *changed = call->dst->next;
            tagBV *regs = changed->regs;
            SbvSetAll(regs, 9);
            SbvClrBit(regs, 0);
            Tuple::ReplaceSrc(call, call->src->next, changed);
            if (tls_0.instrument)
                PogoMdProbeFinallyCall(t, call);
            Tuple::Remove(t, 0);

            // Go on behind the handler, unless control gets there anyway.
            Tuple *end = handler->end;
            Tuple *after = call;
            Tuple *follow = call;
            int instrument = tls_0.instrument;
            int probeSeen;
            if (instrument == 1)
                probeSeen = 0;
            for (;;) {
                follow = Tuple::FindNextLabelOrInstr(follow);
                if (instrument == 1) {
                    if (!probeSeen && PogoMdTupIsProbe(follow)) {
                        after = follow;
                        follow = Tuple::FindNextLabelOrInstr(follow);
                    }
                    probeSeen = 1;
                }
                if (!follow || follow->kind != KIND_LABEL) {
                    if (follow != end && end)
                        Tuple::MakeBranch(0x103, 0, end, 0, 0, Tuple::InsertAfter, after);
                    break;
                }
                if (follow == end)
                    break;
            }
            break;
        }
        case 0x577:
            Tuple::Remove(t, 0);
            break;
        }
    }
}
