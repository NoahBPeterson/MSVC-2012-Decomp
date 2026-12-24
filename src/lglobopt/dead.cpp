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
enum tagMEMPOOL { POOL_8 = 8 };
void freemem(tagMEMPOOL pool);

class ValidateNoWorkerWrite;
template<class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
struct ThreadState {                                // named after the offset at which this file's link puts it
    char field_80[0xed2c - 0x80];
    tagTUPLIST *field_ed2c;                         // free list nodes
    char field_ed30[0x114c8 - 0xed30];
    int field_114c8;
};
extern __declspec(thread) ThreadState tls_80;

static __forceinline ThreadState *State() { ThreadState *state = &tls_80; __assume(state != 0); return state; }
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

// Whether the optimizer tracks the symbol of a leaf. Only assertions used the result: the original keeps the tests and the
// reads, which the volatile stands for.
static __forceinline unsigned char IsTracked(Tuple *leaf, int pass)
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
            return ((SymFlags *)&sym->flags_a)->tracked;
    }
    return 0;
}

// @ 0x1007bb90 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,43,44,45,46,47,54,55,56,57,58,59,60,42,48,49,68,69,61,62,63,64,65,66,67,50,51,52,53,73,70,71,72,74/75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96; lines docs/forced/1007bb90.txt
void LgoDeadCode(tagFUNC *func)
{
    int marker = 0;
    State()->field_ed2c = 0;
    tagTUPLIST *kill = 0;

    Tuple *t = (*func->body)->first;
    tagTUPLIST *work = 0;
    if (t) {
        do {
            marker = marker || IsMarker(t);
            if (!IsCandidate(t))
                continue;
            if (t->kind == 0xe || IsMarker(t) || t->kind == 0xf)
                continue;
            if (LmdIsSpecialInstr(t) || Tuple::QuerySideEffectHelper(t, 0))
                continue;
            if (LgoCanDeleteTup(t)) {
                tagTUPLIST *node = (tagTUPLIST *)MscListNew<tagSYMLIST>(8, (tagSYMLIST **)&State()->field_ed2c);
                node->next = kill;
                node->tuple = t;
                kill = node;
            }
        } while ((t = t->next) != 0);
        work = kill;
    }

    while (work) {
        tagTUPLIST *item = work;
        MscListUnlink<tagTUPLIST>(item, &work);
        LgoMarkTreeVisited(item->tuple, &work);
        item->next = State()->field_ed2c;
        State()->field_ed2c = item;
    }

    Tuple *first = (*func->body)->first;
    Tuple *instr = first;
    if (instr) {
        int pass = NoCodeGenPass.value;
        do {
            if (!IsCandidate(instr) || instr->opcode == 0x529 || instr->opcode == 0x52a)
                continue;
            for (Tuple *dst = instr->dst; dst; ) {
                // Both paths step on by themselves: the original still works out the flag, then nothing depends on it.
                if (IsTracked(dst, pass)) {
                    dst = dst->next;
                    continue;
                }
                dst = dst->next;
            }
        } while ((instr = instr->next) != 0);
    }
    if (marker)
        for (Tuple *t = first; t; t = t->next)
            if (IsMarker(t))
                for (Tuple *dst = t->dst; dst; dst = dst->next)
                    ;
    freemem(POOL_8);
}
