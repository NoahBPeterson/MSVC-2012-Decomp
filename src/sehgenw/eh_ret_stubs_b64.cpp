// Return stubs of managed exception handlers, in sehgenw.obj.
#include "tuple.h"

struct tagCORSIG;
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned field_20;                // 0x20
    char pad_24[0x17];                // 0x24..0x3a
    unsigned field_3b;                // 0x3b
    char pad_3f[0x16];                // 0x3f..0x54
    void *field_55;                   // 0x55
};
#pragma pack(pop)
struct tagTUPLIST {
    tagTUPLIST *next;                 // 0x00
    Tuple *tuple;                     // 0x04
};
struct tagSYM {
    TupleType type;                   // 0x00
    char pad_4[4];                    // 0x04
    unsigned char kind;               // 0x08
    char pad_9[3];                    // 0x09
    unsigned field_c;                 // 0x0c
};
struct tagBLOCK {
    char pad_0[0x20];
    Tuple *last;                      // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;                // 0x00
    char pad_4[4];
    tagFLOWGRAPH *graph;              // 0x08
};
enum tagMEMPOOL { MP_HEAP = 0 };

enum { };

extern TupleType g_103fa154;
extern const unsigned long SymExtractOpcode[];

tagCORSIG *__fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *);
tagSYMBOL *__fastcall newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *__fastcall newlabel();

static __forceinline unsigned short SizeOf(const TupleType &type) { return type.bits & 0xfff; }

// @ 0x101b0ca0 forced 0,6,7,8,10,11,15,16,18,19,20,21,23,5,24,17/9,12,13,14,22,1,2,3,4; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2; prio s410 first; reg s410 esi; prio s412 first; reg s412 esi; prio s414 first; reg s414 ecx; slot prev$1 -4; slot var$1 -8; slot t$1 8; prio t574 first; reg t574 ecx; reg t575 eax
void __fastcall WvmEhCreateRetStubs(tagTUPLIST *list, tagTUPLIST *other, tagFUNC *func)
{
    if (list->tuple->type.bits == g_103fa154.bits) {
        Tuple *label;
        if (other)
            label = Tuple::FindOrMakeAnAdjacentLabel(Tuple::FindPrevLabelOrInstr(other->tuple));
        else {
            label = Tuple::FindOrMakeAnAdjacentLabel(
                Tuple::FindPrevLabelOrInstr(func->graph->last->last));
            Tuple::MakeReturn(
                0x621, g_103fa154, 0, 0, Tuple::InsertAfter, label);
        }
        for (tagTUPLIST *l = list; l; l = l->next) {
            Tuple *branch = Tuple::FindNextInstr(l->tuple);
            Tuple::ReplaceBranchTarget(branch, label, 0);
            Tuple::Remove(l->tuple, 0);
        }
        return;
    }

    tagCORSIG *ret = WvmGetNontrivialRetTypeFromSig(func->symbol);
    unsigned short size = SizeOf(list->tuple->type);
    unsigned kind = func->symbol->field_3b & 0x1f;
    tagSYMBOL *name = newname(kind, size, 1, MP_HEAP, 4, 0);
    name->field_55 = ret;
    if (ret)
        name->field_20 |= 0x2000000;
    tagSYM *var = SymMakeUserVar(name);
    Tuple *prev = Tuple::FindPrevLabelOrInstr(func->graph->last->last);
    if (prev->flags & TUPLE_IS_INSTR) {
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(prev, label);
        prev = label;
    }
    Tuple::MakeReturn(
        0x621, var->type, 0, 0, Tuple::InsertAfter, prev);
    unsigned delta = var->kind == 5 ? 0xd : 0;
    Tuple::MakeUnaryNoDst(0x5c8 + delta, var->type,
                          Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                          Tuple::InsertAfter, prev);

    for (tagTUPLIST *l = list; l; l = l->next) {
        Tuple *t = l->tuple;
        Tuple *start = Tuple::FindPrevLabelOrInstr(t);
        Tuple *next = Tuple::FindNextLabelOrInstr(t);
        if (var->kind == 5) {
            if (start->opcode == 0x5d5 && var->field_c == start->src->sym->field_c)
                Tuple::Remove(start, 0);
            else
                Tuple::MakeUnaryNoDst(0x5db, t->type,
                                      Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                                      Tuple::InsertAfter, start);
        } else {
            if (start->opcode == 0x5c8 && var->field_c == start->src->sym->field_c)
                Tuple::Remove(start, 0);
            else
                Tuple::MakeUnaryNoDst(0x5ce, t->type,
                                      Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                                      Tuple::InsertAfter, start);
        }
        Tuple::Remove(t, 0);
        if (next->opcode == 0x6ae)
            Tuple::ReplaceBranchTarget(next, prev, 0);
        else
            Tuple::MakeBranch(0x6ae, 0, prev, 0, 0, Tuple::InsertBefore, next);
    }
}
