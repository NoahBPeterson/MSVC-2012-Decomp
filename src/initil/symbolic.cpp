// build: /Oi
#include <string.h>
#include "context.h"
struct tagFUNC;
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long key;
    char field_2c[8];
    unsigned char kind;
};
enum INIT_TYPE { INIT_NONE = 0 };
#pragma pack(push, 1)
struct initil {
    INIT_TYPE type;
    initil *next;
    union { initil *freeNext; unsigned long key; };
    long offset;
    char field_10;
    char field_11[13];
};
#pragma pack(pop)
tagSYMBOL *SsrPromote(tagSYMBOL *, tagFUNC *);
char *getmem(unsigned, unsigned);

// @ 0x10115a30 forced 0,2,4,5,1/3; reg symbol esi; reg record edx; reg __tls_index edi; frame align pad
initil **InitCreateSymbolicSubrec(initil **slot, tagSYMBOL *symbol, long offset, char field, INIT_TYPE type)
{
    if (symbol->kind == 3)
        symbol = SsrPromote(symbol, tlsContext.func);
    initil *record = tlsContext.freeInits;
    if (record) {
        tlsContext.freeInits = record->freeNext;
        memset(record, 0, sizeof(initil));
    } else {
        record = (initil *)getmem(31, sizeof(initil));
    }
    record->type = type;
    record->offset = offset;
    record->field_10 = field;
    record->key = symbol->key;
    *slot = record;
    return &record->next;
}
