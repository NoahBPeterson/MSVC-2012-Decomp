// build: ltcg /O2
// SsaPrunePhis: removes the phis that no instruction uses. In a file of its own because the original is built for speed.

struct tagSYM {
    char field_0[8];                // 0x00
    unsigned char kind;             // 0x08  1: a register
    char field_9[3];                // 0x09
    int field_c[5];                 // 0x0c
    unsigned number;                // 0x20
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned type;                  // 0x10
    int field_14;                   // 0x14  a def number with a tag, or a pointer to a definition
    Tuple *prev;                    // 0x18  ud_link: the definition of a use, the phi of a phi def
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    unsigned char field_24;         // 0x24  visited bit
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    tagSYM *sym;                    // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c

    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall Free(Tuple *t);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];             // 0x04
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagFUNC {
    char field_0[8];                // 0x00
    tagBLOCK **blocks;              // 0x08
};

struct tagSYMLIST {
    tagSYMLIST *next;               // 0x00
    Tuple *tuple;                   // 0x04
};

enum tagMEMPOOL { MEMPOOL_PHI = 0x19 };

extern const unsigned long RegAttrib[];

// The compiler's state of the thread.
struct ThreadState {
    char field_0[0x114c0];
    int field_114c0;
};
// Defined here, not extern: the one-file link then has it at offset 0, as the original has.
__declspec(thread) struct {
    char field_0[8];
    ThreadState state;
} tls_0;

void SsaRemoveAllUses(Tuple *t);
void freemem(tagMEMPOOL pool);
template<class T> T *MscListNew(int pool, T **freeList);

// The body of src/tuple/list_edits.cpp: nothing reads the second argument, so the original does not pass it.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Read_FIELD(t) reads a member through a reference whose address is asserted. The assertion is always true and makes no
// code, but it keeps each read a value of its own: the original reads def->prev and the opcodes again for each test.
#define REF_READ(field) \
    template<class T> static __forceinline auto Read_##field(T *p) -> decltype(p->field) \
    { \
        auto &value = p->field; \
        __assume(&value != 0); \
        return value; \
    }
REF_READ(opcode)
REF_READ(prev)

// The body of src/ssa_core/phi.cpp: it leaves edx alone, and the original keeps func there over the call. The opcode is
// read once for each test because one read, kept in ecx, moves the block to edx in this file, which is built for speed.
__declspec(noinline) void SsaClearPhiVisited(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks; block; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (Read_opcode(t) == 0x529 || Read_opcode(t) == 0x52a)
                t->field_24 = 0;
            else if (t->kind != 0x1a)
                break;
}

// The assertion after the read keeps the byte in a register for the test, as in the original.
static __forceinline int IsMarked(Tuple *phi)
{
    unsigned char mark = phi->field_24;
    __assume(phi != 0);
    return mark;
}

// The mask is kept in a local for the original's `and`.
static __forceinline int IsKind(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Whether the operand takes part in SSA form: a register or memory operand, but not one of the reserved registers. The
// second mask reads the kind again because the original computes its shift anew; with `kind` there c2 shares the first one.
static __forceinline bool HasUseList(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!IsKind(kind, 6) && !IsKind(t->kind, 0x60))
        return false;
    if (kind == 1 && t->sym && t->sym->kind == kind && (RegAttrib[t->sym->number] & 4))
        return false;
    return true;
}

// Whether the definition is a phi's; def->prev is the phi then.
static __forceinline int DefinedByPhi(Tuple *def)
{
    return Read_opcode(Read_prev(def)) == 0x529 || Read_opcode(Read_prev(def)) == 0x52a;
}

// Marks a phi and puts it on the work list. The tuple is stored before the link: c2 turns the two round in the calls that
// run often, and the original has them in this order in the one that never ran.
static __forceinline tagSYMLIST *Push(tagSYMLIST *work, Tuple *phi, tagSYMLIST **freeList)
{
    phi->field_24 = 1;
    tagSYMLIST *node = MscListNew<tagSYMLIST>(0x19, freeList);
    node->tuple = phi;
    node->next = work;
    return node;
}

// @ 0x1007b2e0 forced 0,1,2,14,15,16,17,18,19,94,20,41,21,22,23,24,25,36,26,37,38,51,27,28,29,30,55,56,31,32,33,34,5,6,4,7,8,9,10,11,45,44,46,63,59,62,47,48,90,49,35,40~,39,50~,12,13,42,43,57,58,96,52,53,54,64,65,66,67,93,3,78,79,80,91,92,84,85,88,89,81,82,83,72,68,69,73,74,75,70,71~,76,77,95,60,61,86,87/97,98,99; counts entry=1000 fill L7#1=1/200 L8#1=3/1 L10#1=1/3 L14#1=1/9 L14#2=1/9 L14#3=1/9 L14#4=50/1 L16#1=9/1 L22#1=2/1 L28#1=1/2 L28#2=9/1 L30#1=1/2 L33#1=9/1 L36#1=1/9 L36#2=1/9 L36#3=1/9 L38#1=1/50 L45#2=1/0 L56#1=2/1 L63#1=1/3 L77#1=1/9 L80#1=1/9 L82#1=1/2 L92#1=3/1 L94#1=1/9 L100#1=3/1 L104#1=1/5 L106#1=1/3 L116#1=1/9; frame align pad
void SsaPrunePhis(tagFUNC *func)
{
    SsaClearPhiVisited(func);
    tagBLOCK *head = *func->blocks;
    tagSYMLIST *freeList = 0;
    // Mark the phis that some instruction still uses, and everything their sources lead to.
    tagSYMLIST *work = 0;
    for (Tuple *instr = head->first; instr; instr = instr->next) {
        if (!(instr->flags & 1))
            continue;
        if (instr->kind == 0x15 && instr->opcode == 0x555)
            continue;
        unsigned op = instr->opcode;
        if (op != 0x577) {
            if (op == 0x547 || op == 0x54e || op == 0x54d || op == 0x54c)
                continue;
            if (instr->kind == 0x14 && op != 0x574 && op != 0x58f && op != 0x583 && op != 0x571 && op != 0x56f && op != 0x573)
                continue;
        }

        ThreadState *state = &tls_0.state;
        __assume(state != 0);
        if (state->field_114c0) {
            unsigned char second = instr->secondary_opcode;
            __assume(instr != 0);
            if (second == 0x12)
                continue;
        }
        if (op == 0x529 || op == 0x52a)
            continue;
        for (Tuple *src = instr->src; src; src = src->next) {
            if (!HasUseList(src))
                continue;
            if (src->field_14 & 3)
                continue;
            Tuple *def = src->prev;
            if (!def || (def->field_14 & 3) != 2 || !Read_prev(def))
                continue;
            if (!DefinedByPhi(def))
                continue;
            if (IsMarked(Read_prev(def)))
                continue;
            work = Push(work, Read_prev(def), &freeList);
        }
        int link = instr->field_14;
        if (!(link & 3) && link) {
            Tuple *def = (Tuple *)link;
            if ((def->field_14 & 3) == 2) {
                Tuple *phi = def->prev;
                if (!IsMarked(phi))
                    work = Push(work, phi, &freeList);
            }
        }
    }

    // Follow the sources of every marked phi; a source that is a phi gets marked too.
    while (work) {
        tagSYMLIST *node = work;
        work = work->next;
        Tuple *phi = node->tuple;
        node->next = freeList;
        Tuple *use = phi->src;
        freeList = node;
        for (; use; use = use->next) {
            Tuple *def = use->prev;
            if (!def || (def->field_14 & 3) != 2)
                continue;
            if (!DefinedByPhi(def))
                continue;
            if (IsMarked(Read_prev(def)))
                continue;
            work = Push(work, Read_prev(def), &freeList);
        }
    }

    // Unmarked phis are dead: drop their uses, and if there were any, remove them.
    int changed = 0;
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        Tuple *next;
        Tuple *last = block->last;
        for (Tuple *t = block->first->next; t != last; t = next) {
            next = t->next;
            if (t->opcode == 0x529) {
                if (!IsMarked(t)) {
                    SsaRemoveAllUses(t);
                    changed = 1;
                }
            } else if (t->kind != 0x1a) {
                break;
            }
        }
        Tuple *first = block->first;
        for (Tuple *t = block->last->prev; t != first; t = next) {
            next = t->prev;
            if (t->opcode == 0x52a && !IsMarked(t)) {
                SsaRemoveAllUses(t);
                changed = 1;
            }
        }
    }
    if (changed) {
        for (tagBLOCK *block = *func->blocks; block; block = block->next) {
            Tuple *next;
            Tuple *last = block->last;
            for (Tuple *t = block->first->next; t != last; t = next) {
                next = t->next;
                if (t->opcode == 0x529) {
                    if (!IsMarked(t))
                        Tuple::Remove(t, 1);
                } else if (t->kind != 0x1a) {
                    break;
                }
            }
            Tuple *first = block->first;
            for (Tuple *t = block->last->prev; t != first; t = next) {
                next = t->prev;
                if (t->opcode == 0x52a && !t->field_24)
                    Tuple::Remove(t, 1);
            }
        }
        freemem(MEMPOOL_PHI);
        return;
    }
    freemem(MEMPOOL_PHI);
}
