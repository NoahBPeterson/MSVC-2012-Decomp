// Handles && and || while reading a statement: turns the pending compare into a
// branch and patches the short-circuit target.
struct tagSYMBOL;
struct tagFUNC;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;              // 0x0e
    unsigned char condition : 5;        // 0x0f
    unsigned char inverted : 1;
    unsigned char : 2;
    unsigned type;                      // 0x10
    int field_14;                       // 0x14
    Tuple *prev;                        // 0x18
    unsigned compareFlags;              // 0x1c
    int field_20;                       // 0x20
    tagSYM *sym;                        // 0x24

    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *GetListTail(Tuple *);
    static void InvertCBranch(Tuple *);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                         // 0x18
};

struct tagNODE {
    int op;                             // 0x00: 0x1b `&&`, 0x1c `||`
};

enum { TUPSTACK_BRANCH = 1, TUPSTACK_INVERTED = 2 };

struct tagTUPSTACK {
    tagTUPSTACK *next;                  // 0x00
    Tuple *head;                        // 0x04
    Tuple *tail;                        // 0x08
    unsigned short flags;               // 0x0c
    unsigned short field_e;             // 0x0e
    Tuple *label;                       // 0x10: where the pending branch goes
    Tuple *prelist;                     // 0x14
    Tuple *postlist;                    // 0x18
};

extern const unsigned char TupCCInverse[];
extern TupleType g_103ea4cc;
extern const unsigned short g_1002a820[];        // L"...\\reader.c"

struct ReaderState {
    char field_8[0xdcc8];
    tagFUNC *func;                      // 0xdcd0 of the thread's block
};
extern __declspec(thread) ReaderState tls_8;

unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, int, TupleType);
tagSYMBOL *__fastcall funcnewlabel(tagFUNC *);
void __fastcall RdrInsertPrelist(tagTUPSTACK *);
void __fastcall RdrAppendPostList(tagTUPSTACK *);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

static __forceinline unsigned char InvertedCompare(Tuple *t) { unsigned char v = t->compareFlags & 1; __assume(t != 0); return v; }
static __forceinline unsigned char NotInverted(Tuple *t) { unsigned char v = !t->inverted; __assume(t != 0); return v; }
// `volatile`: the original reads the branch it has just stored back from the stack entry.
static __forceinline Tuple *TailOf(tagTUPSTACK *s) { return *(Tuple *volatile *)&s->tail; }
static __forceinline void SetInverted(Tuple *t, unsigned char on) { t->inverted = on; }
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline Tuple *NewLabel()
{
    ReaderState *state = &tls_8;
    __assume(state != 0);
    return Tuple::MakeLabel(funcnewlabel(state->func));
}

// @ 0x1008bca0 forced 0,1,3,5,7,9,10,30,2,12,13,14,28,8,11,15,16,17,18,24,25,26,19,23,4,20,21,22,6/27,29; frame align pad; prio _t$1 last; reg _cmp$1 ecx; reg k1 eax; reg _branch$1 edi; reg t487 eax; reg t471 ecx; reg t470 edx
void __fastcall RdrShortCircuit(tagTUPSTACK **pstk, Tuple *t, tagNODE *n)
{
    tagTUPSTACK *s = *pstk;
    if (!(s->flags & TUPSTACK_BRANCH)) {
        unsigned char cc = RdrGetCondCode(pstk);
        Tuple *cmp = RdrTopStackDst(*pstk, 1, g_103ea4cc);
        s = *pstk;
        s->label = t ? t : NewLabel();
        if (s->prelist)
            RdrInsertPrelist(s);
        s = *pstk;
        if (s->postlist)
            RdrAppendPostList(s);
        if (n->op == 0x1b) {
            cc = TupCCInverse[cc];
            (*pstk)->flags |= TUPSTACK_INVERTED;
        } else {
            (*pstk)->flags &= ~TUPSTACK_INVERTED;
        }
        s = *pstk;
        cmp->compareFlags &= ~0x3c000;
        s->tail = Tuple::MakeBranch(0x546, cc, s->label, cmp, cmp->sym->def, Tuple::InsertListAfter, s->tail);
        s->flags |= TUPSTACK_BRANCH;
        SetInverted(TailOf(s), InvertedCompare(cmp));
        cmp->compareFlags &= ~1;
        if (n->op == 0x1b)
            SetInverted(s->tail, NotInverted(s->tail));
    } else {
        if ((!(s->flags & TUPSTACK_INVERTED) && n->op == 0x1b) || ((s->flags & TUPSTACK_INVERTED) && n->op == 0x1c)) {
            Tuple *branch = s->tail;
            Tuple *label;
            if (branch->kind == 0x11) {
                label = t ? t : NewLabel();
            } else {
                do
                    branch = branch->prev;
                while (branch->kind == 0x1a);
                label = branch->next;
                branch->next = 0;
                label->prev = 0;
                if (t) {
                    Tuple::InsertListAfter(t, label, 0);
                    label = t;
                }
            }
            if (branch->opcode != 0x546 || (*pstk)->postlist)
                assert(g_1002a820, 0x273d);
            Tuple::InvertCBranch(branch);
            Tuple::ReplaceBranchTarget(branch, label, 0);
            Tuple::InsertListAfter(branch, (*pstk)->label, 0);
            s = *pstk;
            s->tail = Tuple::GetListTail(s->label);
            s->label = label;
            _ReadWriteBarrier();        // keeps the constant of the next line behind the store
            s->flags ^= TUPSTACK_INVERTED;
        }
        if (s->prelist)
            RdrInsertPrelist(s);
    }
}
