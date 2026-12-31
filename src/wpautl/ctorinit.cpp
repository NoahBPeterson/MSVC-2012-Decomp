// build: ltcg
// Whole-program analysis helper: the tuple whose constructor-initialiser names a symbol (wpautl.obj). The whole-program
// link knows that WpaSsrIsCtor leaves edx (the tuple) alone, so t is tested after the call; the body below stands in
// for it and does the same.
#include "tuple.h"

struct tagSYMBOL;

struct tagSYM {
    char pad[0xc];
    int field_c;                                        // +0xc
};

struct Node1 {
    char pad[0x1c];
    Tuple *start;                                       // +0x1c
};

struct tagFUNC {
    tagSYMBOL *ssr;                                     // +0
    char pad[4];
    Node1 **field_8;                                    // +8
};

struct Inner {
    char pad[0xc];
    int field_c;                                        // +0xc
};

struct Mid {
    char pad[0x24];
    Inner *inner;                                       // +0x24
};

struct tagSYMBOL {
    char pad[0x34];
    unsigned char kind;                                 // +0x34
    char pad2[0xa];
    unsigned char flags;                                // +0x3f
};

int __fastcall WpaSsrIsCtor(tagSYMBOL *s)
{
    if (!s || s->kind != 4 || !(s->flags & 1))
        return 0;
    return 1;
}

// @ 0x101ed2a0 forced 0,2,3,4,1,5
int __fastcall WpaIsCtorThisParam(tagFUNC *func, Tuple *t, tagSYM *sym)
{
    if (!WpaSsrIsCtor(func->ssr))
        return 0;
    Tuple *found = t ? t : Tuple::FindNext((*func->field_8)->start, 0x17);
    Mid *mid = (Mid *)found->field_2c;
    return mid->inner->field_c == sym->field_c;
}
