// Stack slot coloring: putting a symbol into one of a stack pack's two lists.

struct tagSYM {
    char field_0[0x1c];
    tagSYM *field_1c;
    char field_20[0x34 - 0x20];
    tagSYM *prev;
    tagSYM *next;
};

class StackPack {
    char field_0[0x1c];
    tagSYM *field_1c;
protected:
    void InsertStackElements(tagSYM *sym, tagSYM *into);
};

// @ 0x10091890 forced 0,4,5,6,7,1,2,3
void StackPack::InsertStackElements(tagSYM *sym, tagSYM *into)
{
    if (!sym) {
        if (field_1c)
            field_1c->next = into;
        into->prev = field_1c;
        into->next = 0;
        field_1c = into;
        return;
    }
    if (sym->prev)
        sym->prev->next = into;
    into->prev = sym->prev;
    sym->prev = into;
    into->next = sym;
}
