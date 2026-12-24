// Local global optimization: the end of the machine-dependent pass.
class Tuple;

#pragma pack(push, 1)
struct tagSYM {
    char field_0[8];
    unsigned char cls;                  // 8
    char field_9[0xf];
    int field_18;                       // 0x18
    char field_1c[0x1b];
    Tuple *label;                       // 0x37: the label tuple of a label symbol
};
#pragma pack(pop)

class Tuple {
public:
    Tuple *prev;                        // 0
    Tuple *next;                        // 4
    unsigned long opcode;               // 8
    unsigned char kind;                 // 0xc
    unsigned char flags;                // 0xd
    unsigned char field_e;
    unsigned char cc;                   // 0xf: the condition code in the low 5 bits
    char field_10[0x14];
    tagSYM *sym;                        // 0x24
    char field_28[8];
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34

    static void __fastcall Remove(Tuple *t, int);
    static void __fastcall RemoveBranch(Tuple *branch);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *reg);
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **leaf);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cc, Tuple *target, Tuple *a, Tuple *b,
                                        void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
    Tuple *last;                        // 0x20
};

struct tagBLOCKLIST {
    tagBLOCK *first;                    // 0
    tagBLOCK *last;                     // 4
};

struct tagFUNC {
    char field_0[8];
    tagBLOCKLIST *blocks;               // 8
};

extern __declspec(thread) char *tls_113f4;      // the machine registers
extern __declspec(thread) int tls_1073c;        // profile state

int __fastcall ItfKilledInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PogoTupCondToUncondBranch(Tuple *, int);

// The condition-code register.
#define REG_FLAGS ((tagSYM *)(tls_113f4 + 0x89e4))

__forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Whether a tuple is a register leaf (kinds 1 and 2). The assertions keep the two tests apart, each with a mask of its
// own; an int result would take a stack slot.
__forceinline unsigned char IsReg(const Tuple *t)
{
    int mask = (1 << KindOf(t)) & 6;
    __assume(mask <= 6);
    return mask;
}

// A register leaf whose symbol has field_18 set.
__forceinline bool IsMarkedReg(const Tuple *t) { return IsReg(t) && t->sym->field_18 != 0; }

// A register leaf whose symbol is of class 3 and has field_18 clear.
__forceinline bool IsPlainClass3Reg(const Tuple *t)
{
    return IsReg(t) && t->sym->cls == 3 && t->sym->field_18 == 0;
}

// Whether an instruction has an operand of kind 0xb.
__forceinline bool HasKind0b(Tuple *t)
{
    int pass = 0;
    for (Tuple *leaf = t->src; leaf || (!pass++ && (leaf = t->dst) != 0); leaf = leaf->next) {
        if (leaf->kind == 0xb)
            return true;
    }
    return false;
}

// @ 0x1021ee50 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
// Removes the pass's marker instructions. A compare marker (0x53f, 0x540) whose
// flags reach a conditional branch that the marker decides turns that branch
// into a jump, or removes it.
void __fastcall LmdEnd(tagFUNC *func, int)
{
    int seen = 0;
    Tuple *end = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x53f:
        case 0x540: {
            Tuple *flags = Tuple::FindDstRegInterf(t, REG_FLAGS);
            if (flags && (IsMarkedReg(flags) || IsPlainClass3Reg(flags))) {
                Tuple *leaf;
                Tuple *use = Tuple::FindUseSym(t, flags->sym, &leaf);
                if (use) {
                    bool live = !ItfKilledInRange(t->next, use, flags);
                    if (use->kind == 0x11 && live) {
                        if (use == next)
                            next = next->next;
                        if ((t->opcode == 0x540
                             && ((use->cc & 0x1f) == 2 || (use->cc & 0x1f) == 4 || (use->cc & 0x1f) == 3))
                            || (t->opcode == 0x53f
                                && ((use->cc & 0x1f) == 6 || (use->cc & 0x1f) == 5 || (use->cc & 0x1f) == 1
                                    || (use->cc & 0x1f) == 0xc))) {
                            Tuple *target = use->src->sym->label;
                            if (tls_1073c)
                                PogoTupCondToUncondBranch(use, 0);
                            Tuple::MakeBranch(0x103, 0, target, 0, 0, Tuple::InsertAfter, use);
                        }
                        Tuple::RemoveBranch(use);
                    }
                }
            }
            Tuple::Remove(t, 0);
            break;
        }
        case 0x577:
            if (seen && HasKind0b(t))
                break;
        case 0x576:
            Tuple::Remove(t, 0);
            break;
        default:
            if (t->flags & 1)
                seen = 1;
            break;
        }
    }
}
