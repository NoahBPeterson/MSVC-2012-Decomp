// LoptRemoveEmptyLoop: delete a loop whose body only steps induction variables toward a
// region-constant bound (globlopt.obj). Adapted from the 2005 source.
class Tuple;
struct tagSYM;
struct tagGOPTLIST;
struct tagGRAPHNODE;
struct tagBLOCK;
struct tagGRAPHEDGE;
struct tagGRAPH;

struct tagBLOCK {
    tagBLOCK *next;        // 0
    char field_4[0x18];
    Tuple *first;          // 0x1c
    Tuple *end;            // 0x20
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *head;        // 0x14
    tagBLOCK *tail;        // 0x18
    char field_1c[0xc];
    Tuple *count;          // 0x28
    void *countCmp;        // 0x2c
    void *subsume;         // 0x30
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *fg;          // 8
};

class Tuple {
public:
    void *vtable;          // 0
    Tuple *next;           // 4
    unsigned long opcode;  // 8
    unsigned char kind;    // 0xc
    unsigned char flags;   // 0xd
    unsigned char field_e;
    unsigned char condition;
    unsigned type;         // 0x10
    int field_14;
    Tuple *prev;           // 0x18
    void *block;           // 0x1c
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char field_24b[4]; };  // 0x24
    tagSYM *reg;           // 0x28
    int field_2c;
    Tuple *src;            // 0x30
    Tuple *dst;            // 0x34
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    int field_5c;
    int field_60;

    static Tuple *FindUse(Tuple *t, Tuple **out);
    static Tuple *FindNextInstrBB(Tuple *t);
    static void Remove(Tuple *t, int flag);
    static void RemoveBranch(Tuple *branch);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static void Free(Tuple *t);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;            // 0x18
    char field_1c[0x44];
    tagGOPTLIST *uses;     // 0x60
};

struct tagBV { void *head; };

struct TlsState {
    char field_0[0xdd8c];
    tagBV *inductionVariable;  // 0xdd8c
    char field_dd90[0xddfc - 0xdd90];
    Tuple *finalCtl;           // 0xddfc
    char field_de00[0xde50 - 0xde00];
    unsigned char field_de50;  // 0xde50
    char field_de51[0x1073c - 0xde51];
    int profile;               // 0x1073c
};
extern __declspec(thread) TlsState tls_0;

unsigned char LoptIsLoopLiveOut(Tuple *t);
unsigned char LoptIsInductionVariable(Tuple *t);
unsigned char LoptIsRegionConstant(Tuple *t);
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
void GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *data);
Tuple *GoptGetUse(tagSYM *sym);
Tuple *GoptGetDef(tagSYM *sym);
void PogoTupCondToUncondBranch(Tuple *branch, int taken);
Tuple *SduRemoveNoEffectDef(Tuple *t);

static __forceinline int KindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The assignment that carries the variable's last value out of the loop, or none.
static __forceinline Tuple *FinalValue()
{
    TlsState *state = &tls_0;
    __assume(state != 0);
    return state->finalCtl;
}

// Finds the first tuple of the loop that is more than an assignment or a call argument.
static __forceinline bool FindLoopTest(tagLOOP *loop, tagBLOCK *&block, Tuple *&test)
{
    for (; block != loop->tail->next; block = block->next) {
        for (test = block->first->next; test != block->end; test = test->next) {
            if (!(test->flags & 1))
                continue;
            unsigned char group = test->field_24b[1];
            if (group != 4 && group != 1 && group != 2 && group != 0x12)
                return true;
            // The only value that may live on is the one the final-value assignment replaces.
            if (test->dst && LoptIsLoopLiveOut(test->dst)) {
                if (test->opcode != 0x510)
                    return false;
                if (!FinalValue())
                    return false;
                if (Tuple::CmpLeafs(FinalValue()->dst, test->dst))
                    return false;
            }
        }
    }
    return true;
}

static __forceinline bool StepsToConstant(tagLOOP *loop, tagBLOCK *&b, Tuple *&t, Tuple *&src, Tuple *&br)
{
    if (!FindLoopTest(loop, b, t))
        return false;
    if (t->opcode != 0x53d)
        return false;
    src = t->src;
    if (!LoptIsInductionVariable(src) || !LoptIsRegionConstant(src->next))
        return false;
    Tuple *use = Tuple::FindUse(t, &br);
    if (use->kind != 0x11) {  // br is stored on both paths: the original compares first
        br = use;
        return false;
    }
    br = use;
    return true;
}

// @ 0x101844c0 forced 0,6,7,11,12,13,14,22,23,24,55,8,10,25,1,4,5,15,56,19,20,58,17,18,9,29,30,31,32,34,35,36,37,42,44,50,51,52,21,39,40,41,57~,16,45,46,53,54,47,49~,26,27,2,28,3,33,38,48/43; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; speed off; counts entry=1000 bi@13.0=0:0:0 fill; prio _src$1 last; reg _br$1 eax; recalc _br$1 off; reg s349 eax; frame align pad
unsigned char LoptRemoveEmptyLoop(tagLOOP *loop, tagFUNC *func)
{
    tagBLOCK *head = loop->head;
    tagBLOCK *tail = loop->tail;
    Tuple *t = 0;
    Tuple *src;
    Tuple *br;

    if (!tls_0.inductionVariable->head)
        return 0;
    bool empty = false;
    tagBLOCK *b = loop->head;
    if (StepsToConstant(loop, b, t, src, br)) {
        // Only call arguments may stand between the comparison and its branch.
        Tuple *n = t->next;
        while (n->field_24b[1] == 4) {
            if (LoptIsLoopLiveOut(n->dst))
                break;
            n = n->next;
        }
        empty = n == br && !Tuple::FindNextInstrBB(br) && b == tail;
    }
    if (!empty) {
        if (FinalValue()) {
            Tuple *value = FinalValue()->src;
            if (KindMask(value) && value->sym->def)
                SduRemoveNoEffectDef(FinalValue()->src);
            Tuple::Remove(FinalValue(), 0);
        }
        return 0;
    }

    GrDeleteEdge(func->fg, GrFindEdge((tagGRAPHNODE *)tail, (tagGRAPHNODE *)head));
    tagSYM *sym = src->sym;
    sym->uses = GoptListRemove(sym->uses, t);
    Tuple::Remove(GoptGetUse(sym), 0);
    Tuple::Remove(GoptGetDef(sym), 0);
    Tuple::Remove(t, 0);
    Tuple *branch = br;
    if (tls_0.profile)
        PogoTupCondToUncondBranch(branch, 0);
    Tuple::RemoveBranch(branch);
    tls_0.field_de50 = 1;
    b = tail->next;
    for (Tuple *n = b->first->next; n != b->end; n = n->next)
        if (n->field_24b[1] == 1 && n->dst->sym == sym)
            n->field_24b[1] = 0;
    if (loop->count)
        Tuple::Free(loop->count);
    loop->count = 0;
    loop->countCmp = 0;
    loop->subsume = 0;
    Tuple *entryTuple = head->first->next;
    *(unsigned short *)((char *)entryTuple->field_2c + 0x47) &= 0xfffb;
    return 1;
}
