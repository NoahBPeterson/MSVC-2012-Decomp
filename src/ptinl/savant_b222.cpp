// Functions of ptinl.obj, wpautl.obj and p2symtab.obj brought together in one file.
#include "tuple.h"

struct tagBV;
struct tagSYMBOL;

// A symbol: the head of its equivalence list at 0x0c, a bit number at 0x20 and the range
// [offset, offset + size) at 0x28/0x24.
struct tagSYM {
    char field_0[0xc];
    tagSYM *equiv;             // 0x0c
    tagSYM *nextEquiv;         // 0x10
    char field_14[0xc];
    unsigned long key;         // 0x20
    long size;                 // 0x24
    long offset;               // 0x28
};
struct tagSYMLIST {
    tagSYMLIST *next;          // 0x00
    tagSYMBOL *sym;            // 0x04
};

// The cursor SbvNextEx advances.
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);

static __forceinline bool Overlap(tagSYM *sym, tagSYM *other)
{
    return sym == other || (sym->offset < other->offset + other->size &&
                            other->offset < sym->offset + sym->size);
}

// @ 0x1017d2e0 forced 0,1,8,61,9,30,31,51,32,41,50,52,53,54,59,60,10,19,29,42,43,48,49,33,34,37,38,39,40,11,12,13,16,17,18,35,36~,55,57,58,56,20,21,28,2,3,14,15~,22/4,5,6,7,23,24,25,26,27,44,45,46,47; reg _t$1 ebx
void __fastcall PtInlGetInstrEffect(Tuple *t, tagBV *defs, tagBV *uses)
{
    tagSYM *sym;
    tagSBVNEXTPOS pos;
    if (!(t->flags & TUPLE_IS_INSTR)) {
        if (t->opcode == 0x599)
            for (tagSYMLIST *p = (tagSYMLIST *)t->field_28; p; p = p->next)
                for (sym = SSGetBESym(p->sym); sym; sym = sym->nextEquiv)
                    SbvSetBit(defs, sym->key);
        return;
    }
    for (Tuple *d = t->dst; d; d = d->next) {
        if (d->kind == 2) {
            sym = d->sym;
            for (tagSYM *p = sym->equiv; p; p = p->nextEquiv)
                if (Overlap(sym, p))
                    SbvSetBit(defs, p->key);
        } else if (d->kind > 4 && d->kind <= 6) {
            for (unsigned long key = SbvNextEx((tagBV *)t->field_2c, &pos); key != ~0UL;
                 key = SbvNextEx(0, &pos))
                for (sym = SymKeyToSym(key); sym; sym = sym->nextEquiv)
                    SbvSetBit(defs, sym->key);
            SbvSetBit(defs, -2);
        }
    }
    for (Tuple *s = t->src; s; s = s->next) {
        if (s->kind == 2) {
            sym = s->sym;
            for (tagSYM *p = sym->equiv; p; p = p->nextEquiv)
                if (Overlap(sym, p))
                    SbvSetBit(uses, p->key);
        } else if (s->kind > 4 && s->kind <= 6) {
            for (unsigned long key = SbvNextEx((tagBV *)t->field_2c, &pos); key != ~0UL;
                 key = SbvNextEx(0, &pos))
                for (sym = SymKeyToSym(key); sym; sym = sym->nextEquiv)
                    SbvSetBit(uses, sym->key);
            SbvSetBit(uses, -2);
        }
    }
    if (t->kind == 0xe || t->kind == 0x12) {
        for (unsigned long key = SbvNextEx((tagBV *)t->field_2c, &pos); key != ~0UL;
             key = SbvNextEx(0, &pos))
            for (sym = SymKeyToSym(key); sym; sym = sym->nextEquiv) {
                SbvSetBit(defs, sym->key);
                SbvSetBit(uses, sym->key);
            }
        SbvSetBit(defs, -2);
        SbvSetBit(uses, -2);
    }
}

// ---------------------------------------------------------------------------
// p2symtab.obj: puts the initializer symbols back into Eentry_list in the order
// their segments are evaluated.

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

struct tagMOD;

struct tagSYMBOL {
    tagSYMBOL *nextL2;         // 0x00
    char *name;               // 0x04
    tagMOD *module;           // 0x08
    tagSYMBOL *segment;        // 0x0c
    tagSYMBOL *field_10;       // 0x10
    char field_14[0x10];
    tagSYMBOL *field_24;       // 0x24
    char field_28[0x58];
    tagSYMBOL *eeNext;        // 0x80
    tagSYMBOL **eeLink;       // 0x84
    char field_88[5];
    unsigned char field_8d;   // 0x8d
};

struct tagMOD {
    tagMOD *next;             // 0x00
    void *context;            // 0x04
    char field_8[0x1c];
    tagSYMLIST *field_24;      // 0x24
};

// A node of the sorted list: the symbol at +8.
struct SsrNode {
    SsrNode *next;            // 0x00
    SsrNode *prev;            // 0x04
    tagSYMBOL *symbol;        // 0x08
};

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) void *tls_854;

extern unsigned char g_10018870[];
void __fastcall assert(const unsigned char *, int);
char *__fastcall getmem(unsigned pool, unsigned size);
tagSYMBOL *__fastcall SsrInitGetFirstSymbolic(tagSYMBOL *);

// strcmp of two names: two bytes at a time, as the original expands it.
static __forceinline int SsrNameCompare(const char *a, const char *b)
{
    for (;;) {
        if (*a != *b)
            return *a < *b ? -1 : 1;
        if (!*a)
            return 0;
        if (a[1] != b[1])
            return a[1] < b[1] ? -1 : 1;
        a += 2;
        b += 2;
        if (!a[-1])
            return 0;
    }
}

// @ 0x100f4610 open 82% regalloc: the original keeps the sorted-list head in ebx and the insertion hint in edi; this build needs an 8-byte larger frame and other registers, and the profile's cold piece is not reproduced
void __fastcall SsrSortInitializerEvalOrder(tagSYMBOL *first, tagSYMBOL *last)
{
    tagMOD *saved = tls_850;
    SsrNode *head = 0;
    SsrNode *hint = 0;
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->context;
        for (tagSYMLIST *p = tls_850->field_24; p; p = p->next) {
            tagSYMBOL *newSym = p->sym;
            SsrNode *q = hint;
            if (q) {
                const char *newName = newSym->segment->name;
                for (;;) {
                    const char *qName = q->symbol->segment->name;
                    if (qName != newName && SsrNameCompare(qName, newName) > 0) {
                        q = q->prev;
                        if (q)
                            continue;
                    }
                    break;
                }
            }
            SsrNode *node = (SsrNode *)getmem(8, sizeof(SsrNode));
            node->symbol = newSym;
            node->prev = q;
            if (q) {
                node->next = q->next;
                if (q->next)
                    q->next->prev = node;
                q->next = node;
            } else if (head) {
                node->next = head;
                head->prev = node;
                head = node;
            } else {
                head = node;
            }
            if (q == hint)
                hint = node;
        }
    }
    tls_850 = saved;

    for (SsrNode *n = head; n; n = n->next) {
        tagSYMBOL *sym = SsrInitGetFirstSymbolic(n->symbol);
        if (!sym)
            continue;
        if ((sym->field_8d >> 2) & 1)
            assert(g_10018870, 0x1e91);
        sym->field_8d |= 4;
        if (sym == first) {
            first = sym->eeNext;
            if (first)
                first->eeLink = 0;
        } else {
            if (!sym->eeLink)
                assert(g_10018870, 0x1e9b);
            *sym->eeLink = sym->eeNext;
            if (sym->eeNext)
                sym->eeNext->eeLink = sym->eeLink;
        }
        if (!Eentry_list.value) {
            Eentry_list.value = sym;
            sym->eeNext = 0;
            sym->eeLink = &Eentry_list.value;
        } else {
            tagSYMBOL **link = &last->eeNext;
            *link = sym;
            sym->eeLink = link;
        }
        last = sym;
    }
    if (first) {
        if (!Eentry_list.value) {
            Eentry_list.value = first;
            first->eeLink = &Eentry_list.value;
        } else {
            tagSYMBOL **link = &last->eeNext;
            *link = first;
            first->eeLink = link;
        }
    }
}
