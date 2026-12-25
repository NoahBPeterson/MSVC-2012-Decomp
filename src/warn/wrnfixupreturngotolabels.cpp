// Points each branch that ended up at the end of the function to the label in front of the return.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
};
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagARC {
    tagARC *next;
    int field_4;
    int field_8;
    tagBLOCK *target;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    int field_8;
    tagARC *arcs;
    char field_10[8];
    unsigned char flags;
    char field_19[3];
    Tuple *first;
    Tuple *last;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagGRAPH *graph;
};

struct tagBV;
struct tagFBVNEXTPOS {
    int field_0[5];
};
struct TLSSTATE {
    char field_0[0xdd48];
    long outerScope;
};
extern __declspec(thread) TLSSTATE tls_0;
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagBLOCK *FgFindBlock2(int, tagBLOCK *);
// noalias: its body (src/fgopt/scopeexit.cpp) writes only through its arguments and keeps none of them. The original's
// whole-program link could see that.
__declspec(noalias) Tuple *FgGetNextScopeExit(Tuple **, long *, tagARC **, Tuple **);
static __forceinline bool IsJump(Tuple *t)
{
    return t->kind == 0x11 && !t->field_3c && t->opcode != 0x54d
        && ((unsigned)t->opcode <= 0x5bb || (unsigned)t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f
            || t->opcode == 0x6ae || t->opcode == 0x6af);
}
// @ 0x101ec6b0 exact
void WrnFixUpReturnGotoLabels(tagFUNC *func, tagBV *blocks, Tuple *label)
{
    tagFBVNEXTPOS position;
    unsigned long n = FbvNextEx(blocks, &position);
    if (n == -1)
        return;
    tagBLOCK *block = FgFindBlock2(n, func->graph->first);
    for (;;) {
        Tuple *jump;
        for (jump = block->last->prev; jump != block->first; jump = jump->prev)
            if (jump->flags & 1 && (IsJump(jump) || jump->opcode == 0x54b))
                break;
        tagBLOCK *target = block->arcs->target;
        if (jump->opcode == 0x54b) {
            long outer = jump->prev->field_3c;
            Tuple *exit = 0;
            Tuple *place = (Tuple *)((tagSYMBOL *)jump->src->sym)->init;
            long scope = outer;
            if (outer != tls_0.outerScope) {
                do
                    FgGetNextScopeExit(&place, &scope, 0, &exit);
                while (scope != tls_0.outerScope);
            }
            Tuple::ReplaceBranchTarget(exit, label, 0);
        } else {
            while (target->flags & 2 && target != func->graph->last && target->arcs && !target->arcs->next)
                target = target->arcs->target;
            if (target == func->graph->last)
                Tuple::ReplaceBranchTarget(jump, label, 0);
        }
        n = FbvNextEx(0, &position);
        if (n == -1)
            break;
        block = FgFindBlock2(n, block);
    }
}
