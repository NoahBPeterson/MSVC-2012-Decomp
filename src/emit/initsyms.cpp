#include "symlist.h"
#include "fesymbol.h"
struct initil;
void obj_initializer(initil *init);

// Writes the initializer of every symbol on the list.
// @ 0x1011edf0 exact
void obj_initsyms(tagSYMLIST *list)
{
    for (; list; list = list->next)
        obj_initializer(list->symbol->init);
}
