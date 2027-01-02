// A definition can already be a load of the candidate, or its next real
// instruction can store that candidate within the specified region.
#include "ncollifetime.h"
#include "tuple.h"

struct tagNCOLREGION;
struct tagNCOLTUPRGN;
int MscIsTupCopy(Tuple *, int);
tagNCOLTUPRGN *NColTupInRegion(tagNCOLREGION *, unsigned);

// @ 0x100c65e0 forced 0,16,17,1,2,3,4,8,9,10,11,12,13,14,15,7,5,6; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; shrinkwrap off
int NColDefIsAlreadyStored(Tuple *def, tagNCOLLIFETIME *life, tagNCOLREGION *region, unsigned pos)
{
    Tuple *candidate = life->memory;
    if (!candidate)
        return 0;
    if (MscIsTupCopy(def, 0) && def->dst->kind == KIND_REG) {
        Tuple *src = def->src;
        if ((src->kind == 6 || src->kind == 2) && !def->dst->next &&
            !Tuple::CmpLeafs(src, candidate))
            return 1;
    }
    do {
        def = def->next;
        ++pos;
    } while (def->opcode == 0x577);
    if (MscIsTupCopy(def, 0) && def->src->kind == KIND_REG) {
        Tuple *dst = def->dst;
        if ((dst->kind == 2 || dst->kind == 6) && NColTupInRegion(region, pos) &&
            !Tuple::CmpLeafs(dst, candidate))
            return 1;
    }
    return 0;
}
