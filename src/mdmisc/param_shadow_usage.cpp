// How a function uses the four stack slots its caller leaves for the register parameters (mdmisc.obj).
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"


struct FuncSymbol {
    unsigned char field_0[0x20];
    unsigned char field_20;         // 0x20: bit 6: a variable number of arguments
};




int MdmUsesParamHomeLocations(tagFUNC *func);
void MdmAddDummyParams(tagFUNC *func, Tuple *entry, Tuple *lastParam);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// @ 0x1008f910 forced 0,2,8,3,4,5,7,9,10,11,12,13,15,27,28,29,31,32,33,34,36,37,38,16,17,20,21,22,23,25,6,18,19,24,35,26,14,1/30
void MdmInitParamShadowUsage(tagFUNC *func)
{
    func->dummyParams = 0;
    func->field_94 = 0;
    if (func->entry_tuple->field_20 & 0x40) {
        func->paramCount = -1;
        return;
    }
    Tuple *entry = Tuple::FindNext(func->flowGraph->entry->first, 0x17);
    int count = 0;
    Tuple *last = 0;
    int addressTaken = 0;
    for (Tuple *p = entry->params; p; p = p->next) {
        count++;
        last = p;
        addressTaken = addressTaken || (p->sym->flags & 2);
    }
    func->paramCount = count;
    if (tlsContext.tls_116b8)
        return;
    if (!addressTaken && !MdmUsesParamHomeLocations(func)) {
        if (!(func->flags & 1))
            func->dummyParams = MAX(4 - count, 0);
    } else {
        func->field_94 = MAX(0, MIN(0, 4 - count));
        if (!tlsContext.tls_116b8 && !(func->flags & 1))
            func->dummyParams = MAX(4 - func->field_94 - count, 0);
        else
            func->dummyParams = 0;
    }
    if (func->dummyParams)
        MdmAddDummyParams(func, entry, last);
    func->shadowFree = (!func->field_94 || func->paramCount + func->field_94 + func->dummyParams <= 4) &&
                       !(func->flags & 0x800) && !(func->flags_5c & 1) && !tlsContext.tls_116b8 && !(func->flags & 1);
}
