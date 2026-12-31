// Puts probes on the value and on every target of a switch.
#include "tuple.h"
#include "context.h"
struct tagPROBEINFO { int field_0; int kind; int id; char field_c[0xc]; struct tagPOGOVALUEPROBE *owner; };
enum _pogo_probe_type { PROBE_NONE };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct VALUECASE { VALUECASE *next; VALUECASE *prev; __int64 low; __int64 high; Tuple *target; char field_1c[0x2c]; };
struct tagPOGOVALUEPROBE { tagPOGOVALUEPROBE *next; Tuple *label; Tuple *probe; int valueId; int id; VALUECASE *cases; VALUECASE *probedCases; VALUECASE *cases2; int field_20; int field_24; int isSwitch; };
char *getmem(unsigned, unsigned);
int PogoAllocValueIDs(int);
int PogoAllocIDs(int);
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
// @ 0x1021c980 exact
void PogoSwMarkSwitch(Tuple *t)
{
    Tuple *start;
    tlsContext.line = 0;
    tagPOGOVALUEPROBE *probe;
    for (probe = tlsContext.tls_107f0; probe; probe = probe->next)
        if (probe->isSwitch) {
            start = probe->label->next;
            if (start == t)
                break;
        }
    probe->valueId = PogoAllocValueIDs(1);
    probe->id = PogoAllocIDs(4);
    if (tlsContext.profileMode == 1) {
        VALUECASE *last = 0;
        for (VALUECASE *item = probe->cases; item; item = item->next) {
            Tuple *first = item->target->next;
            if (first->kind != 0x14 || first->opcode != 0x58f || first->probeInfo->kind != 5) {
                first = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool((_pogo_probe_type)5, 0));
                first->probeInfo->id = probe->valueId;
                first->probeInfo->owner = probe;
                Tuple::InsertAfter(item->target, first);
            }
            VALUECASE *added = (VALUECASE *)getmem(0, sizeof(VALUECASE));
            added->target = first;
            added->low = item->low;
            added->high = item->high;
            if (last)
                last->next = added;
            else
                probe->probedCases = added;
            last = added;
        }
        if (last)
            last->next = 0;
    }
    probe->cases2 = probe->probedCases;
    Tuple *value = start->src;
    Tuple *mark = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool((_pogo_probe_type)9, 0));
    mark->probeInfo->id = probe->valueId;
    mark->type = probe->label->type;
    if (tlsContext.profileMode == 1)
        Tuple::AppendSrc(mark, value);
    probe->probe = mark;
    Tuple *at = probe->label;
    if (at->prev->opcode == 0x514)
        at = at->prev;
    Tuple::InsertBefore(at, mark);
}
