// Gives a funclet the set of symbols its own code and its parents touch, and adds it to every call that enters it.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *AppendSrcSymSet(Tuple *t, unsigned set);
};
struct tagBV;
struct SCOPESTACK {
    int field_0;
    int field_4;
};
struct tagSYM;
struct tagPAS;
struct tagASMINFO {
    tagASMINFO *next;
    int field_4;
    tagPAS *pas;
    int field_c;
    int field_10;
    unsigned number;
    int field_18;
    int field_1c;
};
struct EHSTATE {
    char field_0[0xc];
    tagSYM *sym;
};
struct CALLREF {
    CALLREF *next;
    Tuple *call;
};
struct FUNCLETENTRY {
    struct {
        char field_0[0x1c];
        Tuple *first;
    } *field_0;
};
struct FUNCLETBLOCK {
    char field_0[8];
    FUNCLETENTRY *entry;
};
struct FUNCLET {
    char field_0[8];
    FUNCLET *parent;
    int field_c;
    unsigned char kind;
    char field_11[0x34 - 0x11];
    FUNCLETBLOCK *block;
    CALLREF *calls;
    tagPAS *pas;
    unsigned number;
};
struct SCOPE {
    int field_0;
    FUNCLET *funclet;
};
char *getmem(unsigned pool, unsigned size);
Tuple *EhFuncletTuples(Tuple *t);
void BuildTupleListPointsAtSets(Tuple *first, Tuple *last, tagBV *defs, int, int, tagASMINFO *info, bool);
tagPAS *AddPasToPas(tagPAS *to, tagPAS *from, int);
tagPAS *AddToPas(tagPAS *pas, tagSYM *sym, int);
#define SCOPE_OF(t) ((SCOPE *)(t)->field_3c)
// @ 0x10191810 forced 0,1,7,8,9,10,11,2,3,4,5,6,13,16,17,14,15/18,12; counts entry=1000 fill L142=1/0 L156=1/0 bi@5.0=0:0:0; speed off; conv ?AddPasToPas@@YIPAUtagPAS@@PAU1@0H@Z dead=2
void ItfProcessFunclet(Tuple *t, tagBV *defs, SCOPESTACK *scopes, unsigned level)
{
    if (!SCOPE_OF(t)->funclet->pas) {
        tagASMINFO *info = (tagASMINFO *)getmem(8, 32);
        BuildTupleListPointsAtSets(EhFuncletTuples(t), 0, defs, 0, 1, info, true);
        for (FUNCLET *outer = SCOPE_OF(t)->funclet->parent; outer; outer = outer->parent) {
            if (!outer->pas && outer->kind == 4) {
                tagASMINFO *outerInfo = (tagASMINFO *)getmem(8, 32);
                BuildTupleListPointsAtSets(outer->block->entry->field_0->first, 0, defs, 0, 1, outerInfo, true);
                if (((EHSTATE *&)tlsContext.tls_1168c))
                    outerInfo->pas = AddToPas(outerInfo->pas, ((EHSTATE *)tlsContext.tls_1168c)->sym, 0);
                outer->pas = outerInfo->pas;
                outer->number = tlsContext.tls_ec48;
                outerInfo->number = tlsContext.tls_ec48++;
                outerInfo->field_18 = scopes[level].field_4;
                outerInfo->next = tlsContext.asmInfo;
                tlsContext.asmInfo = outerInfo;
            }
            if (outer->pas) {
                info->pas = AddPasToPas(info->pas, outer->pas, 0);
                break;
            }
        }
        if (((EHSTATE *&)tlsContext.tls_1168c))
            info->pas = AddToPas(info->pas, ((EHSTATE *)tlsContext.tls_1168c)->sym, 0);
        SCOPE_OF(t)->funclet->pas = info->pas;
        SCOPE_OF(t)->funclet->number = tlsContext.tls_ec48;
        info->number = tlsContext.tls_ec48++;
        info->field_18 = scopes[level].field_4;
        info->next = tlsContext.asmInfo;
        tlsContext.asmInfo = info;
    }
    unsigned number = SCOPE_OF(t)->funclet->number;
    for (CALLREF *ref = SCOPE_OF(t)->funclet->calls; ref; ref = ref->next)
        Tuple::AppendSrcSymSet(ref->call, number);
}

