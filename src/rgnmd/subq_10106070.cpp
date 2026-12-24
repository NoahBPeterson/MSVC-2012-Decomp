// @ 0x10106070 forced 0,1,2,3,13,4,5,6,9,12,7,8,10,11; conv ?RgnMdPrepFunclet@@YIXPAUtagREGION@@PAUtagFUNC@@@Z dead=1; reg t295 eax; reg t302 ecx
// build: /Oy
// Closes a funclet region: builds the funclet's symbol/entry and hooks it into
// the tuple stream before the region's start tuple.
#include "regions.h"

struct tagSYMTAB;
// The fields of tagFUNC this function touches (regions.h keeps the rest opaque).
struct FuncletView {
    tagSYMBOL *symbol;                             // 0x00
    int field_4;
    tagFLOWGRAPH *graph;                           // 0x08
    char field_c[0x20];
    tagREGION *region;                             // 0x2c
    RegionList *regions;                           // 0x30
    char field_34[0xb0];
    unsigned flags;                                // 0xe4
};
// The function being compiled, as this function sees it.
struct CurrentFunc {
    struct Symbol {
        int field_0;
        char *name;                                // 0x04
        int field_8;
        tagSYMBOL *base;                           // 0x0c
    } *symbol;                                     // 0x00
    char field_4[0x14];
    tagSYMTAB *symbols;                            // 0x18
};

extern __declspec(thread) int tls_119e8;           // the number of the next funclet
extern __declspec(thread) CurrentFunc *tls_dccc;

char *RgnMakeScopedName(const char *name, const char *scope, int index);
tagSYMBOL *RgnMakeFuncletEntry(char *name, tagSYMBOL *base, int);      // does not read the last argument
tagFUNC *EhMakeFunclet(tagSYMBOL *symbol, tagSYMTAB *symbols);
void RgnMdPrepFunclet(tagREGION *region, tagFUNC *func);
tagSYMBOL *__fastcall symadd(tagSYMBOL *sym, int key);

void __fastcall RgnMdCloseFunclet(Tuple *t, tagREGION *r)
{
    if (r->kind == 8 || r->kind == 6 || r->kind == 5 || r->kind == 7) {
        const char *scope;
        switch (r->kind) {
        case 5:
            scope = "fin";
            break;
        case 6:
            scope = "filt";
            break;
        default:
            scope = "catch";
            break;
        }
        char *name = RgnMakeScopedName(tls_dccc->symbol->name, scope, tls_119e8++);
        tagSYMBOL *entry = RgnMakeFuncletEntry(name, tls_dccc->symbol->base, (int)tls_dccc->symbol);
        FuncletView *funclet = (FuncletView *)EhMakeFunclet(entry, tls_dccc->symbols);
        funclet->flags &= ~0x20000;
        Tuple *before = t->prev;
        if (before->kind == 0x16 && before->opcode == 0x59f)
            before = before->prev;
        Tuple::MoveRangeBefore(funclet->graph->last->last, r->start, before);
        funclet->regions = 0;
        funclet->region = r;
        r->funclet = (tagFUNC *)funclet;
        RgnMdPrepFunclet(r, (tagFUNC *)funclet);
        funclet->symbol = symadd(funclet->symbol, 0);
    }
    r->start = 0;
}
