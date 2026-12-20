#include "vect.h"

struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[0xe];
    Tuple *definition;
};

// What a kind-0x1f tuple's field_3c points at; field_20 is the use it owns.
struct PhiRecord {
    char field_0[0x20];
    Tuple *field_20;
};

class DataDependence {
    static bool DD_InstrHasTwoIvs(Tuple *);
};

// Both operands are registers without a definition whose use hangs off a kind-0x1f tuple that owns it.
// @ 0x101a4c60 open 60% schedule: original keeps the mask test (xor/inc/shl/and 6) and the prev/kind loads separate for each use, and has the ebp frame with a spare word; the build merges them into one test al,6 and one load
bool DataDependence::DD_InstrHasTwoIvs(Tuple *instr)
{
    Tuple *a = instr->src;
    Tuple *b = a->next;
    if (!((1u << a->kind) & 6))
        return false;
    if (((1u << a->kind) & 6) && a->sym->definition)
        return false;
    Tuple *use = a->ud_link;
    if (!use || !use->prev || use->prev->kind != 0x1f || use != ((PhiRecord *)use->prev->field_3c)->field_20)
        return false;
    if (!((1u << b->kind) & 6))
        return false;
    if (((1u << b->kind) & 6) && b->sym->definition)
        return false;
    use = b->ud_link;
    if (!use || !use->prev || use->prev->kind != 0x1f || use != ((PhiRecord *)use->prev->field_3c)->field_20)
        return false;
    return true;
}
