// build: ltcg
// Moves the final values of induction variables behind the loop: x = init + count * step.
#include "accessors.h"
struct tagLOOP;
struct tagFUNC;
struct tagBV;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSBVNEXTPOS {            // an iterator over the bits of a sparse bit vector
    void *node;
    unsigned bits[2];
};

class Tuple {
public:
    int field_0;
    Tuple *next;                  // 0x04
    unsigned long opcode;         // 0x08
    unsigned char kind;           // 0x0c
    unsigned char field_d[3];
    TupleType type;               // 0x10
    char field_14[0x10];
    union {
        tagSYM *sym;              // 0x24: of a leaf
        struct {
            unsigned char field_24;
            unsigned char duKind; // 0x25: of an instruction
        };
    };
    char field_28[8];
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void MoveBefore(Tuple *where, Tuple *t);
    static void ChangeSDSUtoSDMU(Tuple *t);
};

struct tagGOPTLIST {
    tagGOPTLIST *next;            // 0x00
    Tuple *tuple;                 // 0x04
};

CHECKED_READ(def)
struct tagSYM {
    char field_0[0x18];
    Tuple *def;                   // 0x18
    char field_1c[0x40];
    tagGOPTLIST *uses;            // 0x5c
    tagGOPTLIST *defs;            // 0x60
};

struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;                  // 0x20
};

struct tagLOOP {
    char field_0[0x10];
    tagBLOCK *landingPad;         // 0x10
    char field_14[0x14];
    Tuple *count;                 // 0x28
    Tuple *branch;                // 0x2c
};

// The compiler's thread state, as far as this file uses it.
struct ThreadState {
    char field_f0[0xdd88 - 0xf0];
    unsigned long loopCountKey;   // 0xdd88
    tagBV *inductionVars;         // 0xdd8c
    char field_dd90[0xddc0 - 0xdd90];
    tagGOPTLIST *field_ddc0;
    tagGOPTLIST *field_ddc4;
    tagGOPTLIST *field_ddc8;
    tagGOPTLIST *field_ddcc;
    Tuple *field_ddd0;
    Tuple *field_ddd4;
    char field_ddd8[0xddfc - 0xddd8];
    Tuple *field_ddfc;
    char field_de00[0xde54 - 0xde00];
    Tuple *landingPadEnd;         // 0xde54
};
extern __declspec(thread) ThreadState tls_f0;

// By pointer: a load through another pointer then stays behind the stores to the state, as in the original.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_f0;
    __assume(state != 0);
    return state;
}

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned long key);
void LoptOptimizeLandingPadPhase1(tagLOOP *loop, tagFUNC *func);
Tuple *LoptConvertLoopCount(tagLOOP *loop, TupleType type, tagFUNC *func);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *item);
void GoptRemove(Tuple *t);
unsigned char GoptInstrDominates(Tuple *a, Tuple *b);
void LoptChangeLeafType(Tuple *t, TupleType type);
unsigned char LoptIsLoopLiveOut(Tuple *t);
unsigned char LoptIsInductionVariable(Tuple *t);

// Here for the registers it leaves alone; cse.cpp has the matched copy.
__declspec(noinline) unsigned char GoptIsOnList(tagGOPTLIST *list, Tuple *t)
{
    for (; list; list = list->next) {
        if (list->tuple == t)
            return 1;
    }
    return 0;
}

// Whether the leaf is a symbol or a register.
static __forceinline int HasSym(Tuple *t)
{
    int kinds = 1 << t->kind & 6;
    if (!kinds)
        return 0;
    return kinds;
}

// @ 0x10157220 forced 0,35,1,2,32,33,34,3,4,5,19,20,21,22,23,24,25,26,27,28,29,30,31,6,7,8,9,10,11,12,13,14,15,16,18/17; spill _changed$1; reg s1100 eax; reg _copy$1#1 ecx
void LoptHoistFinalValues(tagLOOP *loop, tagFUNC *func)
{
    tagSBVNEXTPOS pos;
    if (loop->count == 0)
        return;
    unsigned char changed = 0;
    State()->field_ddc0 = 0;
    State()->field_ddc4 = 0;
    State()->field_ddc8 = 0;
    State()->field_ddcc = 0;
    State()->field_ddd0 = (Tuple *)-1;
    State()->field_ddd4 = (Tuple *)-1;
    State()->landingPadEnd = loop->landingPad->last;
    for (unsigned long key = SbvNextEx(State()->inductionVars, &pos); key != -1; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        if (!sym->uses || sym->uses->next)
            continue;
        if (sym->defs && !sym->defs->next) {
            Tuple *def = sym->defs->tuple;
            Tuple *use = sym->uses->tuple;
            if (def->duKind != 4 || use->duKind != 4)
                continue;
            if (def->opcode != 0x52c || use->opcode != 0x510)
                continue;
            Tuple *final = use->dst;
            if (!LoptIsLoopLiveOut(final) || !GoptInstrDominates(use, loop->branch) || State()->loopCountKey == key)
                continue;
            Tuple *step = def->src->next;
            TupleType type = use->type;
            LoptChangeLeafType(step, type);
            Tuple *t = Tuple::MakeTmpBinary(0x52e, type, LoptConvertLoopCount(loop, type, func), step,
                                            Tuple::InsertBefore, State()->landingPadEnd);
            t = Tuple::MakeTmpBinary(def->opcode, type, final, t->dst, Tuple::InsertBefore, State()->landingPadEnd);
            Tuple::MakeUnary(use->opcode, type, final, t->dst, Tuple::InsertBefore, State()->landingPadEnd);
            changed = 1;
            sym->uses = GoptListRemove(sym->uses, use);
            Tuple *src = use->src;
            if (LoptIsInductionVariable(src)) {
                tagSYM *iv = src->sym;
                iv->defs = GoptListRemove(iv->defs, use);
            }
            src = use->src;
            if (HasSym(src) && Read_def(src->sym))
                Tuple::ChangeSDSUtoSDMU(Read_def(src->sym));
            GoptRemove(use);
            def->duKind = 0;
            Tuple::MoveBefore(State()->landingPadEnd, def);
        } else if (sym->defs) {
            tagGOPTLIST *second = sym->defs->next;
            if (!second || second->next || !GoptIsOnList(sym->defs, loop->branch))
                continue;
            Tuple *copy = sym->uses->tuple;
            Tuple *sum = sym->defs->tuple;
            if (sum == loop->branch)
                sum = second->tuple;
            if (sum->duKind != 4 || copy->duKind != 4)
                continue;
            if (sum->opcode != 0x52c || copy->opcode != 0x510)
                continue;
            Tuple *value = copy->dst;
            if (!LoptIsLoopLiveOut(value) || !GoptInstrDominates(copy, loop->branch))
                continue;
            Tuple *step = sum->src->next;
            TupleType type = copy->type;
            LoptChangeLeafType(step, type);
            Tuple *t = Tuple::MakeTmpBinary(0x52e, type, LoptConvertLoopCount(loop, type, func), step,
                                            Tuple::InsertBefore, State()->landingPadEnd);
            t = Tuple::MakeTmpBinary(sum->opcode, type, value, t->dst, Tuple::InsertBefore, State()->landingPadEnd);
            t = Tuple::MakeUnary(copy->opcode, type, value, t->dst, Tuple::InsertBefore, State()->landingPadEnd);
            changed = 1;
            State()->field_ddfc = t;
        }
    }
    if (changed)
        LoptOptimizeLandingPadPhase1(loop, func);
}
