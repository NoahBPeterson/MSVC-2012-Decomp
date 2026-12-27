// Cleans a funclet after lowering: moves its first line number, drops unused labels and puts return values in their registers.
#include "tuple.h"
#include "context.h"
struct tagFUNC;
struct tagSYMTAB;
struct RegionList {
    struct tagREGION *region;
    RegionList *next;
};
struct tagREGION {
    int field_0;
    int kind;
    int field_8;
    RegionList *children;
    tagREGION *parent;
    char field_14[0x10];
    int handlerKind;
    char field_28[0x20];
    tagFUNC *funclet;
    char field_4c[0x10];
    Tuple *start;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    int field_8;
    tagSYMBOL *segment;
    char field_10[0x2f];
    int field_3f;
    char field_43[4];
    unsigned short labelFlags;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xc];
    tagSYMTAB *symtab;
    char field_1c[0x10];
    tagREGION *region;
    RegionList *regions;
    char field_34[0x14];
    int field_48;
    char field_4c[0x98];
    unsigned flags;
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
static __forceinline void SetLine(Tuple *t, unsigned short line) { unsigned n = line; __assume(n <= 0x10000); t->line = (unsigned short)n; }
// @ 0x101890e0 forced 0,1,2,8,22,27,28,23,24,25,26,3,7,4,6,5,9,10,11,13,16,17,18,19,20,12,14,15/21; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; spill _first$1; frame align pad; reg s487 esi
void RgnMdCleanFunclets(tagFUNC *func)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    func->field_48 = state->func->field_48;
    int first = 1;
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (In(t->kind, 0xaffff000)) {
            unsigned short line = t->line;
            if (line) {
                if (first && (func->region->kind == 8 || func->region->kind == 5))
                    SetLine(Tuple::FindNext(func->graph->first->marker, 0x17), line);
                first = 0;
            }
        }
        if (t->opcode == 0x574) {
            Tuple *value = t->src;
            Tuple::UnlinkSrc(t, value);
            unsigned long reg;
            switch (*(unsigned short *)&value->type & 0xfff) {
            case 1:
                reg = 0x31;
                break;
            case 2:
                reg = 0x21;
                break;
            case 4:
                reg = 0x11;
                break;
            default:
                reg = 1;
            }
            if (value->kind == 1 && value->reg && *((unsigned char *)value->reg + 8) == 1 && *(unsigned *)((char *)value->reg + 0x20) == reg)
                continue;
            Tuple *mov = Tuple::MakeUnary(0x13b, value->type, Tuple::MakePhysReg(reg, value->type), value, Tuple::InsertAfter, t);
            SetLine(mov, t->line);
            Tuple::Remove(t, 0);
            t = mov;
        }
        if (t->kind == 0x1a) {
            tagSYMBOL *label = (tagSYMBOL *)t->field_2c;
            if (Bit(label->labelFlags, 0) && func->region->kind == 7 && !label->field_3f)
                Tuple::RemoveLabel(t);
        }
    }
}
