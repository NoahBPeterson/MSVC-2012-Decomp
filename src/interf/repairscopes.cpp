// Repairing the scope markers around a function's entry.
#include "internal.h"
#include "context.h"

struct FuncRec {
    char pad_0[0x1c];
    Tuple *first;
};
struct FuncPart {
    char pad_0[0x20];
    Tuple *field_20;
};
struct FuncSlots {
    FuncRec *rec;
    FuncPart *part;
};
struct tagFUNC {
    char pad_0[8];
    FuncSlots *field_8;
};

struct ScopeRec {
    ScopeRec *next;
    char *end;
};

Tuple *__fastcall ItfRepairOneScope(Tuple *a, Tuple *b);

// @ 0x10099610 forced 0,6,7,8,9,1,5,2,3,4,10; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall ItfRepairScopes(tagFUNC *func)
{
    char *holder = (char *)((void *&)tlsContext.symtab);
    ScopeRec *s = *(ScopeRec **)(holder + 0x10);
    for (; s; s = s->next) {
        char *p = (char *)s + 0xc;
        while (p < s->end) {
            if (*(unsigned char *)(p + 8) != 0x10)
                *(int *)(p + 0x38) = 0;
            p += 0x64;
        }
    }
    tlsContext.tls_ece8 = 0;

    Tuple *entry = Tuple::FindNext(func->field_8->rec->first, 0x17);
    Tuple *a = Tuple::MakePragma(0x598);
    Tuple::InsertAfter(entry, a);
    Tuple *b = Tuple::MakePragma(0x599);
    Tuple::InsertBefore(func->field_8->part->field_20, b);
    ItfRepairOneScope(a, a);
    if (!a->field_28) {
        Tuple::Remove(a, 0);
        Tuple::Remove(b, 0);
    }
}
