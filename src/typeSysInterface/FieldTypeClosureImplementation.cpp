// Marks every type reachable through a field type (pointers, typedefs, bases) in a bit vector.
struct tagBV;
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

struct BaseLink;
struct tagRICHTYPE {
    unsigned id;
    unsigned kind : 8;
    unsigned : 24;
    char field_8[8];
    tagRICHTYPE *target; // 0x10: pointee for kinds 2 and 7
    tagRICHTYPE *unqualified; // 0x14: kind 5
    BaseLink *bases; // 0x18: kinds 3, 4, 9
};
struct BaseLink {
    tagRICHTYPE *type;
    BaseLink *next;
};

namespace TypeSystem {
// @ 0x1019d280 open 93% frame: original has the and-esp,-8 aligned frame and moves the kind 5/9 blocks out of line (profile order); body is otherwise the same
void __fastcall FieldTypeClosureImplementation(tagRICHTYPE *type, tagBV *bv, unsigned char mark)
{
    do {
        if (SbvTestBit(bv, type->id))
            return;
        switch (type->kind) {
        case 2:
        case 7:
            type = type->target;
            break;
        case 5:
            type = type->unqualified;
            break;
        case 3:
        case 4:
        case 9:
            if (mark)
                SbvSetBit(bv, type->id);
            while (type->kind == 5)
                type = type->unqualified;
            for (BaseLink *b = type->bases; b; b = b->next)
                FieldTypeClosureImplementation(b->type, bv, 1);
            return;
        default:
            return;
        }
    // mark = 1 inside the condition keeps the null test before the store, as the original orders it
    } while (type && (mark = 1));
}
}
