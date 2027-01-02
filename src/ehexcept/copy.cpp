// Copy the state a call saves around an exception handler.
struct _eh_info;
#include "tuple.h"

struct OPPUSHSTATE {
    int field_0, field_4, field_8, field_c, field_10, field_14, field_18;
};

char *__fastcall getmem(unsigned pool, unsigned size);
_eh_info *__fastcall new_copy_ehinfo(_eh_info *);

// @ 0x10224fc0 forced shrinkwrap off; reg t171 ecx
// the spilled destination reload a little differently; same instructions and length otherwise
void __fastcall EhCopyOPPUSHSTATE(Tuple *src, Tuple *dest)
{
    Tuple *s = src;
    Tuple *d = dest;
    OPPUSHSTATE *copy;
    if (((OPPUSHSTATE *)s->field_3c_ptr)->field_4 == 0)
        return;
    copy = (OPPUSHSTATE *)getmem(0, 0x1c);
    d->field_3c_ptr = copy;
    *copy = *(OPPUSHSTATE *)s->field_3c_ptr;
    _eh_info *ehi = (_eh_info *)((OPPUSHSTATE *)s->field_3c_ptr)->field_4;
    OPPUSHSTATE *target = (OPPUSHSTATE *)d->field_3c_ptr;
    target->field_4 = (int)new_copy_ehinfo(ehi);
}
