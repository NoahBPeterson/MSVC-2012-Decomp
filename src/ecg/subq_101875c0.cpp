// ECGExamineFunc: walk a function's instruction list, count what the extended call graph
// records, and note whether a call/address pattern was seen.
struct tagSYMBOL;
struct tagFUNCDATA;
struct tagCALLGRAPHNODE;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char pad_0e[2];
    TupleType type;             // 0x10
    char pad_14[0x10];          // 0x14..0x23
    tagSYM *sym;                // 0x24
    char pad_28[8];             // 0x28..0x2f
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    union {
        struct {
            char pad_38[3];
            unsigned long field_3b;   // 0x3b
        };
        struct {
            char pad_38b[4];
            unsigned long field_3c;   // 0x3c
        };
    };

    // Read again at each use.
    __forceinline unsigned char Kind() const { return *(const volatile unsigned char *)&kind; }

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static int __fastcall HasBranchLabel(Tuple *t);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xcf];
    int field_cf;               // 0xcf
    int field_d3;               // 0xd3
    char field_d7[0x25];        // 0xd7..0xfb
    unsigned field_fc_0 : 10;
    unsigned field_fc_10 : 1;    // 0xfc bit 10
    unsigned field_fc_11 : 21;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;         // 0x34
    char field_35[6];           // 0x35..0x3a
    union {
        unsigned long flags_3b; // 0x3b
        struct {
            unsigned field_3b_0 : 10;
            unsigned field_3b_10 : 1;   // 0x400
            unsigned field_3b_11 : 1;
            unsigned field_3b_12 : 3;
            unsigned field_3b_15 : 1;   // 0x8000
            unsigned field_3b_16 : 1;
            unsigned field_3b_17 : 1;   // 0x20000
            unsigned field_3b_18 : 3;
            unsigned field_3b_1b : 11;
        };
    };
    char field_3f[0x19];        // 0x3f..0x57
    tagCALLGRAPHNODE *node;     // 0x58
    unsigned field_5c;          // 0x5c

    __forceinline int Kind() const { int k = kind; __assume(k != 0); return k; }
    __forceinline unsigned Flag15() const { unsigned f = field_3b_15; __assume(f <= 1); return f; }
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *field_37;            // 0x37
};
#pragma pack(pop)

struct InstrNode {
    int field_0;
    Tuple *tuple;               // 0x04
};
struct InstrList {
    char field_0[0x1c];
    InstrNode *first;           // 0x1c
    Tuple *last;                // 0x20
};
struct tagFUNCDATA {
    InstrList *field_0;         // 0x00
    InstrList *field_4;         // 0x04
};
struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    char field_4[4];
    tagFUNCDATA *field_8;       // 0x08
};

int __fastcall MscNumFormalParameters(tagSYMBOL *);

// Whether an instruction counts towards the size of the function: not the ones that make no code.
static __forceinline int IsCounted(Tuple *t)
{
    unsigned long op = t->opcode;
    unsigned char labKind;
    if (op == 0x547) {
        if (!Tuple::HasBranchLabel(t))
            return 1;
        Tuple *lab = t;
        do {
            lab = Tuple::FindNextLabelOrInstr(lab);
            if (!lab)
                return 1;
            labKind = lab->Kind();
        } while (labKind == 0x14);
        // a branch to the very next instruction
        return !(labKind == 0x1a && ((tagSYM *)t->src->sym)->field_37 == lab);
    }
    if (op == 0x514)
        return 0;
    if (op == 0x528) {
        Tuple *lab = Tuple::FindNextLabelOrInstr(t);
        return !(lab && (labKind = lab->Kind()) == 0x11);
    }
    if (op > 0x54c)
        return op > 0x54e && op != 0x58d;
    return 1;
}

// @ 0x101875c0 forced 0,1,7,8,9,26,27,28,45,10,11,12,3,2,4,5,6,13,14,19,20,36,37,59,21,15,16,17,18,38,22,23,24,25,33,34,35,43,44,29,30,31,32,41,42,46,47,54/39,48,40,49,50,55,51,52,53,56,57,58~; counts entry=1000 fill; speed off; reg _count$1 ebx; prio _count$1 first; prio _next$1 4; prio _t$1 3; reg _t$1 esi; prio _extra$1 2; reg _extra$1 edi; reg _call$1 edx; reg _next$1 edi; reg t465 eax; reg t470 eax
void __fastcall ECGExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node)
{
    node->field_d3 = MscNumFormalParameters(func->symbol) + 1;
    int seen = 0;
    int count = 0;
    Tuple *last = func->field_8->field_4->last;
    Tuple *next;
    for (Tuple *t = func->field_8->field_0->first->tuple; t != last; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        unsigned char kind = t->kind;
        if (kind != 0x14 && IsCounted(t))
            count++;
        if (kind == 0xe) {
            tagSYMBOL *call = Tuple::GetCallFeSym(t);
            if (call && call->Kind() == 4 && call->Flag15() && (call->field_5c & 0x2000)) {
                int extra = call->node->field_cf - 1;
                if (extra < 0)
                    extra = 0;
                int formals = -1 - MscNumFormalParameters(call);
                __assume(formals != 0); // both only keep the two sums apart
                extra += formals;
                __assume(extra != 0x7fffffff);
                count += extra;
                if (count < 0)
                    count = 0;
            }
        }
        if (seen == 0) {
            if ((t->kind == 0x11 && (t->field_3c != 0 || t->opcode == 0x54d ||
                                 (t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 &&
                                  t->opcode != 0x63f && t->opcode != 0x6ae && t->opcode != 0x6af))) ||
                t->kind == 0x14 || t->kind == 0x12 || t->kind == 0x13)
                seen = 1;
        }
    }
    node->field_cf = count;
    node->field_fc_10 = seen == 0;
}
