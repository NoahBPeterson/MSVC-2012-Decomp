// globdf.obj: marking indirect references as live.
#include "context.h"

struct tagSYM {
    char pad_0[0x1c];
    void *field_1c;               // 0x1c
    char pad_20[0x19];            // 0x20..0x38
    unsigned char field_39;       // 0x39
    char pad_3a[2];               // 0x3a..0x3b
    void *field_3c;               // 0x3c
    char pad_40[0x10];            // 0x40..0x4f
    void *field_50;               // 0x50
};

struct Tuple {
    void *vtable;                 // 0
    int opcode;                   // 4
};

void __fastcall GdfMarkNonDeadIndirs(tagSYM *sym);

// @ 0x1018f7f0 forced 0,1,2,4,10,5,6,7,8,9,3
void GdfMarkNonDeadIndirs(tagSYM *sym)
{
    void *g = ((void *&)tlsContext.generation);
    if (sym->field_50 == g)
        return;
    sym->field_50 = g;
    Tuple *t = (Tuple *)sym->field_1c;
    if (t) {
        if (t->opcode == 0x4fe) {
            sym->field_39 = 0;
            return;
        }
        if (t->opcode == 0x510)
            return;
        if (t->opcode == 0x51a)
            return;
    }
    void *list = sym->field_3c;
    while (list) {
        GdfMarkNonDeadIndirs((tagSYM *)*(void **)((char *)list + 8));
        list = *(void **)list;
    }
}
