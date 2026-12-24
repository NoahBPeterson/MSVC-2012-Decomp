// build: /O2
// Tuple::Copy (tuple.obj): a new tuple of the same kind with the same contents, and copies of everything that belongs
// to the tuple: the operands of a memory reference, the operands of an instruction, the cases of a switch.

enum tagMEMPOOL { MP_HEAP = 0 };
class Tuple;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                               // 37
};
#pragma pack(pop)

// What the vectoriser keeps for a loop.
struct LoopInfo {
    char field_0[0x24];
    Tuple *lists[3];                            // 24
    char field_30[0x54 - 0x30];
    Tuple *maps[3];                             // 54
    char field_60[0xe8 - 0x60];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                // 04
    unsigned long opcode;                       // 08
    unsigned char kind, flags;                  // 0c
    unsigned char heap : 1;                     // 0e
    unsigned char field_e : 7;
    unsigned char condition;
    long high, low;                             // 10, 14: a case
    Tuple *prev;                                // 18: the target of a case
    unsigned operandFlags;                      // 1c
    unsigned short line, field_22;
    tagSYMBOL *symbol;                          // 24
    unsigned field_28, field_2c;
    Tuple *src, *dst;                           // 30, 34
    unsigned field_38;
    union {                                     // 3c
        Tuple *list;
        Tuple *target;
        LoopInfo *loop;
        unsigned char scale;
    };
    Tuple *cases;                               // 40

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *CopyUniqueList(Tuple *t, Tuple **map);
    static void AppendSrcInstrMemRefRegs(Tuple *t);
    static int HasBranchLabel(Tuple *t);
    static Tuple *AddToBranchList(Tuple *label, Tuple *branch);
    static Tuple *CopyCondSetterList(Tuple *t);
    static Tuple *MakeCaseListNext(Tuple *owner, Tuple *target, long low, long high, Tuple *next);
protected:
    static Tuple *Alloc(unsigned char kind, tagMEMPOOL pool);
};

extern const int TupKindSize[];
extern __declspec(thread) int tls_1073c;
void PogoTupCopy(Tuple *t, Tuple *copy, int flag);
void EhCopyOPPUSHSTATE(Tuple *t, Tuple *copy);
void SehCopyOPFINALLYCALL(Tuple *t, Tuple *copy);
void Vectorize_ShallowCopyDoLoop(Tuple *t, Tuple *copy);
char *getmem(unsigned, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);

static __forceinline int IsLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void MarkOperand(Tuple *t)
{
    if (IsLeaf(t))
        t->operandFlags |= 0x40;
}

static __forceinline Tuple *Read(Tuple *&list)
{
    __assume(&list != 0);
    return list;
}

static __forceinline void CopyLoopList(Tuple *t, Tuple *copy, int which)
{
    LoopInfo *from = t->loop;
    if (from->lists[which]) {
        LoopInfo *to = copy->loop;
        to->lists[which] = Tuple::CopyUniqueList(Read(from->lists[which]), &to->maps[which]);
    }
}

// @ 0x100dacf0 open 85%
Tuple *Tuple::Copy(Tuple *t, tagMEMPOOL pool)
{
    unsigned char kind = t->kind;
    Tuple *copy = Alloc(kind, pool);
    unsigned heap = copy->heap;
    memcpy(copy, t, TupKindSize[kind]);
    copy->heap = heap;
    copy->next = 0;
    switch (kind) {
    case 1:
    case 2:
        copy->operandFlags &= ~0x40c0;
        break;
    case 3: case 4: case 7: case 8: case 10: case 11:
        copy->operandFlags &= ~0x40;
        break;
    case 5: case 6:
        if (t->src) {
            copy->src = Copy(t->src, MP_HEAP);
            copy->src->operandFlags |= 0x40;
            copy->src->operandFlags |= 0x80;
        }
        if (t->dst) {
            copy->dst = Copy(t->dst, MP_HEAP);
            copy->dst->operandFlags |= 0x40;
            copy->dst->operandFlags |= 0x80;
        }
        copy->operandFlags &= ~0x40;
        copy->scale = t->scale;
        break;
    case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 31: {
        if (t->kind == 0x1f) {
            copy->loop = (LoopInfo *)getmem(MP_HEAP, sizeof(LoopInfo));
            Vectorize_ShallowCopyDoLoop(t, copy);
            CopyLoopList(t, copy, 0);
            CopyLoopList(t, copy, 1);
            CopyLoopList(t, copy, 2);
        } else if (t->kind == 0x15) {
            copy->list = CopyUniqueList(t->list, 0);
        } else if (t->kind == 0x14) {
            switch (t->opcode) {
            case 0x579:
                EhCopyOPPUSHSTATE(t, copy);
                break;
            case 0x58d:
                if (t->list)
                    copy->list = CopyUniqueList(t->list, 0);
                break;
            }
        } else if (t->opcode == 0x549) {
            SehCopyOPFINALLYCALL(t, copy);
        }

        unsigned char hasMemRefRegs = 0;
        Tuple *leaf = t->src;
        if (leaf) {
            Tuple *last = Copy(leaf, MP_HEAP);
            copy->src = last;
            MarkOperand(last);
            for (leaf = leaf->next; leaf; leaf = leaf->next) {
                if (IsLeaf(leaf) && (leaf->operandFlags & 0x80)) {
                    hasMemRefRegs = 1;
                } else {
                    last->next = Copy(leaf, MP_HEAP);
                    last = last->next;
                    MarkOperand(last);
                }
            }
        }
        leaf = t->dst;
        if (leaf) {
            Tuple *last = Copy(leaf, MP_HEAP);
            copy->dst = last;
            MarkOperand(last);
            for (leaf = leaf->next; leaf; leaf = leaf->next) {
                last->next = Copy(leaf, MP_HEAP);
                last = last->next;
                MarkOperand(last);
            }
        }
        if (hasMemRefRegs)
            AppendSrcInstrMemRefRegs(copy);

        unsigned char copyKind = copy->kind;
        if (copyKind == 0x11 && HasBranchLabel(copy)) {
            AddToBranchList(copy->src->symbol->label, copy);
        } else if (copyKind == 0x13) {
            AddToBranchList(copy->target, copy);
            Tuple *first = 0;
            Tuple *last = 0;
            for (Tuple *item = copy->cases; item; item = item->next) {
                Tuple *added = MakeCaseListNext(copy, item->prev, item->low, item->high, 0);
                if (first)
                    last->next = added;
                else
                    first = added;
                last = added;
            }
            copy->cases = first;
        }
        if (copy->kind == 0x11 && copy->list)
            copy->list = CopyCondSetterList(copy);
        copy->prev = 0;
        break;
    }
    case 22: case 23: case 24: case 25: case 26: case 27:
        copy->prev = 0;
        break;
    default:
        __assume(0);
    }
    if (tls_1073c && (t->flags & 1))
        PogoTupCopy(t, copy, 0);
    return copy;
}
