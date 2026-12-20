// Walks a chain of tuples and calls visit on each, descending into nested lists.
struct tagFUNC;

struct TupleList {
    char field_00[0x1c];
    class Tuple *first; // 0x1c
};
struct TupleListHolder {
    TupleList *list; // 0x00
};
struct TupleOwner {
    char field_00[8];
    TupleListHolder *holder; // 0x08
};
struct TupleBlock {
    char field_00[4];
    struct TupleBlockInner *inner; // 0x04
};
struct TupleBlockInner {
    char field_00[0x34];
    TupleOwner *owner; // 0x34
};

class Tuple {
public:
    int field_00;
    Tuple *next;        // 0x04
    int opcode;         // 0x08
    unsigned char kind; // 0x0c
    unsigned char flags;// 0x0d
    char field_0e[0x2e];
    void *operand;      // 0x3c
};

void __fastcall GSVisitAllAppearancesFwd(tagFUNC *func, Tuple *a, Tuple *start,
                                         void (__fastcall *visit)(tagFUNC *, Tuple *, Tuple *));

// @ 0x10051150 open 90% regalloc: original keeps func in eax, loop is not rotated, and re-reads inner->owner instead of reusing it (ours spills it into the start param slot)
void __fastcall GSVisitAllAppearancesFwd(tagFUNC *func, Tuple *a, Tuple *start,
                                         void (__fastcall *visit)(tagFUNC *, Tuple *, Tuple *))
{
    Tuple *t = start;
    while (t) {
        if (t->kind != 0x17 && (t->flags & 1)) {
            if (t->opcode == 0x579) {
                if (((TupleBlock *)t->operand)->inner->owner)
                    GSVisitAllAppearancesFwd((tagFUNC *)((TupleBlock *)t->operand)->inner->owner, a,
                                             ((TupleBlock *)t->operand)->inner->owner->holder->list->first, visit);
            } else if (t->kind == 0x15) {
                if (t->opcode == 0x555)
                    GSVisitAllAppearancesFwd(func, a, (Tuple *)t->operand, visit);
                else
                    visit(func, a, t);
            } else if (t->opcode != 0x58d) {
                visit(func, a, t);
            }
        }
        t = t->next;
    }
}
