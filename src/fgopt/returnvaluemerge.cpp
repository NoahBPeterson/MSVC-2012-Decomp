// Merging the code in front of a function's returned value: `x = a; goto exit;` twice, where the instructions before
// both assignments are the same. The names are ours; the offsets and calls are read off 17.00.61030.
struct tagSYMBOL;
class Tuple;

class TupleType {
public:
    unsigned bits;                 // bits 0..11: the size, bits 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};

enum {
    KIND_MEMREF = 6,
    KIND_ASSIGN = 0x0f,
    KIND_LABEL = 0x1a,
};
enum { LABEL_MERGED = 0x58 };
enum { OP_GOTO = 0x547, OP_ASSIGN = 0x510 };
enum { OPERAND_IS_VOLATILE = 0x100 };

struct tagSYM {
    char pad_0[0x18];
    int field_18;                  // 0x18
};

struct LabelSym {
    char pad_0[0x35];
    unsigned char field_35;        // 0x35
};

// One reference to a label: the branch that jumps there.
struct LabelRef {
    void *vtable;                  // 0x00
    LabelRef *next;                // 0x04
    char pad_8[8];
    Tuple *branch;                 // 0x10
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    unsigned operandFlags;         // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    tagSYM *sym;                   // 0x24
    int field_28;                  // 0x28
    LabelSym *label;               // 0x2c
    union { Tuple *src; LabelRef *refs; };  // 0x30
    Tuple *dst;                    // 0x34

    static Tuple *FindPrevInstr(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpVar(TupleType type);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *with);
    static void MoveBefore(Tuple *where, Tuple *t);
    static void RemoveRange(Tuple *first, Tuple *last);
    static Tuple *Volatilize(Tuple *t, int);
    static int CmpInstrs(Tuple *a, Tuple *b);
    static int CmpInstrsRename(Tuple *a, Tuple *b);
    static int CmpLeafs(Tuple *a, Tuple *b);
};

#pragma pack(push, 1)
struct FunctionSymbol {
    char pad_0[0x3b];
    unsigned returnKind : 5;       // 0x3b
    unsigned field_3b : 27;
    char pad_3f[5];
    unsigned long returnSize;      // 0x44
};
#pragma pack(pop)

struct tagBLOCK {
    char pad_0[0x20];
    Tuple *last;                   // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;               // 0x00
    tagBLOCK *last;                // 0x04
};
struct tagFUNC {
    FunctionSymbol *symbol;        // 0x00
    int field_4;
    tagFLOWGRAPH *graph;           // 0x08
    char pad_c[0x48 - 0xc];
    int baseLine;                  // 0x48
};

extern TupleType g_103e735c;
extern TupleType g_103e7360;
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern __declspec(thread) int tls_1073c;    // 1, 2: the profile's use
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dcb0;     // the line of new instructions
extern __declspec(thread) int tls_dcbc;     // the same, from the function's first
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_dd38;
extern __declspec(thread) int tls_dd3c;

TupleType p2type(unsigned, unsigned long, unsigned short, unsigned short);
tagSYMBOL *newlabel();
Tuple *FgMakeGoto(Tuple *target, Tuple *where);
Tuple *ItfDefInRange(Tuple *first, Tuple *last, Tuple *leaf);
int FgMdDontEarlyMerge(Tuple *t);
int DbCheckSdsuRange(Tuple *first, Tuple *last);
void FgMergeInterferenceInfo(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *);
void PogoFgFixMerge(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *);

#define IS_AGGREGATE(t) ((t).BaseType() == 6 || (t).BaseType() == 7)
#define IS_POWER_OF_2(n) (((n) & ((n) - 1)) == 0)

// Reads with an assertion between the read and its use, which keeps the value in a register, at least while the
// registers are given out (docs/codegen.md, "Reading fields"). The assertions in this file are invented: they make no
// code.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline int IsInstr(Tuple *t)
{
    unsigned char flags = t->flags;
    __assume(t != 0);
    return flags & 1;
}

static __forceinline unsigned char MarkOf(Tuple *label)
{
    unsigned char mark = label->label->field_35;
    __assume(label != 0);
    return mark;
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t != 0);
    return t->line;
}

// The same through a reference: SetLine's first read then has a register of its own.
static __forceinline unsigned short FirstLineOf(Tuple *t)
{
    unsigned short &line = t->line;
    __assume(&line != 0);
    return line;
}

static __forceinline Tuple *PrevInstr(Tuple *t)
{
    do {
        t = t->prev;
    } while (!IsInstr(t));
    return t;
}

static __forceinline LabelRef *NextRef(LabelRef *ref)
{
    LabelRef *next = ref->next;
    __assume(ref != 0);
    return next;
}

// A register or symbol operand.
static __forceinline int IsSymLeaf(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_dcbc = FirstLineOf(t);
    if (LineOf(t))
        tls_dcb0 = LineOf(t) + func->baseLine;
}

static __forceinline Tuple *MakeMergedLabel()
{
    Tuple *label = Tuple::MakeLabel(newlabel());
    label->label->field_35 = LABEL_MERGED;
    return label;
}

// Makes `dst = src` next to `where`.
static __forceinline Tuple *MakeCopy(Tuple *dst, Tuple *src, void (*insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *save = Tuple::MakeUnary(OP_ASSIGN, dst->type, dst, src, insert, where);
    if (src->operandFlags & OPERAND_IS_VOLATILE)
        Tuple::Volatilize(save, 0);
    return save;
}

// Two switches of the state, turned over while this pass runs. The barrier is invented: it keeps the stores in this
// order.
static __forceinline void SetMerging(int outside, int inside)
{
    tls_dd38 = outside;
    _ReadWriteBarrier();
    tls_dd3c = inside;
}

// @ 0x1019d8f0 forced 0,1,2,3,4,5,16,6,7,12,13,18,9,10,11,14,15~,8,17/19,20,21,22,23,24,25,26,27,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,28,29,30,31,85; counts entry=1000000 L6#1=99/1 L8#1=99/1 L13#1=1/99 L13#2=100/1 L13#3=99/1 L15#1=0/1000 bi@133.0=0:0:0 bi@169.0=0:0:0 bi@217.0=0:0:0 fill; speed off; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; reg _src$1#3 ecx; reg _result$1#1 edx; reg t1092 eax; corder _src$1 < _copy$1
void FgReturnValueMerge(tagFUNC *func)
{
    FunctionSymbol *symbol = func->symbol;
    if (tls_1073c == 1)
        return;
    TupleType type;
    if (symbol->returnKind == 7)
        type = g_103e7360;
    else if (symbol->returnKind == 0xc)
        type = g_103e735c;
    else
        type = p2type(symbol->returnKind, symbol->returnSize, 0, 0);
    if (IS_AGGREGATE(type)
        && (!IS_AGGREGATE(type) || type.Size() == 0 || type.Size() > 8 || !IS_POWER_OF_2(type.Size()) || tls_123f4))
        return;
    if (tls_dd08)
        return;

    // The label in front of the function's last instruction, where every return goes.
    Tuple *exit = func->graph->last->last->prev;
    do {
        exit = exit->prev;
        if (!exit || IsInstr(exit))
            return;
    } while (exit->kind != KIND_LABEL);
    LabelRef *ref = exit->refs;
    if (!ref)
        return;
    SetMerging(0, 1);

    // The assignment that falls into the exit label gets a branch of its own.
    Tuple *last = Tuple::FindPrevInstr(exit);
    if (KindOf(last) == KIND_ASSIGN) {
        SetLine(func, last);
        Tuple::MakeBranch(OP_GOTO, 0, exit, 0, 0, Tuple::InsertAfter, last);
        ref = exit->refs;
    }

    for (; ref; ref = ref->next) {
        Tuple *assign = ref->branch;
        if (assign->opcode != OP_GOTO)
            continue;
        assign = PrevInstr(assign);
        if (assign->kind != KIND_ASSIGN)
            continue;
        Tuple *src = assign->src;
        if (IsSymLeaf(src) && src->sym->field_18 != 0)
            continue;
        if (src->kind == KIND_MEMREF)
            continue;

        Tuple *result = 0;
        LabelRef *other = ref;
        while ((other = NextRef(other)) != 0) {
            Tuple *branch2 = other->branch;
            Tuple *t2 = branch2;
            if (t2->opcode != OP_GOTO)
                break;
            do {
                t2 = t2->prev;
            } while (!IsInstr(t2));
            if (t2->kind != KIND_ASSIGN)
                break;
            Tuple *assign2 = t2;
            Tuple *src2 = t2->src;
            if (IsSymLeaf(src2) && src2->sym->field_18 != 0)
                break;
            if (src2->kind == KIND_MEMREF)
                break;
            if (!Tuple::CmpInstrs(assign, t2))
                break;

            // Count the equal instructions in front of both, going back.
            Tuple *moved = src;
            int count = 0;
            Tuple *copy = 0;
            Tuple *t = assign;
            for (;;) {
                t2 = t2->prev;
                t = t->prev;
                if (!IsInstr(t2) || FgMdDontEarlyMerge(t2))
                    break;
                if (t->kind == KIND_LABEL && MarkOf(t) == LABEL_MERGED) {
                    t = t->prev;
                    if (t->opcode == OP_ASSIGN && !Tuple::CmpLeafs(t->dst, result)) {
                        moved = t->src;
                        copy = t;
                        t = t->prev;
                    }
                }
                if (!IsInstr(t) || Tuple::CmpInstrsRename(t, t2) || ItfDefInRange(t, t, moved)
                    || ItfDefInRange(t2, t2, src2))
                    break;
                count++;
            }
            src = moved;
            if (count == 0 || !DbCheckSdsuRange(t->next, assign->prev))
                continue;

            FgMergeInterferenceInfo(t2->next, assign2->prev, t->next, assign->prev, copy);
            if (tls_1073c == 2)
                PogoFgFixMerge(t2->next, assign2, t, assign, copy);

            Tuple *label;
            t = t->next;
            if (!result) {
                result = Tuple::MakeTmpVar(assign->type);
                tls_dcbc = 0;
                Tuple *save = MakeCopy(result, src, Tuple::InsertBefore, t);
                label = Tuple::MakeLabel(newlabel());
                label->label->field_35 = LABEL_MERGED;
                Tuple::InsertAfter(save, label);
                Tuple::ReplaceSrc(assign, assign->src, result);
            } else if (copy && copy != t) {
                Tuple::MoveBefore(t, copy);
                label = MakeMergedLabel();
                Tuple::InsertAfter(copy, label);
            } else if (KindOf(t) == KIND_LABEL) {
                label = t;
            } else if (t == copy) {
                label = t->next;
            } else {
                label = MakeMergedLabel();
                Tuple::InsertBefore(t, label);
            }

            SetLine(func, t2);
            Tuple *save2 = MakeCopy(result, src2, Tuple::InsertAfter, t2);
            Tuple *jump = FgMakeGoto(label, save2->next);
            Tuple::RemoveRange(jump->next, branch2->next);
            other = ref;
            src = assign->src;
        }
    }
    SetMerging(1, 0);
}
