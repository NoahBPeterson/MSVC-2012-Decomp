// Moves the labels of one tuple range next to the matching tuples of another, merging label pairs and recording the merged ones.
#include "context.h"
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
    unsigned short line;
    unsigned short field_22;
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
    static void MoveBefore(Tuple *, Tuple *);
    static void MoveAfter(Tuple *, Tuple *);
};
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned char field_20;
    int field_24;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[0xc];
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
    char field_8[8];
    unsigned pool;
    int field_14;
    unsigned arcSize;
    int field_1c;
    tagARC *freeArc;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x3c];
    unsigned firstLine;
};
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    Tuple *target;
    char field_3b[4];
    int refs;
    char field_43[4];
    unsigned short flags;
};
#pragma pack(pop)
// Whether a branch tuple is a conditional jump (or one of the few opcodes that count as one).
static __forceinline bool IsCondJump(Tuple *t)
{
    if (t->field_3c)
        return false;
    unsigned op = t->opcode;
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    if (op >= 0x71d)
        return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
struct LabelList {
    LabelList *next;
    Tuple *label;
};
char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall FgTransferLabelRefsNoRemove(Tuple *from, Tuple *to);
void __fastcall FgSetBranchPassCount(Tuple *label, Tuple *branch, unsigned long count);
static __forceinline bool IsLabelish(Tuple *t) { return t->kind == 0x1a || t->opcode == 0x59e; }
// @ 0x10178ac0 forced 0,1,2,10,11,14,15,16,17,12,13,3,6,8,4,5,9,7; frame align pad
void __fastcall FgRelocateLabelsForMerge(Tuple *from, Tuple *fromEnd, Tuple *to, Tuple *toEnd, unsigned long count, int moveAll)
{
    Tuple *t = from->next;
    Tuple *u = to->next;
    if (t == fromEnd)
        return;
    do {
        while (IsLabelish(t)) {
            Tuple *label = t;
            t = t->next;
            if (u->kind == 0x1a) {
                if (label->kind == 0x1a) {
                    Tuple *branches = u->src;
                    Tuple::MoveAfter(u, label);
                    FgTransferLabelRefsNoRemove(label, u);
                    LabelList *node = (LabelList *)getmem(8, 8);
                    node->next = tlsContext.tls_dc5c;
                    node->label = label;
                    tlsContext.tls_dc5c = node;
                    FgSetBranchPassCount(u, branches, count);
                } else if (moveAll)
                    Tuple::MoveBefore(u, label);
            } else if (label->kind == 0x1a || moveAll)
                Tuple::MoveBefore(u, label);
        }
        while (IsLabelish(u) && u != toEnd)
            u = u->next;
        if (u != toEnd) {
            t = t->next;
            u = u->next;
        }
    } while (t != fromEnd);
}
