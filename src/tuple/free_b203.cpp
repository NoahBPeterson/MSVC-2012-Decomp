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

// Is the kind one of those in the mask? The kind goes through a local: the original works 1 << kind out anew each time.
template <int Place>
static __forceinline unsigned kindMask(Tuple *t, unsigned mask)
{
    unsigned char kind = t->kind;
    unsigned bits = (1u << kind) & mask;
    __assume(bits <= mask);
    if (!bits)
        return 0;
    return bits;
}

// Tuple::FreeList, which the profile had inlined four times; Place tells the copies apart, each has counts of its own.
template <int Place>
static __forceinline void FreeListInline(Tuple *list)
{
    Tuple *prev = 0;
    int linked = 0;
    if (list && kindMask<Place * 4>(list, 0xaffff000) && list->kind != 0x1d) {
        prev = list->prev;
        linked = 1;
    }
    Tuple *item;
    while ((item = list) != 0) {
        if (linked && kindMask<Place * 4 + 1>(item, 0xaffff000) && item->kind != 0x1d)
            item->prev = prev;
        list = item->next;
        if (kindMask<Place * 4 + 2>(item, 0xffe)) {
            if (kindMask<Place * 4 + 3>(item, 0x60) && !(item->operandFlags & 0x8000)) {
                item->src = 0;
                item->dst = 0;
            }
        }
        Tuple::Free(item);
    }
}

// The counts are measured in the original, but not the weights of the big switch: those are set by hand.
// @ 0x100aa660 forced 0,1,2,3,4,54,55,56,61,62,63,64,65,67,72,73,77,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,47,48,49,50,51,98,102,114,115,34,35,32,33,46,97,68,69,70,71,74,78,79,83,87,88,52,39,40,66,5,6,7,41,42,43,116,44,45,117,119,59,36,37,38,118,103,104,108,112,113,99,53/60,89,90,91,100,101,105,106,107,109,110,111,57,58,75,76,80,81,82,84,85,86,92,93,94,95,96,30,31; frame align on; counts entry=6575936 bi@69.0=0:0:0 fill L3#1=6575937/0 L13#1=181000/590 L50#1=27053/54 L56#1=1/131 L68#1=132/0 switch@L6=5:181590,12:630948,17:71222,18:27107,19:132,20:61106,21:132,23:45035,26:120852,27:0,29:132,31:162,default:0,1:5437519 v@2=2:0,4:0,5:71222 v@3=1:55653,2:1587,4:8,6:341,7:3517; reg t1317 ecx; reg t1289 ecx; prio _linked$1#3 76; slot _prev$1$3859 -12; slot _linked$1$3860 -8; slot _prev$1$3867 -12; slot _linked$1$3868 -8; lines docs/forced/100aa660.txt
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
        case 12: case 13: case 14: case 15: case 16:
            break;
        case 17: {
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
                    while (ref->next->branch != t)
                        ref = ref->next;
                    removed = ref->next;
                    ref->next = removed->next;
                    Tuple *head = label->branches;
                    if (removed == head->tail)
                        head->tail = ref;
                }
                Free(removed);
                --label->labelSymbol->branchCount;
            }
            FreeListInline<0>(t->list);
            break;
        }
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
            switch (t->opcode) {
            case 0x579: EhFreeOPPUSHSTATE(t); break;
            case 0x57d: EhFreeOPEHTRY(t); break;
            case 0x58d: FreeList(t->list); break;
            }
            break;
        case 21:
            if (tls_1073c == 2) {
                for (Tuple *p = t->list; p; p = p->next)
                    PogoTupRemove(p);
            }
            FreeList(t->list);
            break;
        case 23:
            FreeList(t->parameters);
            continue;
        case 26:
            FreeListInline<3>(t->branches);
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
        FreeListInline<1>(t->src);
        FreeListInline<2>(t->dst);
    } while (0);
    if (t->heap) {
        Tuple **freed = &tls_6fc[TupKindSize[t->kind]];
        t->next = *freed;
        *freed = t;
    }
}
