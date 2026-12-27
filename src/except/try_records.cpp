#include "tuple.h"
#include "context.h"

struct tagSEHINFO {
    tagSEHINFO *next, *field_4;
    int field_8;
    unsigned number, state, enclosingTry, enclosingScope;
    char field_1c[0x8c];
};
char *getmem(unsigned, unsigned);
tagSEHINFO *nearest_enclosing_try();
tagSEHINFO *enclosing_try_or_handler();
void except_push(tagSEHINFO *);

// @ 0x101a2150 forced 0,10,2,11,4,12,6,7,8,1,3,5,9; frame align pad; spill k0; reg tail eax; reg p ecx; counts entry=1000 bi@29.0=0:0:0 fill; speed off
tagSEHINFO *new_tryinfo()
{
    tagSEHINFO *info = (tagSEHINFO *)getmem(0, sizeof(tagSEHINFO));
    info->field_4 = 0;
    if (((unsigned &)tlsContext.tls_dbe0) == ((unsigned &)tlsContext.level))
        info->number = 0;
    else
        info->number = ((unsigned &)tlsContext.tls_dbe0)++;
    info->state = ((unsigned &)tlsContext.ehDepth);
    tagSEHINFO *outer = nearest_enclosing_try();
    info->enclosingTry = outer ? outer->number : ((unsigned &)tlsContext.level);
    outer = enclosing_try_or_handler();
    info->enclosingScope = outer ? outer->number : ((unsigned &)tlsContext.level);
    except_push(info);
    tagSEHINFO **tail = &tlsContext.tries;
    for (;;) {
        tagSEHINFO *p = *tail;
        if (!p)
            break;
        tail = &p->next;
    }
    *tail = info;
    return info;
}

struct tagSYM {
    char field_0[0x35];
    unsigned char kind;
};

// @ 0x100c56a0 forced 0,6,7,9,8,10,11,15,12,13,16,17,1,2,4,3,5,14; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t269 eax; reg t270 ecx; reg t271 eax; reg t272 ecx
Tuple *move_na_unwind(Tuple *t, Tuple **start)
{
    if (!*start) {
        Tuple *p = t;
        while (p) {
            if (p->kind == KIND_LABEL) {
                unsigned char kind = p->indirectSym->kind;
                __assume(kind <= 0xff);
                if (kind == 0x47)
                    break;
            }
            p = p->next;
        }
        *start = p;
    }
    Tuple *label = *start;
    while (label && (label->kind != KIND_LABEL || label->indirectSym != t->src->sym))
        label = label->next;
    if (label) {
        Tuple *end = label->next;
        while (end && (!(end->flags & TUPLE_IS_INSTR) || end->opcode != 0x547))
            end = end->next;
        Tuple *last = end->prev;
        Tuple::Remove(end, 0);
        label->prev->next = last->next;
        last->next->prev = label->prev;
        label->prev = 0;
        last->next = 0;
        Tuple::InsertListAfter(t, label, 0);
    }
    return t->next;
}
