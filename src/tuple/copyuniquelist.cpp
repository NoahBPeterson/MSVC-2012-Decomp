// build: /Zc:wchar_t-
#include "tuple.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(kind)
// Copies a list of tuples and points the copied branches and switches at the copied labels.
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
__declspec(noreturn) void assert(const unsigned short *, int);
// @ 0x1004b520 forced 0,1,2,5,6,7,12,18,19,21,3,4,8,9,10,11/13,14,15,16,17,20
Tuple *Tuple::CopyUniqueList(Tuple *list, Tuple **map)
{
    CContext *state = &tlsContext;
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
