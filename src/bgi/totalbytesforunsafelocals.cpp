// Lays out the unsafe locals in guarded slots and gives the bytes they take.
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;
    char field_10[0x14];
    long size;
};
struct tagFUNC { char field_0[0x4c]; int stackAlign; };
struct BgiTls {
    char field_0[0xb960];
    tagSYMLIST *unsafeHead;
    tagSYMLIST *unsafeTail;
    char field_b968[0xdccc - 0xb968];
    tagFUNC *func;
};
extern __declspec(thread) BgiTls tls_0;
#include "accessors.h"
CHECKED_READ(func)
void SetStackAlignment(tagFUNC *);
_tag_NSYMLIST *ReverseList(_tag_NSYMLIST *);
tagSYM *SSGetBESym(tagSYMBOL *);
void ChangeSymbolAlignment(tagSYMBOL *, unsigned);
long allotemp(long, long);
void InsertGuardAfter(tagSYMBOL *, int);
// @ 0x101c8ff0 forced conv ?InsertGuardAfter@@YIXPAUtagSYMBOL@@H@Z dead=1; frame align pad; reg t245 ecx; prio t248 first; reg t244 eax
long TotalBytesForUnsafeLocals(_tag_NSYMLIST *list)
{
    if (!list->count)
        return 0;
    BgiTls *state = &tls_0;
    int saved = Read_func(&tls_0)->stackAlign;
    SetStackAlignment(Read_func(&tls_0));
    for (tagSYMLIST *l = ReverseList(list)->head; l; l = l->next) {
        tagSYMBOL *sym = l->sym;
        tagSYM *s = SSGetBESym(sym);
        ChangeSymbolAlignment(l->sym, 0x10);
        sym->offset = allotemp(s->base->size, 1 << (sym->field_40 >> 4));
        InsertGuardAfter(sym, 0);
    }
    long total = state->unsafeHead->sym->offset - state->unsafeTail->sym->offset;
    state->func->stackAlign = saved;
    return total;
}
