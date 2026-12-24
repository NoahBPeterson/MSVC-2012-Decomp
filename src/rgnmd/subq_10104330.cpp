// build: ltcg
// RgnMdHandleFuncletIssues: sets up the frame pointers of a funclet, links it to the frame of the
// function around it, and gives its first tuples their region.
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
class Tuple;
struct tagSYM {
    char field_0[0x20];
    unsigned long reg;                              // 0x20
    char field_24[0x64 - 0x24];
};
enum { KIND_LABEL = 0x1a };
class Tuple {
public:
    void *field_0;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char isInstr : 1;                      // 0x0d
    char field_e[2];
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    union { struct tagREGION *region; unsigned flags; };  // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union { tagSYMBOL *sym; tagSYM *symbol; };                  // 0x24
    tagSYM *reg;                                    // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    typedef void (__fastcall *INSERT)(Tuple *, Tuple *);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *Volatilize(Tuple *t, int how);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned scale, unsigned char how);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, INSERT insert, Tuple *where);
    static Tuple *MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, INSERT insert,
                             Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
};
enum REGIONKIND { RK_FUNCTION = 2, RK_TRY, RK_EXCEPT, RK_FINALLY, RK_FILTER, RK_7, RK_CATCH };
struct tagREGION {
    int id;                                         // 0x00
    int kind;                                       // 0x04
    Tuple *start;                                   // 0x08
    void *children;                                 // 0x0c
    tagREGION *parent;                              // 0x10
    char field_14[0xc];
    struct tagFUNC *func;                           // 0x20
    tagREGION *owner;                               // 0x24
    union { tagREGION *partner; Tuple *end; };      // 0x28
    char field_2c[0xc];
    int frameOffset;                                // 0x38
    char field_3c[0xc];
    struct tagFUNC *funclet;                        // 0x48
    char field_4c[0xc];
    unsigned flags;                                 // 0x58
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
    int dynamicSize;                                // 0x4c
    char field_50[0xc];
    unsigned char dynamic : 1;                      // 0x5c
    char field_5d[0x13];
    int field_70;
    char field_74[8];
    tagSYM *frame;                                  // 0x7c
    tagSYM *base, *secondBase;                      // 0x80
    char field_88[0x20];
    int field_a8;
    char field_ac[0x38];
    unsigned flags, flags2;                         // 0xe4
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
    char pad_10740[0x113f4 - 0x10740];
    tagSYM *regs;                                   // 0x113f4
    char pad_113f8[0x123f4 - 0x113f8];
    int managed;                                    // 0x123f4
};
// Defined here, so that the link puts it at the start of the thread block.
__declspec(thread) ThreadState tls_0;
extern TupleType g_103fa848;

__declspec(noreturn) void assert(const unsigned short *file, int line);
tagREGION *RgnFindContainingKind(tagREGION *, REGIONKIND);
tagREGION *RgnFindContainingFunclet(tagREGION *);

#define ASSERT(cond, line) \
    if (!(cond)) \
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\rgnmd.c", line);

// Accessors with __assume: the original reads these fields again where a plain `->` would be read once.
static __forceinline unsigned short Line(Tuple *t) { __assume(t != 0); return t->line; }
static __forceinline Tuple *Next(Tuple *t) { __assume(t != 0); return t->next; }

// The volatile store: the original reads the line again for the test.
#define SET_LINE(func, t) \
    { \
        *(volatile unsigned *)&tls_0.line = Line(t); \
        unsigned short number = (t)->line; \
        if (number) \
            tls_0.sourceLine = number + (func)->firstLine; \
    }

#define STACK_POINTER() Tuple::MakePhysReg(3, g_103fa848)

// The body for the link, which sees from it that the search leaves ecx (its argument) alone.
__declspec(noinline) Tuple *Tuple::FindNextOpcode(Tuple *t, unsigned long opcode)
{
    for (t = t->next; t; t = t->next)
        if (t->opcode == opcode)
            return t;
    return 0;
}

// The same for this one, which leaves edx alone.
__declspec(noinline) tagREGION *RgnFindContainingFunclet(tagREGION *region)
{
    for (;;) {
        if (!region)
            break;
        int kind = region->kind;
        if (kind == RK_FINALLY || kind == RK_FILTER || kind == RK_7 || kind == RK_CATCH || kind == RK_FUNCTION)
            break;
        region = region->parent;
    }
    return region;
}

// The other callers of FindNextOpcode search for other opcodes. One in this file keeps the link from giving the search
// only the 0x595 of the function below.
Tuple *FindLoopBodyStart(Tuple *t)
{
    return Tuple::FindNextOpcode(t, 0x528);
}

// The mask is kept in a local and returned by value: that keeps the original's `and` (a plain test becomes `test`).
static __forceinline int In(unsigned char kind, unsigned mask)
{
    unsigned found = (1 << kind) & mask;
    if (found)
        return found;
    return 0;
}

// @ 0x10104330 forced 0,1,2,3,4,5,6,8,9,7,10,11,22,23,24,25,26,39,40,41,42,43,44,12,13,14,15,16,17,18,20,21,19,32,33,34,35,36,37,59,38,54,55,50,27,48,49,56,57,28,29,30,31,58~,51,52,53,45,46,47,60,65/63,64,67,68,69,70,71,72,73,61,74,75,62,66,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90; lines docs/forced/10104330.txt
void RgnMdHandleFuncletIssues(tagREGION *region, tagFUNC *mainFunc)
{
    Tuple *second = 0;
    tagFUNC *funclet = region->funclet;
    Tuple *base = Tuple::MakePhysReg(funclet->base->reg, g_103fa848);
    if (funclet->base != funclet->secondBase)
        second = Tuple::MakePhysReg(funclet->secondBase->reg, g_103fa848);
    tagREGION *outer = RgnFindContainingKind(region, RK_FUNCTION);
    if (!outer)
        outer = mainFunc->region;

    Tuple *entry = Tuple::FindNext(funclet->graph->first->first, 0x17);
    Tuple *volatile kept = entry;       // volatile: the original loads it again from the stack after the line is set
    SET_LINE(funclet, entry);
    Tuple *body = kept;
    Tuple *start = Tuple::FindNextOpcode(body, 0x595);
    int offset = outer->frameOffset;
    if (mainFunc->dynamic)
        offset += mainFunc->dynamicSize;

    // The funclet makes its frame pointer from the stack pointer, unless it has set it already.
    Tuple *last;
    bool assigned = false;
    if (start != Next(body)) {          // the original has this test before the loop's own
        Tuple *t = Next(body);
        while (t != start) {
            if (t->opcode == 0x81 && t->src->reg == base->reg) {
                assigned = true;
                break;
            }
            t = t->next;
        }
    }
    if (assigned) {
        if ((funclet->dynamic || !(region->flags & 2) || region->kind == RK_CATCH) && offset) {
            ASSERT(start != Next(body), 0x80a);
            last = Tuple::MakeUnary(0x114, g_103fa848, base,
                                    Tuple::MakeEa(0x4fe, g_103fa848, 0, offset, STACK_POINTER(), 0),
                                    Tuple::InsertAfter, start);
            if (mainFunc->dynamic) {
                Tuple::MakeBinary(0xa, g_103fa848, base, base,
                                  Tuple::MakeIntConst(g_103fa848, -mainFunc->dynamicSize),
                                  Tuple::InsertAfter, last);
                int size = 0;
                if ((mainFunc->flags & 0x1000) || (mainFunc->flags2 & 0x100)) {
                    size = outer->frameOffset;
                    if ((mainFunc->flags2 & 0x4000000) && mainFunc->frame == &tls_0.regs[6])
                        size = 0;
                }
                if (size)
                    last = Tuple::MakeUnary(0x114, g_103fa848, second,
                                            Tuple::MakeEa(0x4fe, g_103fa848, 0, size, STACK_POINTER(), 0),
                                            Tuple::InsertAfter, start);
                else
                    last = Tuple::MakeUnary(0x13b, g_103fa848, second, STACK_POINTER(), Tuple::InsertAfter, start);
            }
        } else {
            last = Tuple::MakeUnary(0x13b, g_103fa848, base, STACK_POINTER(), Tuple::InsertAfter, start);
            if (mainFunc->dynamic)
                last = Tuple::MakeUnary(0x13b, g_103fa848, second, STACK_POINTER(), Tuple::InsertAfter, last);
        }
    } else {
        // It has no frame pointer: its operands are addressed from the stack pointer.
        ASSERT(!(region->flags & 3), 0x7ea);
        for (last = start->next; last; last = last->next) {
            ASSERT(last->kind != 0xe, 0x7ec);
            if (!last->isInstr)
                continue;
            for (Tuple *src = last->src; src; src = src->next) {
                if ((src->kind == 6 || src->kind == 5) && (src->opcode == 0x4fe || src->opcode == 0x4ff) &&
                    src->src->reg->reg == base->reg->reg) {
                    src->src = STACK_POINTER();
                    break;
                }
                if (src->kind == 3 && (src->opcode == 0x4fc || src->opcode == 0x500)) {
                    Tuple::ReplaceSrc(last, src,
                                      Tuple::MakeEa(0x4fe, g_103fa848, src->symbol, offset, STACK_POINTER(), 0));
                    break;
                }
                if (src->kind == 2 && (src->opcode == 0x4fc || src->opcode == 0x500)) {
                    Tuple::ReplaceSrc(last, src,
                                      Tuple::MakeIndir(0x4fe, g_103fa848, src->symbol, offset, STACK_POINTER(), 0, 1, 3));
                    break;
                }
            }
        }
    }

    if ((region->flags & 2) && region->kind != RK_CATCH) {
        Tuple *pointer;
        Tuple *volatile again;          // volatile: loaded again from the stack for the second use
        if (second) {
            pointer = second;
            again = second;
        } else {
            pointer = base;
            again = pointer;
        }
        tagREGION *containing = RgnFindContainingFunclet(region->parent);
        tagFUNC *owner = containing == outer ? containing->func : containing->funclet;
        Tuple *saved = Tuple::MakeIndir(0x4fe, g_103fa848, 0, owner->field_70 + 0x10 + owner->field_a8, pointer, 0, 1, 3);
        last = Tuple::MakeUnary(0x13b, g_103fa848, again, saved, Tuple::InsertAfter, last);
    }
    if ((region->flags & 1) && region->kind != RK_CATCH) {
        Tuple *pointer = second ? second : base;
        Tuple *saved = Tuple::MakeIndir(0x4fe, g_103fa848, 0, funclet->field_70 + (funclet->field_a8 + 0x10),
                                        Tuple::MakePhysReg(5, g_103fa848), 0, 1, 3);
        Tuple *store = Tuple::MakeUnary(0x13b, g_103fa848, saved, pointer, Tuple::InsertAfter, last);
        store->dst->flags |= 0x100;
        Tuple::Volatilize(store, 0);
    }

    for (Tuple *t = funclet->graph->first->first; t; t = t->next) {
        if (In(t->kind, 0xaffff000)) {
            if (t->region)
                break;
            tagREGION *owner = funclet->region;
            if (tls_0.managed)
                owner = 0;
            t->region = owner;
        }
    }
}
