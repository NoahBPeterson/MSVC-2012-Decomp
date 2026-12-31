// Gives the copy of a switch a copy of its value probe.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct VALUECASE { VALUECASE *next; VALUECASE *prev; __int64 low; __int64 high; Tuple *target; char field_1c[0x2c]; };
struct VALUETABLE { int field_0; unsigned short count; };
struct tagPOGOVALUEPROBE { tagPOGOVALUEPROBE *next; Tuple *label; char field_8[0xc]; VALUECASE *cases; char field_18[8]; VALUETABLE *table; int field_24; int field_28; };
char *getmem(unsigned, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma function(memcpy)
void PogoAppendValueProbe(tagPOGOVALUEPROBE *);
#define max(a, b) ((a) > (b) ? (a) : (b))
// @ 0x1021d4f0 forced 0,2,1,3,4,5,6,7,8,9,10,11,12,13
void PogoValCopySwitch(Tuple *from, Tuple *to)
{
    tagPOGOVALUEPROBE *probe = tlsContext.tls_107f0;
    while (probe->label != from->prev)
        probe = probe->next;
    tagPOGOVALUEPROBE *copy = (tagPOGOVALUEPROBE *)getmem(0, sizeof(tagPOGOVALUEPROBE));
    copy->label = to->prev;
    copy->field_28 = 1;
    copy->field_24 = probe->field_24;
    if (tlsContext.profileMode == 1) {
        VALUETABLE *table = probe->table;
        int size = to->type.Size();
        size = size < 4 ? 4 : size;
        unsigned bytes = table->count * size + 8;
        copy->table = (VALUETABLE *)getmem(0, bytes);
        memcpy(copy->table, table, bytes);
    }
    VALUECASE *last = 0;
    for (VALUECASE *item = probe->cases; item; item = item->next) {
        VALUECASE *added = (VALUECASE *)getmem(0, sizeof(VALUECASE));
        added->target = Tuple::GetCopiedLabel(item->target, from, to);
        added->low = item->low;
        added->high = item->high;
        if (last)
            last->next = added;
        else
            copy->cases = added;
        added->prev = last;
        last = added;
    }
    if (last)
        last->next = 0;
    PogoAppendValueProbe(copy);
}
