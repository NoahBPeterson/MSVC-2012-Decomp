// build: /O2
// SymbolEmission::CompareSymOrderInternal: sort order of two symbols.
#include <string.h>
#pragma intrinsic(strcmp)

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
    unsigned char : 4;              // 0x36
    unsigned char sortsFirst : 1;
    unsigned char : 3;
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

static __forceinline unsigned KindOf(const tagSYMBOL *s)
{
    unsigned kind = s->kind;
    return kind;
}

// The symbol that a function symbol belongs to, or null.
static __forceinline tagSYMBOL *ParentOf(tagSYMBOL *s)
{
    unsigned char storage = s->field_4b;
    if (storage == 7) {
        if (s->field_62 == 5 || s->field_62 == 8)
            return s->parent;
        return 0;
    }
    if (s->field_4c != 0 && s->field_4c != 0x1b)
        return s->parent;
    return 0;
}

// The number a symbol was given when it was first asked for one.
static __forceinline unsigned EmissionIdOf(tagSYMBOL *s)
{
    if (s->emissionId == 0)
        s->emissionId = ++tls_f70c;
    return s->emissionId;
}

// @ 0x1011c720 forced 0,1,2,3,7,8,9,11,12,13,14,15,16,17,18,19,20,32,33,34,85,35,36,30,31,26,27,10~,39,40,41,42,71,37,38,50,51,52,53,54,55,56,57,58,22,23,6~,45,46,65,73,68,47,48,77,70,43,44,61,63,21,25,64,28,29,59,4,5,82,84~,49,78,72,66,74,83,24~,86,67,75,76,69,79,80,81/87,88,60,62,89; counts entry=1000 bi@1.0=0:0:0 L3#1=1/0 L7#1=30/1 L11#1=30/1 L15#1=30/1 L29#1=9/1 L31#1=9/1 L33#1=9/1 L37#1=1/30 L47#1=9/1 L49#1=9/1 L55#1=1/9 L75#1=1/0 fill; reg _kind$1#1 ecx; prio _kind$1#7 last; reg _p$1 ebx; reg _order$1 ecx; reg _nameA$1 ecx
int SymbolEmission::CompareSymOrderInternal(tagSYMBOL *a, tagSYMBOL *b)
{
    for (;;) {
        if (a->module != b->module)
            return a->module->index > b->module->index ? 1 : -1;

        // Each line tests a's kind first, so no read of b's kind stands in front of all the others.
        if (KindOf(a) == 9 && KindOf(b) != 9)
            return -1;
        if (KindOf(a) != 9 && KindOf(b) == 9)
            return 1;
        if (KindOf(a) == 4 && KindOf(b) != 4)
            return -1;
        if (KindOf(a) != 4 && KindOf(b) == 4)
            return 1;
        if (KindOf(a) == 3 && KindOf(b) == 3) {
            if (a->base == b->base)
                return a->key > b->key ? 1 : -1;
            b = b->base;
            a = a->base;
            continue;
        }
        if (KindOf(a) == 3)
            return -1;
        if (KindOf(b) == 3)
            return 1;

        tagSYMBOL *x = 0;
        tagSYMBOL *y = 0;
        if (KindOf(a) == 1)
            x = a->associated;
        if (KindOf(b) == 1)
            y = b->associated;
        if (x) {
            if (!y)
                return -1;
            if (x == y)
                return EmissionIdOf(a) > EmissionIdOf(b) ? 1 : -1;
            b = y;
            a = x;
            continue;
        }
        if (y)
            return 1;

        tagSYMBOL *p = 0;
        tagSYMBOL *q = 0;
        if (KindOf(a) == 9)
            p = ParentOf(a);
        if (KindOf(b) == 9)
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

        if (p->sortsFirst && q->sortsFirst)
            return a->key > b->key ? 1 : -1;
        if (p->sortsFirst)
            return -1;
        if (q->sortsFirst)
            return 1;

        const char *nameA = p->name;
        const char *nameB = q->name;
        int order = strcmp(nameA, nameB);
        if (order == 0 && p->kind == 9) {
            SymbolOwner *ownerA = **p->owner;
            SymbolOwner *ownerB = **q->owner;
            // c2 folds a small local into its use unless an assertion comes after it. Without this one the kinds above
            // stay in byte registers, and a's owner is read to the end before b's.
            __assume(ownerA != 0);
            a = ownerA->symbol;
            b = ownerB->symbol;
            continue;
        }
        return order;
    }
}
