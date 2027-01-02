#include "decls.h"
#include "context.h"

Tuple *__fastcall LurRenameReductionInstrs(Tuple *a, Tuple *b);

// @ 0x101ac130 forced shrinkwrap off
Tuple *__fastcall LurRenameReductions(tagLOOP *loop, Tuple *t, int n)
{
    (void)n;
    Tuple *result = 0;
    ReductionExit *e = (ReductionExit *)loop->lur->reductions;
    if (e) {
        tagCONS_CELL **cell = (tagCONS_CELL **)tlsContext.tls_f05c;
        do {
            Tuple *element = e->field_4;
            result = LurRenameReductionInstrs(t, element);
            LurListPush(result, element, cell++);
            e = e->next;
        } while (e);
    }
    return result;
}
