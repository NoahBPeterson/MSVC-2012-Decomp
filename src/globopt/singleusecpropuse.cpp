// build: ltcg /O2
// Single-use copy propagation (globopt.obj): an instruction that reads a temporary is entered in the temporary's list
// of uses; where the temporary has one copy that defines it and this is its one use, the use may read what was copied.
#include "accessors.h"
#include "context.h"

enum FPMOperation { FPM_15 = 0x15 };

enum {
    OP_ASSIGN = 0x510,
    TYPE_POINTER = 5,
    TYPE_FLOAT = 6,
    TYPE_FLOAT_7 = 7,
};

// Tuple::cseState of an assignment during this pass.
enum {
    COPY_FOLDS = 0xa,                               // a use was found that this assignment can be folded into
    COPY_STAYS = 0xb,
};

class Tuple;
struct tagSYM;
struct tagGOPTLIST;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {
        tagSYM *sym;                                // 0x24
        struct {
            unsigned char field_24;
            unsigned char cseState;                 // 0x25: COPY_...
        };
    };
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char how);
};

struct tagSYM {
    TupleType type;                                 // 0x00
    void *symbol;                                   // 0x04
    unsigned char storage;                          // 0x08
    unsigned char field_9;
    unsigned char flag_a_0 : 1;                     // 0x0a
    unsigned char field_a_1 : 7;
    unsigned char field_b;
    tagSYM *root;                                   // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18
    char field_1c[8];
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char field_2c[0x24];
    tagGOPTLIST *folds;                             // 0x50: the assignments that can be folded into their use
    char field_54[8];
    tagGOPTLIST *defs;                              // 0x5c: the instructions that assign it
    tagGOPTLIST *uses;                              // 0x60: the instructions that read it
};

struct tagGOPTLIST {
    tagGOPTLIST *next;                              // 0x00
    void *item;                                     // 0x04
    Tuple *defined;                                 // 0x08: the operand a definition writes; the assignment of a fold
    Tuple *used;                                    // 0x0c: the operand a use reads; the instruction of a fold
};

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(cseState)
CHECKED_READ(definition)
CHECKED_READ(defs)
CHECKED_READ(uses)

extern TupleType g_103e792c;                        // the native integer type

void GoptListAlloc();
int ItfTotalInterf(Tuple *a, Tuple *b);
unsigned char GoptEquivable(TupleType a, TupleType b);
unsigned char GoptQuickInstrDominates(Tuple *a, Tuple *b);
unsigned char FPMOperationIsAllowed(FPMOperation operation);
bool SduHasFloat(Tuple *t);

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

// GoptListPush, inlined.
static __forceinline tagGOPTLIST *Push(tagGOPTLIST *list, void *item)
{
    if (!State()->freeNodes)
        GoptListAlloc();
    tagGOPTLIST *node = State()->freeNodes;
    State()->freeNodes = node->next;
    node->next = list;
    node->item = item;
    return node;
}

// The same, unless the item is in the list.
static __forceinline tagGOPTLIST *PushOnce(tagGOPTLIST *list, void *item)
{
    for (tagGOPTLIST *p = list; p; p = p->next)
        if (p->item == item)
            return list;
    return Push(list, item);
}

// The operand kinds that name a symbol (1, 2).
static __forceinline int IsSymRef(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    return mask;
}

static __forceinline int Overlaps(tagSYM *a, tagSYM *b)
{
    return a->root == b->root &&
           (a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset));
}

// A copy into a native integer of something other than an instruction 0x514 computes.
static __forceinline int IsCopyToNativeInteger(Tuple *copy, unsigned type)
{
    if (copy->opcode == OP_ASSIGN && type == g_103e792c.bits) {
        Tuple *src = copy->src;
        if (IsSymRef(src) && Read_definition(src->sym) && Read_definition(src->sym)->opcode != 0x514)
            return 1;
    }
    return 0;
}

static __forceinline unsigned BaseType(unsigned bits)
{
    return (bits >> 12) & 0x1f;
}

// Whether the use may read the copy's source instead of the copy's destination.
static __forceinline int CanReplaceUse(Tuple *copy, Tuple *dst, Tuple *use, Tuple *instr)
{
    if (Read_cseState(copy) == COPY_STAYS || !ItfTotalInterf(dst, use) || Read_sym(dst)->offset != Read_sym(use)->offset)
        return 0;
    unsigned dstType = dst->type.bits;              // not a TupleType: that would get its register before all integers
    if (BaseType(dstType) == TYPE_FLOAT || BaseType(dstType) == TYPE_FLOAT_7)
        return 0;
    if (use->type.BaseType() == TYPE_FLOAT || use->type.BaseType() == TYPE_FLOAT_7)
        return 0;
    if (State()->managed && (BaseType(dstType) == TYPE_POINTER || use->type.BaseType() == TYPE_POINTER) &&
        IsCopyToNativeInteger(copy, dstType))
        return 0;
    if (State()->profileMode == 1 && instr->kind == 0xe && use == instr->src && Read_kind(copy->src) == 4)
        return 0;
    if (!GoptEquivable(dst->type, use->type))
        return 0;
    if (Tuple::QuerySideEffectHelper(dst, 0) || (dst->kind == 2 && dst->sym->flag_a_0))
        return 0;
    if (Tuple::QuerySideEffectHelper(use, 1))
        return 0;
    if (!GoptQuickInstrDominates(copy, instr))
        return 0;
    if (!FPMOperationIsAllowed(FPM_15) && SduHasFloat(copy))
        return 0;
    return 1;
}

// Where the symbol has one definition and this one use: note that the use may read what is copied.
static __forceinline int ReplaceUse(tagSYM *sym, Tuple *use, Tuple *instr)
{
    if (!Read_defs(sym) || Read_defs(sym)->next || !Read_uses(sym) || Read_uses(sym)->next)
        return 0;
    Tuple *copy = (Tuple *)Read_defs(sym)->item;
    Tuple *dst = Read_defs(sym)->defined;
    if (!CanReplaceUse(copy, dst, use, instr))
        return 0;
    tagGOPTLIST *node = Push(sym->folds, sym);
    sym->folds = node;
    node->defined = copy;
    node->used = instr;
    if (copy->cseState == 0)
        copy->cseState = COPY_FOLDS;
    else
        copy->cseState = COPY_STAYS;
    return 1;
}

// Enter instr, which reads the symbol through the operand use. `merged`: only the list is wanted, and only while it
// has one entry; otherwise the single definition's copy is looked at, and all definitions stay where it cannot be used.
// @ 0x1010d710 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,68,69,70,71,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,52,50,49,51,53/54,55,56,57,58,59,60,61,62,63,64,65,66,67; lines docs/forced/1010d710.txt
void GoptSingleUseCpropUse(tagSYM *sym, Tuple *use, Tuple *instr, unsigned char merged)
{
    for (Tuple *t = instr->src; t; t = t->next) {
        if (IsSymRef(t) && (Read_sym(t) == sym || Overlaps(Read_sym(t), sym))) {
            if (merged) {
                if (sym->uses && sym->uses->next)
                    return;
                sym->uses = PushOnce(sym->uses, instr);
                sym->uses->used = use;
                return;
            }
            sym->uses = Push(sym->uses, instr);
            sym->uses->used = use;

            if (!ReplaceUse(sym, use, instr)) {
                for (tagGOPTLIST *p = Read_defs(sym); p; p = p->next)
                    ((Tuple *)p->item)->cseState = COPY_STAYS;
            }
            if (Read_uses(sym) && Read_uses(sym)->next) {
                for (tagGOPTLIST *p = Read_uses(sym); p; p = p->next)
                    p->used->operandFlags &= ~0x4000;
            }
            return;
        }
    }
}
