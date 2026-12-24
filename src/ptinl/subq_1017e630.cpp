// build: ltcg
// Finishing the remainder of a partially inlined function: replace the inlinee's
// body with the remainder and wire the entries through a switch.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;

enum { TUPLE_IS_INSTR = 1 };            // Tuple::flags

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// tuple.h's layout, declared here because that header has no MakeTmpCompare that takes the opcode.
class Tuple {
public:
    typedef void (*Insert)(Tuple *where, Tuple *t);

    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    unsigned operandFlags;          // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    int field_28;
    Tuple *parameters;              // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static void Remove(Tuple *t, int how);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *a, Tuple *b, Tuple *c, Insert insert,
                             Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *destination; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };
struct tagBLOCKLIST { tagBLOCK *block; tagBLOCKLIST *next; int field_8; };
struct tagSYM {
    char field_0[0xc];
    void *base;                     // 0x0c
    char field_10[0x14];
    int size;                       // 0x24
    int offset;                     // 0x28
};
struct tagEHFLAG { tagEHFLAG *next; tagSYM *sym; };
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 lo;
    __int64 hi;
    Tuple *label;
    char field_20[0x28];
};
struct tagPROBEINFO {
    char field_0[0x16];
    unsigned short field_16;
    char field_18[8];
    __int64 taken;                  // 0x20
    __int64 notTaken;               // 0x28
};
enum tagMEMPOOL { POOL_9 = 9 };
enum POGOBRANCHTYPE { PBT_3 = 3 };

// noalias, on three of these: the original was linked as a whole program and knew that they keep no address of
// `entries`, `pending` and `total`, whose stack slots serve other variables too.
__declspec(noalias) void PtInlCodeMotion(tagFUNC *, tagBLOCKLIST **, unsigned long *);
tagBV *BvAllocPbv(tagMEMPOOL);
void PtInlFindRemainderParams(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
Tuple *PtInlUpdateEntryParamList(tagFUNC *, Tuple *, tagBV *, tagBV *, tagBV *, unsigned long);
void SbvFree(tagBV *);
void PtInlClearFuncAttribs(tagFUNC *);
void RdrSetXmmFlagsFromTuple(tagFUNC *, Tuple *);
__declspec(noalias) void PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int);
void PtInlKeepBlock(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *);
__declspec(noalias) int PogoGetProfileCount(unsigned, __int64 *);
tagPROBEINFO *PogoSetBranchInfo(Tuple *, POGOBRANCHTYPE, unsigned);
Tuple *SwGenSwitch(casenode_st *, Tuple *);
char *getmem(unsigned, unsigned);

extern TupleType g_103ea4a0;                     // the common tuple type 0x1004

// The thread's compiler state, as far as it is used here.
struct ThreadState {
    char field_0[0xdb14];
    Tuple *ehFlagInits;             // 0xdb14: the last instruction that clears an EH flag
    char field_db18[0xdb4c - 0xdb18];
    tagEHFLAG *ehFlags;             // 0xdb4c
    char field_db50[0x1073c - 0xdb50];
    int profileMode;                // 0x1073c: 0 none, 2 a profile is used
};
__declspec(thread) ThreadState tls_0;

// src/tuple/finddstsym.cpp. Its body is here because the link then knows that the call writes no memory: `sym` stays
// valid over it in the inner loop below, and is read again from the flag where c2 has no register for it.
__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s->base == sym->base && (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// @ 0x1017e630 forced 0,11,12,13,14,15,16,17,18,19,21,22,23,27,44,45,20,1,24/2,3,4,8,5,6,7,9,10,25,26,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; order 0 8 < 7
void PtInlFinishRemainder(tagFUNC *f, tagBLOCKLIST *list, unsigned long count)
{
    Tuple *start;
    tagBLOCKLIST *entry;
    {
        tagBLOCKLIST *entries = list;
        start = Tuple::FindNext(f->graph->first->marker, 0x17);
        for (tagEHFLAG *flag = tls_0.ehFlags; flag; flag = flag->next) {
            tagSYM *sym = flag->sym;
            for (Tuple *t = start->next; t; t = t->next) {
                if ((t->flags & TUPLE_IS_INSTR) && Tuple::FindDstSym(t, sym)) {
                    Tuple::Remove(t, 0);        // the first instruction that stores into the flag
                    break;
                }
            }
        }
        if (tls_0.profileMode == 0)
            PtInlCodeMotion(f, &entries, &count);
        entry = entries;
    }
    tagBV *used = BvAllocPbv(POOL_9);
    used->pool = 9;
    tagBV *defined = BvAllocPbv(POOL_9);
    defined->pool = 9;
    PtInlFindRemainderParams(f, entry, used, defined);
    tagBV *dropped = BvAllocPbv(POOL_9);
    dropped->pool = 9;
    Tuple *selector = PtInlUpdateEntryParamList(f, start, used, defined, dropped, count);
    SbvFree(used);
    PtInlClearFuncAttribs(f);
    Tuple *pending = 0;
    for (Tuple *param = start->parameters; param; param = param->next)
        RdrSetXmmFlagsFromTuple(f, param);
    tagBLOCK *last = f->graph->last->next;
    tagBLOCK *blk = f->graph->first->next;
    if (blk != last) {
        do {
            tagBLOCK *next = blk->next;
            if (blk->flags & 2) {
                PtInlKeepBlock(f, blk, pending, defined, dropped);
                pending = 0;
            } else {
                PtInlDeleteBlock(f, blk, &pending, 1);
            }
            blk = next;
        } while (blk != last);
    }
    SbvFree(defined);
    SbvFree(dropped);
    tls_0.ehFlagInits = start;
    for (tagEHFLAG *flag = tls_0.ehFlags; flag; flag = flag->next) {
        Tuple *init = Tuple::MakeUnary(0x510, g_103ea4a0, Tuple::MakeSym(0x4fc, g_103ea4a0, flag->sym),
                                       Tuple::MakeIntConst(g_103ea4a0, 0), Tuple::InsertAfter, tls_0.ehFlagInits);
        tls_0.ehFlagInits = init;
        _ReadWriteBarrier();            // the pointer is read from the thread's block again below
        init->line = 0;
        tls_0.ehFlagInits->dst->operandFlags |= 0x2000;
    }
    if (count > 1) {
        if (tls_0.profileMode == 2) {
            // A chain of compares, each with its count: `total` is what is left for the entries behind it.
            __int64 total;
            PogoGetProfileCount(0, &total);
            unsigned index = 0;
            Tuple *after = f->graph->first->last->prev;
            for (; entry; entry = entry->next, index++) {
                __int64 taken = entry->field_8;
                if (entry->next == 0) {
                    after = Tuple::MakeBranch(0x547, 0, Tuple::FindOrMakeAnAdjacentLabel(entry->block->marker), 0, 0,
                                              Tuple::InsertAfter, after);
                } else {
                    Tuple *compare = Tuple::MakeTmpCompare(0x53d, g_103ea4a0, selector,
                        Tuple::MakeIntConst(g_103ea4a0, index), Tuple::InsertAfter, after);
                    after = Tuple::MakeBranch(0x546, 1, Tuple::FindOrMakeAnAdjacentLabel(entry->block->marker),
                                              compare->dst, compare, Tuple::InsertAfter, compare);
                    tagPROBEINFO *probe = PogoSetBranchInfo(after, PBT_3, 0);
                    probe->taken = taken;
                    total -= taken;
                    probe->notTaken = total;
                    probe->field_16 |= 0x10;
                }
            }
        } else {
            casenode_st *cases = 0;
            casenode_st *prev = 0;
            unsigned index = 0;
            for (; entry; entry = entry->next, index++) {
                casenode_st *node = (casenode_st *)getmem(8, sizeof(casenode_st));
                node->prev = prev;
                if (prev)
                    prev->next = node;
                else
                    cases = node;
                node->lo = node->hi = index;
                prev = node;
                node->label = Tuple::FindOrMakeAnAdjacentLabel(entry->block->marker);
                node->next = 0;
            }
            Tuple *assign = Tuple::MakeUnary(0x510, g_103ea4a0, Tuple::MakeTmpVar(g_103ea4a0), selector,
                                             Tuple::InsertBefore, f->graph->first->last);
            SwGenSwitch(cases, assign);
        }
    } else {
        Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(entry->block->marker);
        Tuple::MakeBranch(0x547, 0, label, 0, 0, Tuple::InsertBefore, f->graph->first->last);
    }
}
