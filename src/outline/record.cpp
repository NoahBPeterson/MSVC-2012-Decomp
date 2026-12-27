// Recording an outlined entry in the per-thread list.
#include "context.h"
struct tagSYMBOL {
    tagSYMBOL *field_0;
    tagSYMBOL *field_4;
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagSYMBOL *__fastcall OtlMakeOutlineEntry(tagSYMBOL *a, char *b, int arg, int counter);

// @ 0x101df1f0 forced frame align pad
tagSYMBOL *__fastcall OtlRecordOutlineEntry(tagSYMBOL *a, char *b, int arg)
{
    tagSYMBOL *result = OtlMakeOutlineEntry(a, b, arg, ++tlsContext.tls_1156c);
    tagSYMBOL *node = (tagSYMBOL *)getmem(0, 8);
    node->field_4 = result;
    node->field_0 = tlsContext.tls_11568;
    tlsContext.tls_11568 = node;
    return result;
}
