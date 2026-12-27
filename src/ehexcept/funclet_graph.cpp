#include "tuple.h"
#include "context.h"
struct tagSYMTAB;
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
    int field_8, field_c, field_10;
    int blockSize, arcSize;
    int field_1c, field_20;
    char field_24[0x10];
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xc];
    tagSYMTAB *symbols;
    char field_1c[0xc8];
    unsigned flags;
    char field_e8[0x24];
};
char *getmem(unsigned, unsigned);
tagBLOCK *FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);

// @ 0x100457c0 exact
tagFUNC *EhMakeFunclet(tagSYMBOL *symbol, tagSYMTAB *symbols)
{
    tagFUNC *func = (tagFUNC *)getmem(0, sizeof(*func));
    func->flags |= 0xa0000;
    func->symbol = symbol;
    func->symbols = symbols;
    Tuple *first = Tuple::MakeBlock();
    Tuple *last = Tuple::MakeBlock();
    Tuple::InsertListAfter(first, last, 0);
    tlsContext.blockCount = 0;
    tlsContext.arcCount = 0;
    tagFLOWGRAPH *graph = (tagFLOWGRAPH *)getmem(0, sizeof(*graph));
    graph->first = 0;
    graph->last = 0;
    graph->field_8 = 0;
    graph->field_c = 0;
    graph->field_10 = 0;
    graph->field_1c = 0;
    graph->field_20 = 0;
    graph->blockSize = 0xe0;
    graph->arcSize = 0x38;
    func->graph = graph;
    FgInsertBlock(func, 0, first, last);
    return func;
}

void init_ehinfo();
void reinit_ehinfo();
void preprocess_EH(tagFUNC *, int);

// @ 0x100c4ff0 forced 0,1,3,5,7,2,4/6; frame align pad
void precanon_CxxEH(tagFUNC *func, int isFunclet, int reuse)
{
    if (isFunclet) {
        if (!(tlsContext.func->flags & 0x14000000)) {
            init_ehinfo();
            preprocess_EH(tlsContext.func, 0);
        }
        if (reuse)
            ((int &)tlsContext.tls_db18) = ((int &)tlsContext.ehFlagInits);
        reinit_ehinfo();
        preprocess_EH(func, !reuse);
    } else {
        tlsContext.tls_db28 = 0;
        init_ehinfo();
        preprocess_EH(func, 0);
    }
}
