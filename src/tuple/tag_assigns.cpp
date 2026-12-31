// build: ltcg /Ob1
#include "tuple.h"
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x2c];
    unsigned char kind, field_35, flags36;
    char field_37[8];
    unsigned char storageFlags;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *base, *next;
    char field_14[12];
    int number;
};
int MscIsTupCopy(Tuple *, int);

// The tag store preserves ecx for the copy test.
__declspec(noinline) void Tuple::SetSymbolTag(Tuple *t, tagSYM *tag)
{
    int number = tag->number;
    if (number > 65535)
        number = 65535;
    t->symbolTag = (unsigned short)number;
}

// @ 0x10189800 forced 0,2,4,5,6,7,8,10,11,13,9~,1,3,12; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1
Tuple *Tuple::SetSymbolTagAcrossAssignsInBlock(Tuple *t, tagSYM *tag)
{
    if (!(t->flags & 1))
        return 0;
    SetSymbolTag(t, tag);
    if (t->opcode_u32 == 0x510 || MscIsTupCopy(t, 0)) {
        Tuple *src = t->src;
        if ((1u << src->kind) & 6) {
            tagSYM *sym = src->sym;
            tagSYM *base = sym->base;
            if (!base->next) {
                tagSYMBOL *symbol = base->symbol;
                if (!symbol || (symbol->kind == 1 && (symbol->storageFlags & 0xe) == 2 && !symbol->name) ||
                    !(sym->symbol->flags36 & 8))
                    return ReassociateSymbolTagSearchBackward(t->prev, sym, tag);
            }
        }
    }
    return t;
}
