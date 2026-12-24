// Whether a class type has another one among its direct or indirect bases.
struct tagRICHTYPE;
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
struct tagRICHTYPE {
    unsigned long id;
    unsigned kind : 8;
    char field_8[8];
    TypeList *bases;
    tagRICHTYPE *base; // the type under a modifier (kind 5)
};

// @ 0x10190540 forced 0,1,2,3,5,9,10,12,13,6,7,8,11/4
int sub_10190540(tagRICHTYPE *base, tagRICHTYPE *type)
{
    if (!base || type->kind == 9 || type == base)
        return 0;
    while (type->kind == 5)
        type = type->base;
    for (TypeList *list = type->bases; list; list = list->next)
        if (list->type == base || sub_10190540(base, list->type))
            return 1;
    return 0;
}
