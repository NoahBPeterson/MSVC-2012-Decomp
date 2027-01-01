#include "module.h"
#include "type_records.h"
#include "context.h"
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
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
        stream = ModGetILMap(&owner->debugIL, owner->files, owner->objects, 4);
        start = stream->cursor_u8;
    }
    if (hasPchRecords) {
        pchStream = ModGetPchData(owner);
        pchStart = pchStream->cursor_u8;
    }
}
}
