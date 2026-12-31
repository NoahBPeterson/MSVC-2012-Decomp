// build: ltcg
// Separation of cold code: numbering the instructions of a function by their estimated offset.
#include "block.h"
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(next)

struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;
    char pad_c[0xfc - 0xc];
    tagBLOCK *separated;                            // the first block of the separated code; null if there is none
};

int __fastcall csize(tagFUNC *, Tuple *);

// This walk preserves edx, in which the caller keeps the block.
__declspec(noinline) Tuple *__fastcall Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & 1)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

// An unconditional branch.
static __forceinline bool IsGoto(Tuple *t)
{
    return t->kind == 0x11 && !t->field_3c && t->opcode != 0x54d &&
           ((unsigned)t->opcode <= 0x5bb || (unsigned)t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f ||
            t->opcode == 0x6ae || t->opcode == 0x6af);
}

// @ 0x10214c00 forced conv ?csize@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0; reg _t$1 ecx; reg _t$2 ecx
unsigned __fastcall PogoOptInitSeparation(tagFUNC *func)
{
    unsigned offset = 1;
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0x1a || t->kind == 0x11 || t->kind == 0x13)
            t->rangeNumber = offset;
        if ((t->flags & 1) && t->opcode != 0x577) {
            if (t->kind == 0x11) {
                int size;
                if (IsGoto(t))
                    size = 5;
                else
                    size = 6;
                offset += size;
            } else if (t->kind == 0x13) {
                int targets = 0;
                for (Tuple *label = (Tuple *)t->field_40; label; label = label->next)
                    ++targets;
                if (t->field_50 & 1)
                    offset += targets * 8;
                else
                    offset += 10;
            } else {
                offset += csize(func, t);
            }
        }
    }

    // The blocks without a count at the end of the function go away: take their numbers back.
    for (tagBLOCK *b = func->separated ? func->separated->prev : func->graph->last; b; b = b->prev) {
        if (b->first->next == b->last)
            continue;
        if (b->count)
            break;
        Tuple *t = Read_next(b->first);
        if (t->kind == 0x1a) {
            offset = t->rangeNumber;
            t->rangeNumber = 0;
        }
        for (t = Read_next(b->first); t != b->last; t = t->next) {
            if (t->kind == 0x1a)
                t->rangeNumber = 0;
        }
        t = Tuple::FindPrevInstrBB(b->last);
        if (!t)
            continue;
        if (t->kind == 0x11 || t->kind == 0x13)
            t->rangeNumber = 0;
        if (IsGoto(t) && t->prev->kind == 0x11)
            t->prev->rangeNumber = 0;
    }
    return offset;
}
