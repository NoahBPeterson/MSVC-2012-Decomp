// build: /O2
// Tuple::Free: gives a tuple back, and what belongs to it: operands, branch list entries, the lists of a switch or label.

class Tuple;
struct tagSYM;
struct tagBV;
enum tagMEMPOOL { MP_HEAP = 0 };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;             // 0x34, 3: a label
    char field_35[2];
    Tuple *label;                   // 0x37
    unsigned field_3b;
    int branchCount;                // 0x3f
};
#pragma pack(pop)

// What the vectoriser keeps for a loop.
struct LoopInfo {
    Tuple *field_0, *field_4;
    char field_8[0xc];
    Tuple *field_14;
    char field_18[4];
    Tuple *field_1c;
    char field_20[0x54];
    Tuple *field_74, *field_78, *field_7c;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind, flags;      // 0x0c
    unsigned char heap : 1;         // 0x0e
    unsigned char condition;
    Tuple *branch;                  // 0x10: of an entry of a label's branch list
    Tuple *tail;                    // 0x14: of the first entry of such a list, its last one
    Tuple *prev;                    // 0x18, the target of a case
    unsigned operandFlags;          // 0x1c
    unsigned short line, field_22;
    tagSYMBOL *symbol;              // 0x24
    tagBV *set;                     // 0x28
    union { tagSYMBOL *labelSymbol; Tuple *parameters; };   // 0x2c
    union { Tuple *src; Tuple *branches; };                 // 0x30
    Tuple *dst;                     // 0x34
    unsigned field_38;
    union { Tuple *list; Tuple *target; LoopInfo *loop; };  // 0x3c
    Tuple *cases;                   // 0x40
    unsigned field_44;
    unsigned short intrinNum;       // 0x48

    static void Free(Tuple *t);
    static void FreeList(Tuple *list);
    static void SetKind(Tuple *t, unsigned char kind);
    static void RemoveFromBranchList(Tuple *label, Tuple *branch);
};

extern const int TupKindSize[];
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) Tuple *tls_6fc[];     // freed tuples, by size
void PogoTupRemove(Tuple *t);
void SehFreeOPFINALLYCALL(Tuple *t);
void SehFreeOPFINALLYRET(Tuple *t);
void EhFreeOPPUSHSTATE(Tuple *t);
void EhFreeOPEHTRY(Tuple *t);
unsigned long MapOpcode(unsigned long op);
void SbvFree(tagBV *bv);

// Reads with an assertion: the original reads these again at every use (docs/codegen.md, *Reading fields*).
static __forceinline Tuple *LabelOf(tagSYMBOL *symbol)
{
    __assume(symbol != 0);
    return symbol->label;
}

static __forceinline Tuple *PreviousOf(LoopInfo *loop)
{
    __assume(loop != 0);
    return loop->field_14;
}

static __forceinline unsigned short IntrinOf(Tuple *t)
{
    unsigned short number = t->intrinNum;
    __assume(t != 0);
    return number;
}

static __forceinline unsigned kindMask(Tuple *t, unsigned mask)
{
    unsigned bits = (1u << t->kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

#define HAS_PREV(t) (kindMask(t, 0xaffff000) && (t)->kind != 0x1d)

// Tuple::FreeList, which the profile had inlined four times, each copy with counts of its own: hence a macro.
#define FREE_LIST(first)                                                    \
    {                                                                       \
        Tuple *list = first;                                                \
        Tuple *prev = 0;                                                    \
        int linked = 0;                                                     \
        if (list && HAS_PREV(list)) {                                       \
            prev = list->prev;                                              \
            linked = 1;                                                     \
        }                                                                   \
        Tuple *item;                                                        \
        while ((item = list) != 0) {                                        \
            if (linked && HAS_PREV(item))                                   \
                item->prev = prev;                                          \
            list = item->next;                                              \
            if (kindMask(item, 0xffe)) {                                  \
                if (kindMask(item, 0x60) && !(item->operandFlags & 0x8000)) { \
                    item->src = 0;                                          \
                    item->dst = 0;                                          \
                }                                                           \
            }                                                               \
            Free(item);                                                     \
        }                                                                   \
    }

// @ 0x100aa660 open 87% other: the original was compiled with a profile. With a guessed one (counts fill, a weight for each branch, frame align on, cse and ftail off at some sites) 20 instructions differ, 4 without the registers: the loop that searches the branch list is rotated here and not in the original (tried for(;;), while, accessors, the body of removefrombranchlist.cpp, an inlined copy, 32 weights), and the fourth operand list keeps `linked` in esi where the original has it on the stack and shifts 1 again; block order not searched
void Tuple::Free(Tuple *t)
{
    unsigned char kind = t->kind;
    if (tls_1073c)
        PogoTupRemove(t);
    do {
        switch (kind) {
        case 1: case 2: case 3: case 4: case 7: case 8: case 9: case 10: case 11:
        case 22: case 24: case 25: case 28: case 30:
            continue;
        case 5: case 6:
            if (t->src)
                Free(t->src);
            if (t->dst)
                Free(t->dst);
            continue;
        case 17:
            switch (t->opcode) {
            case 0x549: SehFreeOPFINALLYCALL(t); break;
            case 0x54a: SehFreeOPFINALLYRET(t); break;
            }
            if (t->src->kind == 4 && t->src->symbol->kind == 3 && LabelOf(t->src->symbol)) {
                // RemoveFromBranchList(label, t), which the profile had inlined.
                Tuple *label = LabelOf(t->src->symbol);
                Tuple *ref = label->branches;
                Tuple *removed;
                if (ref->branch == t) {
                    Tuple *next = ref->next;
                    label->branches = next;
                    if (next)
                        next->tail = ref->tail;
                    removed = ref;
                } else {
                    for (;;) {
                        Tuple *next = ref->next;
                        if (next->branch == t) {
                            removed = next;
                            break;
                        }
                        ref = next;
                    }
                    ref->next = removed->next;
                    Tuple *head = label->branches;
                    if (removed == head->tail)
                        head->tail = ref;
                }
                Free(removed);
                --label->labelSymbol->branchCount;
            }
            FREE_LIST(t->list)
            break;
        case 18:
            if (IntrinOf(t) == 0xba4) {
                SetKind(t, 14);
                t->opcode = MapOpcode(0x545);
            }
            break;
        case 19:
            if (t->target)
                RemoveFromBranchList(t->target, t);
            FreeList(t->cases);
            break;
        case 20:
            if (t->opcode >= 0x579) {
                switch (t->opcode) {
                case 0x579: EhFreeOPPUSHSTATE(t); break;
                case 0x57d: EhFreeOPEHTRY(t); break;
                case 0x58d: FreeList(t->list); break;
                }
            }
            break;
        case 21:
            if (tls_1073c == 2) {
                for (Tuple *p = t->list; p; p = p->next)
                    PogoTupRemove(p);
            }
            FreeList(t->list);
            break;
        case 12: case 13: case 14: case 15: case 16:
            break;
        case 23:
            FreeList(t->parameters);
            continue;
        case 26:
            FREE_LIST(t->branches)
            t->labelSymbol->label = 0;
            if (t->dst)
                FreeList(t->dst);
            continue;
        case 27:
            if (t->set)
                SbvFree(t->set);
            continue;
        case 29:
            RemoveFromBranchList(t->prev, t);
            continue;
        case 31:
            Free(t->loop->field_0);
            Free(t->loop->field_4);
            if (PreviousOf(t->loop))
                Free(PreviousOf(t->loop));
            Free(t->loop->field_1c);
            Free(t->loop->field_74);
            Free(t->loop->field_78);
            Free(t->loop->field_7c);
            continue;
        default:
            __assume(0);
        }
        // Every kind of instruction comes here; the others have continued below.
        FREE_LIST(t->src)
        FREE_LIST(t->dst)
    } while (0);
    if (t->heap) {
        Tuple **freed = &tls_6fc[TupKindSize[t->kind]];
        t->next = *freed;
        *freed = t;
    }
}
