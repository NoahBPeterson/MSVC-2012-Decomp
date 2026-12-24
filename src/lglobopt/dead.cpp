// build: ltcg /O2
// Dead code elimination: collects the instructions that can be deleted and marks the trees they are part of.

struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[8];
    unsigned char storage;                  // +8
    unsigned char flags_9;
    unsigned char flags_a;
    char field_b;
    tagSYMBOL *symbol;                      // +0xc
};

struct SymFlags { unsigned char low : 7, tracked : 1; };

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // +4
    unsigned long opcode;                   // +8
    unsigned char kind;                     // +0xc
    unsigned char flags;                    // +0xd
    unsigned char field_e, condition;
    unsigned type;                          // +0x10
    char field_14[0x10];
    union {                                 // +0x24
        tagSYM *sym;
        struct { unsigned char visited, intrinsic; };
    };
    char field_28[0xc];
    Tuple *dst;                             // +0x34

    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char flag);
};

struct tagBODY { char field_0[0x1c]; Tuple *first; };
struct tagFUNC { char field_0[8]; tagBODY **body; };
struct tagTUPLIST { tagTUPLIST *next; Tuple *tuple; };
struct tagSYMLIST;

template<class T> T *MscListNew(int size, T **freeList);
template<class T> void MscListUnlink(T *node, T **head);

int LmdIsSpecialInstr(Tuple *t);
int LgoCanDeleteTup(Tuple *t);
void LgoMarkTreeVisited(Tuple *t, tagTUPLIST **head);
void freemem(int pool);

extern int NoCodeGenPass;
struct ThreadState {                                // named after the offset at which this file's link puts it
    char field_80[0xed2c - 0x80];
    tagTUPLIST *field_ed2c;                         // free list nodes
    char field_ed30[0x114c8 - 0xed30];
    int field_114c8;
};
extern __declspec(thread) ThreadState tls_80;

static __forceinline unsigned char Visited(Tuple *t) { unsigned char v = t->visited; __assume(t != 0); return v; }
static __forceinline unsigned char StorageOf(tagSYM *s) { return *(unsigned char volatile *)&s->storage; }
static __forceinline unsigned char IntrinsicOf(Tuple *t) { unsigned char i = t->intrinsic; __assume(t != 0); return i; }
static __forceinline bool IsMarker(Tuple *t) { return t->kind == 0x15 && t->opcode == 0x555; }

// The instructions that dead code elimination looks at.
static __forceinline bool IsCandidate(Tuple *t)
{
    if (Visited(t))
        return false;
    if (!(t->flags & 1))
        return false;
    if (IsMarker(t))
        return false;
    if (t->opcode != 0x577) {
        if (t->opcode == 0x54e || t->opcode == 0x54d || t->opcode == 0x54c || t->opcode == 0x547)
            return false;
        if (t->kind == 0x14 && !(t->opcode == 0x574 || t->opcode == 0x58f || t->opcode == 0x583
                || t->opcode == 0x571 || t->opcode == 0x56f || t->opcode == 0x573))
            return false;
    }
    if (tls_80.field_114c8 && IntrinsicOf(t) == 0x12)
        return false;
    if (t->kind == 0x11)
        return false;
    return true;
}

// Only assertions used the result: the original keeps the tests and the reads, which the volatile stands for.
static __forceinline int IsTracked(Tuple *leaf, int pass)
{
    if (pass) {
        if (leaf->kind == 1)
            return 1;
        if (leaf->kind == 2)
            return *(int volatile *)&leaf->sym;
        return 0;
    }
    if (leaf->kind == 1)
        return 1;
    if (leaf->kind == 2) {
        tagSYM *sym = leaf->sym;
        __assume(sym != 0);
        if (sym->symbol->field_10 == 0
                && (StorageOf(sym) == 4 || StorageOf(sym) == 5 || StorageOf(sym) == 3 || StorageOf(sym) == 6)
                && (sym->flags_9 & 2))
            return ((SymFlags volatile *)&sym->flags_a)->tracked;
    }
    return 0;
}

// @ 0x1007bb90 open 87% regalloc: every block is there; cse off at L0#4 and L0#8 gives the thread variable's address as in the original, frame align pad the frame, prio _marker$1 first and reg _marker$1 edi the marker; left are registers of the first and the third loop, a dead shr and the block order
void LgoDeadCode(tagFUNC *func)
{
    tls_80.field_ed2c = 0;
    tagTUPLIST *kill = 0;
    int marker = 0;

    for (Tuple *t = (*func->body)->first; t; t = t->next) {
        marker = marker || IsMarker(t);
        if (!IsCandidate(t))
            continue;
        if (t->kind == 0xe || IsMarker(t) || t->kind == 0xf)
            continue;
        if (LmdIsSpecialInstr(t) || Tuple::QuerySideEffectHelper(t, 0))
            continue;
        if (LgoCanDeleteTup(t)) {
            tagTUPLIST *node = (tagTUPLIST *)MscListNew<tagSYMLIST>(8, (tagSYMLIST **)&tls_80.field_ed2c);
            node->next = kill;
            node->tuple = t;
            kill = node;
        }
    }

    tagTUPLIST *work = kill;
    while (work) {
        tagTUPLIST *node = work;
        MscListUnlink<tagTUPLIST>(node, &work);
        LgoMarkTreeVisited(node->tuple, &work);
        node->next = tls_80.field_ed2c;
        tls_80.field_ed2c = node;
    }

    Tuple *first = (*func->body)->first;
    int pass = NoCodeGenPass;
    for (Tuple *t = first; t; t = t->next) {
        if (!IsCandidate(t) || t->opcode == 0x529 || t->opcode == 0x52a)
            continue;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            IsTracked(dst, pass);
        }
    }
    if (marker)
        for (Tuple *t = first; t; t = t->next)
            if (IsMarker(t))
                for (Tuple *dst = t->dst; dst; dst = dst->next)
                    ;
    freemem(8);
}
