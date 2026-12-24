// FgSimpleFoldCmps (fgopt.obj): folds a compare of two constants into its jcc - the jcc
// becomes a goto or is deleted - and drops a goto whose target is the next label.
// Shape from the 2005 reference source (c2/fgopt.c: FgSimpleFoldCmps); opcodes,
// offsets and callees from the 17.00.61030 disassembly.
class Tuple;
struct tagBLOCK;
struct tagFUNC;

#pragma pack(push, 1)
// The branch chain: t->field_30->field_4->field_24->field_18 is the compare tuple.
struct Cbr2 { char pad_18[0x18]; Tuple *field_18; };
struct Cbr1 { char pad_24[0x24]; Cbr2 *field_24; };
struct Cbr0 { char pad_4[4]; Cbr1 *field_4; };
// The target chain: t->field_30->field_24->field_37 is the branch target.
struct Tgt1 { char pad_37[0x37]; Tuple *field_37; };
struct Tgt0 { char pad_24[0x24]; Tgt1 *field_24; };
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                          // 0x00
    Tuple *next;                           // 0x04
    unsigned long opcode;                  // 0x08
    unsigned char kind;                    // 0x0c
    unsigned char flags;                   // 0x0d
    unsigned char field_e;                 // 0x0e
    unsigned char condition;               // 0x0f
    unsigned bits;                         // 0x10
    int field_14;                          // 0x14
    Tuple *prev;                           // 0x18
    void *field_1c;                        // 0x1c
    unsigned short line;                   // 0x20
    unsigned short field_22;               // 0x22
    void *field_24;                        // 0x24
    union {
        struct { int field_28; int field_2c; };
        __int64 icon_value;                // 0x28
    };
    union {
        Cbr0 *field_30;                    // 0x30
        Tgt0 *target;
        Tuple *src;
    };
    void *field_34;                        // 0x34
    int field_38;                          // 0x38
    int field_3c;                          // 0x3c
    static int __fastcall HasBranchLabel(Tuple *t);
    static void __fastcall Remove(Tuple *t, int flags = 0);
    static void __fastcall Free(Tuple *t);
    static void __fastcall RemoveFromCondSetterList(Tuple *t, Tuple *setter);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *t);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char condition, Tuple *a, Tuple *b,
                                        Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                          // 0x1c
    Tuple *end;                            // 0x20
};
struct tagBLOCKS {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char pad_0[8];
    tagBLOCKS *blocks;                     // 0x08
    char pad_c[0x48 - 0xc];
    int baseLine;                          // 0x48
};

extern __declspec(thread) int tls_1073c;    // PogoFlag
extern __declspec(thread) int tls_10770;    // FPogoHasScaledInlinee
extern __declspec(thread) int tls_dcb0;     // LineNumber
extern __declspec(thread) int tls_dcbc;     // LineOffset
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isSigned, unsigned type, unsigned char condition);
unsigned long __fastcall MapOpcode(unsigned long op);

enum {
    KIND_CONST = 0x07,
    KIND_BRANCH = 0x11,
    KIND_END = 0x1a,
};

#define IS_NONLOCAL(t) ((t)->flags & 8)
#define IS_INSTR(t) ((t)->flags & 1)
#define SRC(t) ((t)->src)
// A conditional jump: one with condition setters, the generic conditional branch, or one of the machine's (the jmp forms
// inside that opcode range excluded).
#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == 0x54d || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&          \
                       (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((t)->opcode))

// The first instruction at t or after it (or the end of the list's block), or none.
static __forceinline Tuple *SkipToInstr(Tuple *t)
{
    while (t) {
        if (IS_INSTR(t) || t->kind == KIND_END)
            return t;
        t = t->next;
    }
    return 0;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline __int64 IconValue(Tuple *t)
{
    __int64 value = t->icon_value;
    __assume(t != 0);
    return value;
}

static __forceinline unsigned BaseType(Tuple *t)
{
    unsigned type = (unsigned short)t->bits;
    __assume(t != 0);
    return type & 0xfff;
}

// @ 0x100b31b0 forced 0,1,2,3,4,5,6,7,11,12,13,14,15,16,27,28,25,26,10,17,8,9,18,19,20,30,32,33,34,29,45,38,41,24,31/21,22,23,42,43,44,46,47,35,36,37,39,40; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; counts entry=100000 fill; speed off; cse L35#5 off; reg _line$1 edx; reg _target$1 esi; recalc _target$1 off; spill _end$1#2; reg s610 ecx; reg t519 edx; reg __tls_index$1 ecx; reg __tls_index$1#1 eax; reg __tls_array$1 edx; reg __tls_array$1#1 ecx
void __fastcall FgSimpleFoldCmps(tagFUNC *f)
{
    Tuple *end = f->blocks->last->end;
    Tuple *next;

    for (Tuple *t = f->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        if (t->kind != KIND_BRANCH)
            continue;
        if (IS_NONLOCAL(t))
            continue;
        tls_dcbc = t->line;
        unsigned short line = t->line;
        if (line != 0)
            tls_dcb0 = f->baseLine + line;
        if (!IS_CBRANCH(t)) {
            if (!Tuple::HasBranchLabel(t))
                continue;
            Tuple *target = t->target->field_24->field_37;
            if (target == SkipToInstr(t->next)) {
                t->prev->next = t->next;
                t->next->prev = t->prev;
                Tuple::Free(t);
                next = next->prev;
            }
        } else {
            Tuple *cmp = t->field_30->field_4->field_24->field_18;
            if (cmp->opcode != 0x53d)
                continue;
            Tuple *ops = SRC(cmp);
            if (ops->kind != KIND_CONST || KindOf(ops->next) != KIND_CONST)
                continue;
            if (tls_1073c == 2 && t->field_28 != 0 && (((unsigned short *)t->field_28)[0xb] & 0x1000) != 0)
                continue;
            int taken = GoptIntCmpEval(ops->icon_value, IconValue(ops->next), (cmp->bits & 0x1f000) == 0x1000,
                                       BaseType(cmp), t->condition & 0x1f);
            if (tls_1073c)
                PogoTupCondToUncondBranch(t, taken);
            Tuple::RemoveFromCondSetterList(t, cmp);
            Tuple::Remove(cmp);
            if (!taken) {
                Tuple::Remove(t);
            } else {
                if (tls_1073c == 2 && tls_10770) {
                    Tuple *g = Tuple::MakeBranch(0x54d, 0, Tuple::FindOrMakeAnAdjacentLabel(t),
                                                 0, 0, Tuple::InsertBefore, t);
                    g->flags &= ~8;
                }
                t->opcode = MapOpcode(0x547);
                Tuple::RemoveSrc(t, SRC(t)->next);
                t->condition &= 0xe0;
            }
        }
    }
    tls_dcbc = 0;
}
