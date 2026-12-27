// p2symtab.obj: for a dllimport symbol, make its "__imp_" twin
// (2005 reference: p2symtab.c:1513, adapted to the 17.00 helpers).
#include "context.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;                     // +4
    char field_8[0x34 - 8];
    unsigned char kind;             // +0x34
    char field_35[0x3b - 0x35];
    unsigned flags;                 // +0x3b
    char field_3f[0x42 - 0x3f];
    unsigned char attr2;            // +0x42
    char field_43[0x58 - 0x43];
    unsigned field_58;              // +0x58
    char field_5c[0x80 - 0x5c];
    unsigned field_80;              // +0x80
    unsigned field_84;              // +0x84
};
#pragma pack(pop)

struct import_st {
    import_st *next;                // +0
    tagSYMBOL *imp;                 // +4
    tagSYMBOL *twin;                // +8
};

struct tagSYMTAB;
struct tagMOD {
    char field_0[0x398];
    unsigned flags;                 // +0x398
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0, MEMPOOL_FOUR = 4 };
tagSYMBOL *__fastcall dupsym(tagSYMBOL *s, tagMEMPOOL pool);
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *sym, unsigned long key);
tagSYMBOL *__fastcall putsym(tagSYMTAB *table, tagSYMBOL *sym);
void __fastcall SsrChangeAlignment(tagSYMBOL *s, unsigned char align);

extern tagSYMTAB Symtab0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagIMPORT;
extern AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea490;    // ImportList
struct tagIMPORT;
extern AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea494;     // ImportFree

template <class T> T *__fastcall MscListNew(int pool, T **freeList);

// @ 0x101a76a0 forced 0,3,4,5,9,10,12,17,18,19,1,2,6,7,8/11,13,14,15,16; conv ??$MscListNew@Uimport_st@@@@YIPAUimport_st@@HPAPAU0@@Z dead=0
tagSYMBOL *__fastcall add_import(tagSYMBOL *s)
{
    tagSYMBOL *d;
    tagSYMBOL *r;

    tagMOD *m = tlsContext.module;
    __assume(m != 0);
    if ((m->flags & 2) != 0 && s->kind == 4)
        return 0;

    d = dupsym(s, MEMPOOL_FOUR);
    SSSetKey(d, newkey());
    d->name = s->name + 6;
    if (s->kind == 1 || s->kind == 2 || s->kind == 8) {
        s->attr2 &= ~0x20;
        unsigned n = 0;
        unsigned v = 4;
        do { n++; v >>= 1; } while (v != 0);
        SsrChangeAlignment(s, n);
    }
    if (d->kind == 4 && (d->flags & 0x8000) != 0) {
        d->field_58 = 0;
        d->field_80 = 0;
        d->field_84 = 0;
    }
    r = putsym(&Symtab0, d);
    if (r != d) {
        if (!(r->flags & 0x800) && (s->kind != 4 || !(s->flags & 0x4000))) {
            s->flags &= ~0x400u;
            s->name += 6;
        }
        return r;
    }
    r->flags |= 0x800;
    import_st *n = MscListNew<import_st>(4, (import_st **)&g_103ea494.value);
    n->imp = s;
    n->twin = r;
    n->next = ((import_st *)g_103ea490.value);
    g_103ea490.value = (tagIMPORT *)(n);
    return r;
}
