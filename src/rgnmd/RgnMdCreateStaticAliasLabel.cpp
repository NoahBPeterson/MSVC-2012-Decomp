// Region machine-dependent code: a label symbol that stands in for a static symbol.
#include "tuple.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;                     // 0x04
    char field_8[4];
    unsigned field_c;
    char field_10[8];
    unsigned field_18;
    char field_1c[0x18];
    unsigned char kind;             // 0x34
    unsigned char labelKind;        // 0x35
    char field_36[5];
    unsigned long : 5;              // 0x3b
    unsigned long aliasClass : 4;   // bits 5..8 of the dword at 0x3b
    unsigned long : 23;
    char field_3f[8];
    unsigned short flags_47;        // 0x47
};
#pragma pack(pop)

struct FUNCGRAPH {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
};
struct FUNCBODY {
    FUNCGRAPH *graph;
};
struct tagFUNC {
    char field_0[8];
    FUNCBODY *body;                 // 0x08
};

tagSYMBOL *newlabel();
char *namestring2(tagSYMBOL *sym, unsigned char);
char *pstrdup(const char *s, int pool);

// @ 0x10114e20 open 91% schedule: no shrink-wrap in original (esi/edi pushed first) and class test is shr/and/cmp, ours folds to and 0x1e0/cmp 0xa0
tagSYMBOL *__fastcall RgnMdCreateStaticAliasLabel(tagSYMBOL *sym, tagFUNC *func)
{
    if (sym->kind == 4 && sym->aliasClass == 5) {
        Tuple *where = Tuple::FindNext(func->body->graph->first, 0x17);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(where, label);

        tagSYMBOL *alias = (tagSYMBOL *)label->field_2c;
        alias->flags_47 |= 0x81;
        alias->labelKind = 0x53;
        alias->field_c = sym->field_c;
        alias->name = pstrdup(namestring2(alias, 0), 4);
        alias->field_18 = sym->field_18;
        sym = alias;
    }
    return sym;
}
