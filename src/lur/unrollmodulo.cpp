// build: ltcg /GS
// Unroll a do loop whose trip count need not be a multiple of the amount (lur.obj): `amount` copies of the body make a new
// loop in front, which runs while at least `amount` iterations are left; the old loop does the rest.
//
// The whole-program link knows that LurGuardAndPeel and LurGenUpperCheck do not keep the addresses they get, so `guard` and
// `last` are read once and share their stack slots with later values, and that LurRenameResetReductionRenaming leaves edx
// alone. Bodies for the three stand here for that.

struct tagFUNC;
struct tagBLOCK;
class Tuple;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                   // 0x37  (a label: its tuple)
    char field_3b[0xc];
    unsigned short flags;           // 0x47
};
#pragma pack(pop)

struct tagSYM;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d  (1: an instruction, 0x80: a reference to a managed pointer)
    unsigned char field_e;
    unsigned char condition;        // 0x0f  (low five bits)
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYMBOL *sym;                 // 0x24
    union {
        unsigned pas;               // 0x28  (the set of memory locations an operand touches)
        __int64 value;              // 0x28  (an integer constant)
        struct {
            Tuple *branches;        // 0x28  (a label: the branches to it)
            tagSYMBOL *symbol;      // 0x2c  (a label)
        };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    char field_3c[0xc];
    unsigned short intrinNum;       // 0x48

    void set_isGcPtrRef(unsigned char value);

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, void (*insert)(Tuple *, Tuple *),
                                Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, void (*insert)(Tuple *, Tuple *),
                                 Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *test, Tuple *setter,
                             void (*insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;                    // 0x20
};

// The loop unroller's record of the loop: the test `iv < limit` and the step.
struct tagLUR {
    char field_0[0x40];
    Tuple *limit;                   // 0x40
    Tuple *stride;                  // 0x44
    Tuple *iv;                      // 0x48
};

struct tagLOOP {
    char field_0[0x18];
    tagBLOCK *latch;                // 0x18
    char field_1c[0x24];
    tagLUR *lur;                    // 0x40
};

tagSYMBOL *newlabel();
void SduRemoveTree(Tuple *t);
unsigned ItfGetValueNum(unsigned pas);
unsigned ItfNewValuePas(unsigned pas);
void ItfUpdatePasIndex(Tuple *t, unsigned pas);
void FgRemoveBranch(Tuple *branch);
void PogoTupCondToUncondBranch(Tuple *branch, int unused);
void PogoLurGuardAndPeel(tagLOOP *loop, int count, Tuple *label);

// A stand-in for the long body in guardpeel.cpp: it writes through `guard` and keeps nothing.
Tuple *PeelBody(tagFUNC *func, tagLOOP *loop, int n);
__declspec(noinline) Tuple *LurGuardAndPeel(tagFUNC *func, tagLOOP *loop, int amount, Tuple **guard, int reductions)
{
    *guard = PeelBody(func, loop, amount);
    return PeelBody(func, loop, reductions);
}

// As in uppercheck.cpp.
__declspec(noinline) Tuple *LurGenUpperCheck(Tuple **where, Tuple *limit, __int64 stride, int amount)
{
    Tuple *check = Tuple::MakeTmpBinary(0x52d, limit->type, Tuple::Copy(limit, MEMPOOL_DEFAULT),
                                        Tuple::MakeIntConst(limit->type, (amount - 1) * stride), Tuple::InsertAfter, *where);
    *where = check;
    return check->dst;
}

// In this file's own link the thread state starts at +0x110.
struct ThreadState {
    char field_110[0xec48 - 0x110];
    unsigned firstPas;              // 0xec48  (the pas number the map table starts at)
    char field_ec4c[0xf058 - 0xec4c];
    int renamedCount;               // 0xf058
    int renamed[0x20];              // 0xf05c
    char field_f0dc[0x1073c - 0xf0dc];
    int profileMode;                // 0x1073c
};
extern __declspec(thread) ThreadState tls_110;

// As in renaming.cpp.
__declspec(noinline) void LurRenameResetReductionRenaming()
{
    tls_110.renamedCount = 0;
    int *dst = tls_110.renamed;
    for (int i = 0; i < 0x20; ++i)
        dst[i] = 0;
}

enum {
    OP_COMPARE = 0x53d,
    OP_CBRANCH = 0x546,
    INTRIN_PREFETCH = 0x20b,
    KIND_MEMORY = 6,
    KIND_INTRINSIC = 0x12,
    TUPLE_IS_INSTR = 1,
};

// The numbers of a tuple pass through an int here, as in the original (movzx).
static __forceinline void SetLine(Tuple *t, unsigned line)
{
    __assume(line <= 0xffff);
    t->line = (unsigned short)line;
}

static __forceinline unsigned short IntrinNum(Tuple *t)
{
    unsigned number = t->intrinNum;
    __assume(number <= 0xffff);
    return (unsigned short)number;
}

// @ 0x10171200 forced 0,2,4,5,6,14,15,16,17,18,28,29,23,25,8,7,9,10,11,12,13,24,30,31,32,39,40,33,36,37,38,35,26,27,34,1,19,21,22,20/3; counts entry=1000 fill; speed off; frame align pad; reg s706 ecx; recalc t635 on
void LurUnrollModuloDoLoop(tagFUNC *func, tagLOOP *loop, int amount, int reductions)
{
    unsigned oldPas[1024];
    unsigned newPas[1024];

    if (reductions)
        LurRenameResetReductionRenaming();

    Tuple *guard;
    Tuple *last = LurGuardAndPeel(func, loop, amount, &guard, reductions);
    tagLUR *lur = loop->lur;
    Tuple *iv = lur->iv;
    Tuple *limit = lur->limit;
    Tuple *upper = LurGenUpperCheck(&last, limit, lur->stride->value, amount);

    Tuple *top = Tuple::MakeLabel(newlabel());
    top->branches = 0;
    Tuple::InsertAfter(guard->next, top);
    SetLine(top, guard->line);
    top->symbol->flags |= 4;

    // Back to the top of the new loop while at least `amount` iterations are left.
    Tuple *branch = loop->latch->last->prev;
    Tuple *compare = Tuple::MakeTmpCompare(OP_COMPARE, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                           Tuple::Copy(upper, MEMPOOL_DEFAULT), Tuple::InsertAfter, last);
    SetLine(compare, last->line);
    unsigned char condition = branch->condition & 0x1f;
    Tuple *back = Tuple::MakeBranch(OP_CBRANCH, condition, top, Tuple::Copy(compare->dst, MEMPOOL_DEFAULT),
                                    compare, Tuple::InsertAfter, compare);
    back->set_isGcPtrRef(branch->flags >> 7);
    SetLine(back, compare->line);
    if (tls_110.profileMode == 2)
        PogoLurGuardAndPeel(loop, 0, top);

    // The old loop's memory operands get values of their own.
    int count = 0;
    Tuple *restTop = branch->src->sym->label;
    Tuple *end = branch->next;
    Tuple *next;
    for (Tuple *t = restTop; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->kind == KIND_INTRINSIC && INTRIN_PREFETCH == IntrinNum(t)) {
            SduRemoveTree(t);
            continue;
        }
        int lists = 0;
        for (Tuple *leaf = t->src; leaf || (!lists++ && (leaf = t->dst)); leaf = leaf->next) {
            if (leaf->kind == KIND_MEMORY && leaf->pas >= tls_110.firstPas) {
                unsigned value = ItfGetValueNum(leaf->pas);
                int i;
                for (i = 0; i < count; ++i)
                    if (ItfGetValueNum(oldPas[i]) == value)
                        break;
                if (i < count) {
                    ItfUpdatePasIndex(leaf, newPas[i]);
                } else {
                    oldPas[count] = leaf->pas;
                    newPas[count] = ItfNewValuePas(leaf->pas);
                    leaf->pas = newPas[count];
                    ++count;
                }
            }
        }
    }

    if (amount == 2) {
        // The old loop has one iteration at most: no loop.
        if (tls_110.profileMode)
            PogoTupCondToUncondBranch(branch, 0);
        FgRemoveBranch(branch);
        if (!restTop->src)
            restTop->field_38 = 0;
    } else {
        restTop->symbol->flags |= 0x10;
    }
}
