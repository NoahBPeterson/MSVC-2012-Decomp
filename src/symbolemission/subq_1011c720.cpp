// build: /O2
// SymbolEmission::CompareSymOrderInternal: sort order of two symbols.
#include <string.h>
#pragma intrinsic(strcmp)
#include "accessors.h"


struct tagMOD {
    char field_0[0x390];
    unsigned short index;           // 0x390
};

struct tagSYMBOL;

// What a function symbol (kind 9) knows about the function it is a piece of.
struct SymbolOwner {
    char field_0[0x1c];
    tagSYMBOL *symbol;              // 0x1c
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;                // 0x00
    char *name;                     // 0x04
    tagMOD *module;                 // 0x08
    char field_c[0x1c];             // 0x0c
    unsigned long key;              // 0x28
    char field_2c[8];               // 0x2c
    unsigned char kind;             // 0x34
    unsigned char field_35;         // 0x35
    unsigned char flags_36;         // 0x36: 0x10 sorts the symbol first
    char field_37[0x13];            // 0x37
    // The rest depends on the kind.
    union {
        struct {                    // kind 3
            tagSYMBOL *base;        // 0x4a
        };
        struct {                    // kind 9
            char field_4a;
            unsigned char field_4b;     // 0x4b
            unsigned char field_4c;     // 0x4c
            char field_4d[0x11];        // 0x4d
            tagSYMBOL *parent;          // 0x5e
            unsigned char field_62;     // 0x62
            char field_63[4];           // 0x63
            SymbolOwner ***owner;       // 0x67
        };
        struct {                    // kind 1
            char field_4a_1[0x15];
            tagSYMBOL *associated;      // 0x5f
            char field_63_1;
            unsigned emissionId;        // 0x64
        };
    };
};
#pragma pack(pop)

extern __declspec(thread) unsigned tls_f70c;    // the last emission id given out

class SymbolEmission {
    static int CompareSymOrderInternal(tagSYMBOL *a, tagSYMBOL *b);
};

// b's kind is read again for each test.
static __forceinline unsigned char KindOf(const volatile tagSYMBOL *s)
{
    return s->kind;
}

// The symbol that a function symbol belongs to, or null.
static __forceinline tagSYMBOL *ParentOf(tagSYMBOL *s)
{
    unsigned char storage = s->field_4b;
    __assume(s != 0);
    if (storage == 7) {
        if (s->field_62 != 5 && s->field_62 != 8)
            return 0;
    } else if (s->field_4c == 0 || s->field_4c == 0x1b) {
        return 0;
    }
    return s->parent;
}

static __forceinline unsigned char SortsFirst(tagSYMBOL *s)
{
    unsigned char bit = (s->flags_36 >> 4) & 1;
    __assume(s != 0);
    return bit;
}

// @ 0x1011c720 open 85% regalloc: x
int SymbolEmission::CompareSymOrderInternal(tagSYMBOL *a, tagSYMBOL *b)
{
    for (;;) {
        if (a->module != b->module)
            return a->module->index > b->module->index ? 1 : -1;

        unsigned ka = a->kind;
        if (ka == 9 && KindOf(b) != 9)
            return -1;
        if (KindOf(b) == 9 && ka != 9)
            return 1;
        if (ka == 4 && KindOf(b) != 4)
            return -1;
        if (KindOf(b) == 4 && ka != 4)
            return 1;
        if (ka == 3 && KindOf(b) == 3) {
            tagSYMBOL *baseA = a->base;
            tagSYMBOL *baseB = b->base;
            if (baseA == baseB)
                return a->key > b->key ? 1 : -1;
            a = baseA;
            b = baseB;
            continue;
        }
        if (ka == 3)
            return -1;
        unsigned kb = b->kind;
        if (kb == 3)
            return 1;

        tagSYMBOL *x = 0;
        tagSYMBOL *y = 0;
        if (ka == 1)
            x = a->associated;
        if (kb == 1)
            y = b->associated;
        if (x) {
            if (!y)
                return -1;
            if (x == y) {
                if (a->emissionId == 0)
                    a->emissionId = ++tls_f70c;
                if (b->emissionId == 0)
                    b->emissionId = ++tls_f70c;
                if (a->emissionId > b->emissionId)
                    return 1;
                return -1;
            }
            a = x;
            b = y;
            continue;
        }
        if (y)
            return 1;

        tagSYMBOL *p = 0;
        tagSYMBOL *q = 0;
        if (ka == 9)
            p = ParentOf(a);
        if (kb == 9)
            q = ParentOf(b);
        if (p == b)
            return 1;
        if (q == a)
            return -1;
        if (p == q) {
            p = a;
            q = b;
        } else {
            if (!p)
                p = a;
            if (!q)
                q = b;
        }

        unsigned char first = SortsFirst(p);
        if (first && (q->flags_36 & 0x10))
            return a->key > b->key ? 1 : -1;
        if (first)
            return -1;
        if (q->flags_36 & 0x10)
            return 1;
        int order = strcmp(p->name, q->name);
        if (order != 0 || p->kind != 9)
            return order;
        a = (**p->owner)->symbol;
        b = (**q->owner)->symbol;
    }
}
