// EhFreeOPPUSHSTATE (ehexcept.obj).
#include "tuple.h"

struct _eh_info;

struct HandlerList {
    struct HandlerOwner *field_0;
};

struct HandlerOwner {
    char field_0[0x1c];
    Tuple *tuples;                      // 0x1c
};

struct SharedHandler {
    char field_0[8];
    HandlerList *field_8;
    char field_c[0x58];
    unsigned refs;                      // 0x64
};

struct _eh_node_info {
    int field_0;
    int kind;                           // 0x04
    char field_8[0x40];
    void *field_48;                     // 0x48
};

struct _eh_node {
    _eh_node_info *field_0;
    _eh_node *field_4;
};

struct OPPUSHSTATE {
    int field_0;
    _eh_info *info;                     // 0x04
};

struct _eh_info {
    _eh_info *hashNext, *next, *stackNext, *original;
    union {
        unsigned char byte_10;
        struct {
            unsigned kind : 8;
            unsigned hasFlag : 1;
            unsigned field_11 : 1;
            unsigned keepLabel : 1;
        };
    };
    int state, previousState;
    _eh_info *owner;
    int field_20;
    unsigned long flag;
    void *flagSymbol;
    int field_2c, field_30;
    SharedHandler *handler;             // 0x34
};

struct EhFunc {
    char field_0[0x30];
    _eh_node *field_30;
    char field_34[0xe4 - 0x34];
    unsigned field_e4;                  // 0xe4
};

extern __declspec(thread) int tls_12428;
extern __declspec(thread) EhFunc *tls_dccc;
extern __declspec(thread) _eh_info *tls_db3c;
extern __declspec(thread) int tls_dd1c;
extern __declspec(thread) int tls_dd20;

// @ 0x1007c690 forced 0,2,1,3,4,5,6,22,23,9,10,11,12,18,19,13,14,15,16,17,20,7,21,24,8; counts entry=1000 fill; speed off; prio _what$1 first; reg _what$1 ebx
static __forceinline _eh_info *InfoOf(Tuple *t)
{
    return ((OPPUSHSTATE *)t->field_3c)->info;
}

// Read again at each use.
static __forceinline SharedHandler *HandlerOf(_eh_info *info)
{
    return *(SharedHandler *const volatile *)&info->handler;
}

void __fastcall EhFreeOPPUSHSTATE(Tuple *t)
{
    int keep = 1;
    if (tls_12428)
        return;
    _eh_info *info = InfoOf(t);
    if (!info)
        return;
    if (!HandlerOf(info))
        return;
    HandlerOf(info)->refs--;
    if (HandlerOf(info)->refs == 0) {
        for (_eh_node **link = &tls_dccc->field_30; *link; link = &(*link)->field_4) {
            _eh_node *node = *link;
            _eh_node_info *what = node->field_0;
            if (what->kind == 7 && what->field_48 == InfoOf(t)->handler) {
                *link = node->field_4;
                break;
            }
        }
        Tuple::FreeList(InfoOf(t)->handler->field_8->field_0->tuples);
    }
    for (_eh_info *p = tls_db3c; p; p = p->next) {
        if (p->kind == 7 || p->kind == 6 || p != InfoOf(t))
            keep &= p->keepLabel;
        else
            p->keepLabel = 1;
    }
    if (keep) {
        tls_dccc->field_e4 &= ~0x200000;
        if (!(tls_dccc->field_e4 & 0x800000)) {
            tls_dd1c = 0;
            tls_dd20 = 0;
        }
    }
}
