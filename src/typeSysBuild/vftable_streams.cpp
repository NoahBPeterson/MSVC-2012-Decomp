#include "type_records.h"
#include "context.h"
struct tagILMAP { unsigned char *cursor; };
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *files;
    tagOBJMAPLIST *objects;
    char field_25c[0x30];
    tagILMAP map;
};
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
tagILMAP *ModGetPchData(tagMOD *);

namespace TypeSystem {
// @ 0x10135d30 forced 0,1,2,4/3; frame align pad
void ILTRP::StartReadingVftableRecords()
{
    tlsContext.module = owner;
    stream = 0;
    pchStream = 0;
    if (hasRecords) {
        stream = ModGetILMap(&owner->map, owner->files, owner->objects, 4);
        start = stream->cursor;
    }
    if (hasPchRecords) {
        pchStream = ModGetPchData(owner);
        pchStart = pchStream->cursor;
    }
}
}
