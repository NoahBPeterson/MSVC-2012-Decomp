// Stack merging at MSIL branch targets.
#include "tuple.h"
enum tagMEMPOOL { MP_DEFAULT };
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
struct tagSYM {
    char pad[0xa];
    unsigned char gcFlags;               // 0xa
};
struct tag_TARGETFIXUPLIST {
    tag_TARGETFIXUPLIST *next;
    Tuple *stack;
    unsigned offset;
};
extern TupleType g_103fa184;
char *getmem(unsigned, unsigned);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

// @ 0x101fdaf0 forced frame align pad
Tuple *__fastcall MSILHandleNonEmptyStack(Tuple *stack, unsigned offset,
                                         tag_TARGETFIXUPLIST **fixups, Tuple *where)
{
    Tuple *expected = 0;
    tag_TARGETFIXUPLIST *p = *fixups;
    for (; p; p = p->next) {
        if (p->offset == offset)
            break;
        if (p->offset > offset) {
            p = 0;
            break;
        }
    }
    if (p) {
        expected = p->stack;
    } else {
        Tuple *last;
        Tuple *value = stack;
        do {
            Tuple *tmp = Tuple::MakeTmpVar(value->type);
            if (!expected)
                expected = tmp;
            else
                last->prev = tmp;
            last = tmp;
            value = value->prev;
        } while (value);

        p = (tag_TARGETFIXUPLIST *)getmem(8, sizeof(*p));
        p->offset = offset;
        p->stack = expected;
        for (; *fixups; fixups = &(*fixups)->next) {
            if ((*fixups)->offset > offset)
                break;
        }
        p->next = *fixups;
        *fixups = p;
    }

    Tuple *result = expected;
    Tuple *after = where->prev;
    do {
        if (stack->kind != 2 || stack->sym != expected->sym) {
            unsigned base = stack->type.BaseType();
            if (base == 6 || base == 7) {
                unsigned short size = (unsigned short)stack->type.bits & 0xfff;
                Tuple::MakeMbUnary(0x525, stack->type, Tuple::Copy(expected, MP_DEFAULT), stack,
                                   Tuple::MakeIntConst(g_103fa184, size),
                                   Tuple::InsertAfter, after);
            } else {
                if (expected->type.bits != stack->type.bits) {
                    Tuple *pos = where->prev;
                    Tuple *converted = Tuple::Copy(stack, MP_DEFAULT);
                    RdrAddCvts(&converted, expected->type, &pos);
                    converted->prev = stack->prev;
                    stack = converted;
                }
                if (stack->flags & 0x80) {
                    expected->set_isGcPtrRef(1);
                    expected->sym->gcFlags |= 0x40;
                }
                Tuple::MakeUnary(0x510, expected->type, Tuple::Copy(expected, MP_DEFAULT),
                                 stack, Tuple::InsertAfter, after);
            }
        }
        stack = stack->prev;
        expected = expected->prev;
    } while (stack);
    return result;
}
