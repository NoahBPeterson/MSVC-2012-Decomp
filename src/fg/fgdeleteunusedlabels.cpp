// build: ltcg /O2
// Deletes the labels nobody refers to, and the jump-to-next tuples in front of them.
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
    static void RemoveLabel(Tuple *);
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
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
struct LabelRef {
    int field_0;
    int field_4;
    char field_8[8];
    Tuple *jump;
};
struct ProbeMarker {
    int field_0;
    int code;
};
// The real 0x100b8a80 (tuple.obj), here so that whole-program code generation sees it keep ecx.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
// @ 0x10108be0 forced 0,1,21,22,2,3,4,5,8,18,19,20,6,7/9,10,11,12,13,14,15,16,17; frame align pad; reg t319 esi
void __fastcall FgDeleteUnusedLabels(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (t->kind != 0x1a)
            continue;
        LabelRef *ref = (LabelRef *)t->src;
        Tuple *jump;
        if (ref && (jump = ref->jump) != 0 && !ref->field_4 && jump == t->prev && jump->opcode == 0x547) {
            Tuple::Unlink(jump);
            Tuple::Free(jump);
        }
        if (tlsContext.profileMode == 2 && tlsContext.tls_10748) {
            Tuple *prev = Tuple::FindPrevInstr(t);
            if (prev && prev->kind == 0x14 && prev->opcode == 0x58f && ((ProbeMarker *)prev->reg)->code == 0xf)
                continue;
            Tuple *after = Tuple::FindNextInstr(t);
            if (after && after->kind == 0x14 && after->opcode == 0x58f && ((ProbeMarker *)after->reg)->code == 0x10)
                continue;
        }
        LabelSym *label = (LabelSym *)t->field_2c;
        if (!label->refs && !(label->flags & 1))
            Tuple::RemoveLabel(t);
    }
}
