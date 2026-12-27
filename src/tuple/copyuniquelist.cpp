// build: /Zc:wchar_t-
#include "accessors.h"
CHECKED_READ(kind)
// Copies a list of tuples and points the copied branches and switches at the copied labels.
class Tuple;
struct tagSYM { char field_0[12]; tagSYM *base; char field_10[16]; int number; long size, offset; };
class BottomUpInformation {
};
struct CallSummary { char field_0[0x50]; BottomUpInformation bottomUp; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char storage;
    char field_35[2];
    Tuple *label;
    unsigned bits;
    char field_3f[0x19];
    CallSummary *info;
    unsigned field_5c;
};
#pragma pack(pop)
class TupleType { public: unsigned bits; TupleType() {} TupleType(const TupleType &o) : bits(o.bits) {} };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; Tuple *caseTarget; };
    unsigned operandFlags;
    unsigned short line, field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; };
    int field_28;
    int field_2c;
    Tuple *src, *dst;
    int field_38;
    union { int field_3c; Tuple *target; };
    union { Tuple *cases; unsigned char field_40[4]; };
    unsigned IsLeaf() const { return (1u << kind) & 0xffe; }
    static int HasBranchLabel(Tuple *);
    static void ClearRenameTmpSyms(Tuple *);
    static Tuple *CopyUniqueTupleList(Tuple *, Tuple **);
    static Tuple *CopyUniqueList(Tuple *, Tuple **);
    static Tuple *GetCopiedLabel(Tuple *, Tuple *, Tuple *);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void RemoveFromBranchList(Tuple *, Tuple *);
    static Tuple *AddToBranchList(Tuple *, Tuple *);
};
struct LabelTls {
    char field_0[0x11500];
    int labelGeneration;
};
extern __declspec(thread) LabelTls tls_8;
__declspec(noreturn) void assert(const unsigned short *, int);
// @ 0x1004b520 forced 0,1,2,5,6,7,12,18,19,21,3,4,8,9,10,11/13,14,15,16,17,20
Tuple *Tuple::CopyUniqueList(Tuple *list, Tuple **map)
{
    LabelTls *state = &tls_8;
    __assume(state != 0);
    int generation = ++state->labelGeneration;
    Tuple *t = list;
    do {
        if (t->flags & 1)
            ClearRenameTmpSyms(t);
        else if (Read_kind(t) == 0x1a)
            t->field_3c = generation;
        t = t->next;
    } while (t);
    Tuple *copy = CopyUniqueTupleList(list, map);
    for (t = copy; t; t = t->next) {
        unsigned char kind = Read_kind(t);
        if (kind == 0x11) {
            if (HasBranchLabel(t)) {
                Tuple *label = t->src->symbol->label;
                if (Read_kind(label) != 0x1a)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\tuple.c", 0x93d);
                if (label->field_3c == generation)
                {
                    Tuple *copied = GetCopiedLabel(label, list, copy);
                    ReplaceBranchTarget(t, copied, 0);
                }
            }
        } else if (kind == 0x13) {
            RemoveFromBranchList(t->target, t);
            t->target = GetCopiedLabel(t->target, list, copy);
            AddToBranchList(t->target, t);
            for (Tuple *c = t->cases; c; c = c->next) {
                RemoveFromBranchList(c->caseTarget, c);
                c->caseTarget = GetCopiedLabel(c->caseTarget, list, copy);
                AddToBranchList(c->caseTarget, c);
            }
        }
    }
    return copy;
}
