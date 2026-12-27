// How a function uses the four stack slots its caller leaves for the register parameters (mdmisc.obj).
#include "context.h"
struct tagSYM {
    unsigned char field_0[9];
    unsigned char field_9;          // 0x09: bit 1: its address is taken
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned char field_8[0x24 - 8];
    tagSYM *sym;                    // 0x24
    unsigned char field_28[4];
    Tuple *params;                  // 0x2c

    static Tuple *FindNext(Tuple *t, unsigned char kind);
};

struct FuncSymbol {
    unsigned char field_0[0x20];
    unsigned char field_20;         // 0x20: bit 6: a variable number of arguments
};

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
};

struct FlowGraph {
    tagBLOCK *entry;                // 0x00
};

struct tagFUNC {
    FuncSymbol *symbol;             // 0x00
    unsigned char field_4[4];
    FlowGraph *flowGraph;           // 0x08
    unsigned char field_c[0x5c - 0xc];
    unsigned char field_5c;         // 0x5c
    unsigned char field_5d[0x8c - 0x5d];
    int paramCount;                 // 0x8c: -1: not known
    int dummyParams;                // 0x90: slots without a parameter that can hold something else
    int field_94;                   // 0x94
    unsigned char field_98[4];
    unsigned char shadowFree;       // 0x9c
    unsigned char field_9d[0xe4 - 0x9d];
    unsigned flags;                 // 0xe4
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
    if (func->symbol->field_20 & 0x40) {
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
        addressTaken = addressTaken || (p->sym->field_9 & 2);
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
                       !(func->flags & 0x800) && !(func->field_5c & 1) && !tlsContext.tls_116b8 && !(func->flags & 1);
}
