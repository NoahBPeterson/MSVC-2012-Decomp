// Marks the parameters that are not restrict, then processes the definitions and uses of every instruction of a function.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagCALLGRAPHNODE;
struct tagMOD {
    int field_0;
    int field_4;
    char field_8[0x10];
    int field_18;
    int field_1c;
    char field_20[0x368];
    unsigned char field_388;
};
#pragma pack(push, 1)
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagGRAPHBLOCK {
    char field_0[0x1c];
    Tuple *marker;
};
enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };
struct ReturnList {
    ReturnList *next;
    Tuple *ret;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
void WpaBUEnterFunc(tagFUNC *func, WPA_PHASE phase);
int WpaIsRestrictByDesignParam(tagFUNC *func, tagSYM *sym);
int WpaCodeGenParamIsRestrict(tagFUNC *func, tagSYMBOL *symbol);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned value);
void WpaBUProcessDefinitions(Tuple *t, WPA_PHASE phase, int);
void WpaBUProcessUses(tagFUNC *func, Tuple *t, WPA_PHASE phase, int);
void WpaBUTryMakeFuncRestrict(tagFUNC *func);
char *getmem(unsigned pool, unsigned size);

// @ 0x1010daf0 forced 0,1,2,3,4,5,6,7,14,8,9~,15,13,17,16/10,11,12
void WpaBottomUpLocalProcessFunc(tagFUNC *func)
{
    ReturnList *returns = 0;
    WpaBUEnterFunc(func, WPAP_BOTTOMUP);
    for (Tuple *param = (Tuple *)Tuple::FindNext(func->graph->first->marker, 0x17)->indirectSym; param; param = param->next) {
        tagSYM *sym = param->sym;
        if (!WpaIsRestrictByDesignParam(func, sym)) {
            tagSYMBOL *symbol = (tagSYMBOL *)sym->owner->field_4;
            if (!WpaCodeGenParamIsRestrict(func, symbol) && symbol->storage == 1)
                SSSetIsWpaNoRestrict(symbol, 1);
        }
    }
    for (Tuple *t = func->graph->first->marker;; t = t->next) {
        if (!t)
            break;
        if (t->flags & 1) {
            WpaBUProcessDefinitions(t, WPAP_BOTTOMUP, 0);
            WpaBUProcessUses(func, t, WPAP_BOTTOMUP, 0);
            if (!Ltcg.value && t->kind == 0xf && t->src) {
                ReturnList *entry = (ReturnList *)getmem(0x13, sizeof(ReturnList));
                entry->next = returns;
                entry->ret = t;
                returns = entry;
            }
        }
    }
    if (!Ltcg.value)
        WpaBUTryMakeFuncRestrict(func);
}
