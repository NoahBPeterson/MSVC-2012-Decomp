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
    __assume(t != 0);
    return mask;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline void CopyLoopList(Tuple *t, Tuple *copy, int which)
{
    LoopInfo *from = t->loop;
    if (from->lists[which]) {
        _ReadWriteBarrier();                    // the original reads the list twice
        LoopInfo *to = copy->loop;
        to->lists[which] = Tuple::CopyUniqueList(from->lists[which], &to->maps[which]);
    }
}

static __forceinline Tuple *LabelOf(Tuple *leaf)
{
    tagSYMBOL *symbol = leaf->symbol;
    Tuple *label = symbol->label;
    __assume(symbol != 0);
    return label;
}

// @ 0x100dacf0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,38,34,35,39,36,37,33,41,42,43,44,45,55,56,57,46,47,48,49,50,51,40/54,52,53,58,59,60,61,62,64,63,65,66,67,68,69; frame align on; counts entry=100000 switch@L9=1:60000,0:1000,2:10000,3:3000,4:5000,5:5000,6:500,7:500,9:500,10:500,11:1000,12:1000,16:1000,19:500,30:100,21:30,22:30,default:0 L17=10/90 L22=90/10 L32=99/1 L38=1/0 L40=95/5 L50=1/0 L56=10/90 L59=5/95 L61=10/90 L62=50/50 L62#2=90/10 L68=5/95 L74=10/90 L77=5/95 L79=90/10 L83=5/95 L87=90/10 L91=80/20 L93=1/0 L107=80/20 L107#2=50/50 L118=1/0 fill v@1=4:80000 vflags@1=2; prio _src$1 last; reg _lastSrc$1 edi; reg _firstDst$1 edi; prio _firstDst$1 first; reg _index$1 edi
Tuple *Tuple::Copy(Tuple *t, tagMEMPOOL pool)
{
    unsigned char kind = t->kind;
    Tuple *copy = Alloc(kind, pool);
    unsigned heap = copy->heap;
    int index = kind;
    memcpy(copy, t, TupKindSize[index]);
    copy->heap = heap;
    copy->next = 0;
    switch (index) {
    case 1: case 2:
        copy->operandFlags &= ~0x40c0;
        break;
    case 3: case 4: case 7: case 8: case 10: case 11:
        copy->operandFlags &= ~0x40;
        break;
    case 5: case 6: {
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
        unsigned char scale = t->scale;
        copy->operandFlags &= ~0x40;
        copy->scale = scale;
        break; }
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
        Tuple *firstSrc = t->src;
        if (firstSrc) {
            Tuple *lastSrc = Copy(firstSrc, MP_HEAP);
            copy->src = lastSrc;
            if (IsLeaf(lastSrc))
                lastSrc->operandFlags |= 0x40;
            for (Tuple *src = firstSrc->next; src; src = src->next) {
                if (IsLeaf(src) && (src->operandFlags & 0x80)) {
                    hasMemRefRegs = 1;
                } else {
                    Tuple *added = Copy(src, MP_HEAP);
                    lastSrc->next = added;
                    lastSrc = added;
                    if (IsLeaf(added))
                        added->operandFlags |= 0x40;
                }
            }
        }
        Tuple *firstDst = t->dst;
        if (firstDst) {
            Tuple *lastDst = Copy(firstDst, MP_HEAP);
            copy->dst = lastDst;
            if (IsLeaf(lastDst))
                lastDst->operandFlags |= 0x40;
            for (Tuple *dst = firstDst->next; dst; dst = dst->next) {
                Tuple *added = Copy(dst, MP_HEAP);
                lastDst->next = added;
                lastDst = added;
                if (IsLeaf(added))
                    added->operandFlags |= 0x40;
            }
        }
        if (hasMemRefRegs)
            AppendSrcInstrMemRefRegs(copy);

        unsigned char copyKind = copy->kind;
        if (copy->kind == 0x11 && HasBranchLabel(copy)) {
            AddToBranchList(LabelOf(copy->src), copy);
        } else if (copyKind == 0x13) {
            AddToBranchList(copy->target, copy);
            Tuple *last = 0;
            Tuple *first = 0;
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
