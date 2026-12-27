// Removing relocated labels that are no longer used.
#include "tuple.h"
#include "context.h"

int __fastcall FgCantCoalesceLabel(Tuple *);
unsigned char __fastcall FgCanRemoveLabel(Tuple *);

struct LabelList {
    LabelList *next;
    Tuple *label;
};

// @ 0x10178a60 forced 0,5,1,2,3,4~; frame align pad
void __fastcall FgRemoveDeadRelocatedLabels()
{
    while (tlsContext.tls_dc5c) {
        Tuple *label = tlsContext.tls_dc5c->label;
        LabelList *next = tlsContext.tls_dc5c->next;
        if (!FgCantCoalesceLabel(label) && FgCanRemoveLabel(label))
            Tuple::RemoveLabel(label);
        tlsContext.tls_dc5c = next;
    }
}
