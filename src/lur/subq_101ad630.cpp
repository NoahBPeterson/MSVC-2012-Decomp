// The final-value code on the exit path of a multi-exit loop (lur.obj).
struct tagSYMBOL;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *prev;                    // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    void *field_24;                 // 0x24
    union {
        __int64 ival;               // 0x28
        struct { unsigned ivalLo; void *field_2c; };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *where, Tuple *a, Tuple *b, Insert insert, Tuple *last);
    static Tuple *MakeLabel(tagSYMBOL *label);
    static void RemoveFromBranchList(Tuple *label, Tuple *br);
    static Tuple *AddToBranchList(Tuple *label, Tuple *br);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct tagLUR {
    unsigned char field_0[0x44];
    Tuple *step;                    // 0x44: the constant the induction variable grows by
    Tuple *iv;                      // 0x48
};

// A secondary induction variable of the loop.
struct tagSEC {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    unsigned field_8;
    unsigned field_c;               // 0x0c
    unsigned field_10;              // 0x10
    tagSEC *next;                   // 0x14
};

struct tagLOOP {
    unsigned char field_0[0x40];
    tagLUR *lur;                    // 0x40
    tagSEC *secondary;              // 0x44
};

#pragma pack(push, 1)
struct LabSsr { char pad[0x37]; Tuple *tuple; };
#pragma pack(pop)

// The line number of t. The assumption makes c2 read it as an unsigned (movzx), as the original does.
static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(line <= 0xffff);
    return line;
}

static __forceinline void *LabelOf(Tuple *t)
{
    void *label = t->field_2c;
    __assume(t != 0);
    return label;
}

tagSYMBOL *newlabel();

// The body src/lur/small.cpp matches: it leaves ecx alone, which the caller below relies on.
__declspec(noinline) int LurCanRenameSecondaryIV(tagSEC *sec)
{
    if (sec->field_c || sec->field_10)
        return 1;
    return 0;
}

// @ 0x101ad630 open 93% regalloc: with layout 0,2,3,4,6,12,13,14,7,11,8,10,1~,5,9, reg _n$1 esi, _line$1 ecx, _val$2 eax, _prev$1#1 edx, _prev$1#2 edx, _prev$1#3 edi, and slot _prev -4, _val$2 12, _loop$1 -8, _stride$2 -8 (the names with their scope numbers) forced, two instructions differ: the original copies last to prev in edx in the else arm too (`mov edx, edi`) and pushes edx for MakeBranch, ours pushes edi. A third variable for MakeBranch's argument gives edx there, but then c2 copies the loop test. Tried: 45 orders of the assignments, 12 shapes of the loop, prio, spill and recalc lines, 500 register choices for prev
void __fastcall LurGenFinalValueCode(tagLOOP *loop, Tuple *br, Tuple *where, Tuple *val, int n)
{
    if (n != 0 || loop->secondary != 0) {
        tagSYMBOL *lab = newlabel();
        Tuple *lt = Tuple::MakeLabel(lab);
        Tuple::InsertBefore(where, lt);
        lt->line = LineOf(where);
        Tuple::RemoveFromBranchList(((struct LabSsr *)br->src->field_24)->tuple, br);
        void *label = LabelOf(lt);
        br->src->field_24 = label;
        Tuple::AddToBranchList(lt, br);
        Tuple *last = lt;
        Tuple *prev;
        if (val != 0 && n > 0) {
            __int64 step = loop->lur->step->ival;
            Tuple *t = Tuple::MakeTmpBinary(0x52c, val->type, Tuple::Copy(val, MEMPOOL_DEFAULT),
                                            Tuple::MakeIntConst(val->type, (__int64)n * step),
                                            Tuple::InsertAfter, last);
            Tuple *sum = t->dst;
            t->line = LineOf(br);
            prev = Tuple::MakeUnary(0x510, sum->type, Tuple::Copy(val, MEMPOOL_DEFAULT),
                                    Tuple::Copy(sum, MEMPOOL_DEFAULT), Tuple::InsertAfter, t);
            prev->line = LineOf(t);
            last = prev;
        } else {
            prev = last;
        }
        for (tagSEC *cc = loop->secondary; cc; cc = cc->next) {
            if (!LurCanRenameSecondaryIV(cc))
                continue;
            val = cc->iv;
            __int64 stride = cc->step->ival;
            // Each arm multiplies: c2 then pushes stride before the test, as the original does.
            __int64 k = cc->field_10 != 0 ? (__int64)n * stride : (__int64)(n + 1) * stride;
            Tuple *c = Tuple::MakeIntConst(val->type, k);
            Tuple *t = Tuple::MakeTmpBinary(0x52c, val->type, Tuple::Copy(val, MEMPOOL_DEFAULT), c,
                                            Tuple::InsertAfter, last);
            Tuple *sum = t->dst;
            t->line = LineOf(prev);
            prev = Tuple::MakeUnary(0x510, sum->type, Tuple::Copy(val, MEMPOOL_DEFAULT),
                                    Tuple::Copy(sum, MEMPOOL_DEFAULT), Tuple::InsertAfter, t);
            prev->line = t->line;
            last = prev;
        }
        Tuple::MakeBranch(0x547, 0, where, 0, 0, Tuple::InsertAfter, prev);
    }
}
