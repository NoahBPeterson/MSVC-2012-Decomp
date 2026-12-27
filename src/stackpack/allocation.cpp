#include "tuple.h"
#include "context.h"

struct tagSYMBOL {
    char field_0[0x18];
    long offset;
    long size;
    unsigned flags;
    char field_24[0x1b];
    unsigned char storage;
    unsigned char alignment;
    char field_41[0x27];
    int field_68;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind, flags, flags_a, field_b;
    tagSYM *equiv, *nextEquiv;
    char field_14[0x10];
    long size;
    int field_28;
    long offset;
    unsigned char alignment;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0x40];
    long stackAlignment;
    char field_50[0x18];
    tagSYMBOL *cookie;
};
struct tagMOD {
    char field_0[0x396];
    unsigned char flags;
};
struct CatchHandler {
    CatchHandler *next;
    char field_4[0x10];
    tagSYMBOL *object;
};
struct _eh_try_info {
    char field_0[0x20];
    CatchHandler *handlers;
};
_eh_try_info *enumerate_trys(_eh_try_info *);
tagSYM *SSGetBESym(tagSYMBOL *);
long allotemp(long, long);

class StackPack {
    void StkAllocateSecurityCookie();
    void StkAllocateTemp(tagSYM *);
protected:
    void EhCatchObjectAlloc(tagFUNC *);
    unsigned char StkGSBufferLevel(tagSYMBOL *);
public:
    void DetectCantPack(tagFUNC *);
};

static __forceinline void AllocateObject(tagSYMBOL *sym)
{
    sym->offset = allotemp(sym->size, 1L << (sym->alignment >> 4));
    sym->flags |= 0x800;
}

// @ 0x101a7af0 forced 0,1,2,7,3,6,8,9,10,4,5
void StackPack::EhCatchObjectAlloc(tagFUNC *)
{
    for (_eh_try_info *info = enumerate_trys(0); info; info = enumerate_trys(info)) {
        for (CatchHandler *h = info->handlers; h; h = h->next) {
            tagSYMBOL *object = h->object;
            if (object && !(object->flags & 0x800))
                AllocateObject(object);
        }
    }
}

// @ 0x10091ff0 forced 0,1,3,4,2
void StackPack::StkAllocateSecurityCookie()
{
    if (tlsContext.module->flags & 1) {
        tagSYMBOL *cookie = tlsContext.func->cookie;
        if (cookie) {
            AllocateObject(cookie);
            SSGetBESym(cookie)->flags |= 0x20;
        }
    }
}

// @ 0x101a70d0 forced 0,1,2,3,13,4,6,9,10,7,8,12,11,5
unsigned char StackPack::StkGSBufferLevel(tagSYMBOL *sym)
{
    if ((sym->storage & 0x20) && (sym->flags & 0x4000000) && sym->size > 4)
        // Byte-valued arms keep the addition in al.
        return sym->field_68 <= 2 ? (unsigned char)5 : (unsigned char)4;
    if (!(sym->flags & 0x4000000))
        return 1;
    for (tagSYM *p = SSGetBESym(sym); p; p = p->nextEquiv)
        if (p->flags_a & 8)
            return 2;
    return 3;
}

static __forceinline long StackAlignment()
{
    return tlsContext.func->stackAlignment ? tlsContext.func->stackAlignment : 16;
}

// @ 0x1017c940 forced 0,1,3,7,2/4,5,6
void StackPack::StkAllocateTemp(tagSYM *sym)
{
    long alignment = (long)(1ui64 << (unsigned char)(sym->alignment - 1));
    sym->offset = allotemp(sym->size, alignment < StackAlignment() ? alignment : StackAlignment());
    sym->flags |= 0x20;
}

// @ 0x10185320 forced 0,1,2,3,12,13,14,4,11,5,10,6,9,7,8
void StackPack::DetectCantPack(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR) || t->opcode != 0x53d)
            continue;
        for (Tuple *src = t->src; src; src = src->next) {
            if (src->kind == 3) {
                tagSYM *sym = src->sym->equiv;
                if (sym->kind == 4 || sym->kind == 3 || sym->kind == 5)
                    sym->flags_a |= 4;
            }
        }
    }
}
