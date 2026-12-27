// Move symbols named by alias pragmas to the shared PAS record.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_0[9];
    unsigned char flags;
};
struct AliasNode {
    AliasNode *next;
    tagSYMBOL *sym;
};
struct PasIndexEntry {
    PasIndexEntry *next;
    tagSYM *sym;
};
struct PasRecord {
    char field_0[0x38];
    PasIndexEntry *symbols;
};
struct FuncRec {
    char pad_0[0x1c];
    Tuple *first;
};
struct FuncSlots { FuncRec *rec; };
struct tagFUNC { char pad_0[8]; FuncSlots *field_8; };

tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
char *__fastcall getmem(unsigned pool, unsigned bytes);

// @ 0x101a0610 forced 0,1,2,13,14,15,3,4,5,6,7,9,10,12,11~,8; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg next esi; reg t249 edx
void __fastcall MergeAliasedSyms(tagFUNC *func)
{
    Tuple *next;
    for (Tuple *t = func->field_8->rec->first; t; t = next) {
        next = t->next;
        if (t->kind != 0x16)
            continue;
        if (t->opcode == 0x598) {
            for (AliasNode *n = (AliasNode *)t->field_28; n; n = n->next) {
                if (SSGetBESym(n->sym) && (SSGetBESym(n->sym)->flags & 2)) {
                    PasIndexEntry *p = (PasIndexEntry *)getmem(0, sizeof(PasIndexEntry));
                    p->sym = SSGetBESym(n->sym);
                    p->next = ((PasRecord *)tlsContext.scopeSyms)->symbols;
                    ((PasRecord *)tlsContext.scopeSyms)->symbols = p;
                }
            }
        } else if (t->opcode != 0x599) {
            continue;
        }
        Tuple::Remove(t, 0);
    }
}
