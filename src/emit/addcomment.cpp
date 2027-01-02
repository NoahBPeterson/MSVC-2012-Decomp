#include "accesscontrolled.h"
struct comment {
    comment *next;
    int kind;
    char *text;
};
extern AccessControlled<comment *, ValidateNoWorkerWrite> Comment_list;
char *getmem(unsigned pool, unsigned size);

// Adds a linker comment behind the others.
// @ 0x10187bb0 exact
void add_comment(int kind, char *text)
{
    comment **p;
    for (p = &Comment_list.value; *p; p = &(*p)->next)
        ;
    *p = (comment *)getmem(0, sizeof(comment));
    (*p)->kind = kind;
    (*p)->text = text;
}
