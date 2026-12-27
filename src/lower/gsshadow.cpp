// Lowering: recording the shadow of the formal parameters in GS.
#include "tuple.h"
#include "context.h"

int LoFindArgReg();

struct TagSym { char pad[0xa]; unsigned char flags_a; };
struct InnerList { char pad[0x1c]; Tuple *head; };
struct FuncInner { InnerList *list; };
struct tagFUNC { char pad[8]; FuncInner *inner; };

// @ 0x10199010 forced counts entry=1000 bi@5.0=0:0:0 fill; speed off
void __fastcall LoRecordGSShadowFormalParams(tagFUNC *fn)
{
    Tuple *t = Tuple::FindNext(fn->inner->list->head, 0x17);
    tlsContext.argRegisters = 0;
    for (Tuple *a = *(Tuple **)&t->field_2c; a; a = a->next) {
        if (LoFindArgReg() == -1)
            continue;
        ((TagSym *)a->sym)->flags_a |= 8;
    }
}
