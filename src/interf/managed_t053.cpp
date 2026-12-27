// Managed-object field layout helpers.
#include "internal.h"
#include "context.h"

struct tagMOD;
struct tagCILMETASCOPE;
int ItfManagedParseObjectField(Tuple *t, int *a, int *b, tagMOD **c);
int IMetaIsSafeLayout(tagCILMETASCOPE *cls, unsigned long field);
void ItfManagedAddObjectFieldOffset(int field, int offset);
struct ManagedOffset;

struct ManagedOffset {
    ManagedOffset *next;
    int field_4;
    int field_8;
    int field_c;
};

// @ 0x101ccb30 exact
void ItfManagedStoreObjectFieldOffset(Tuple *t)
{
    int slots[4];                       // unused, offset, tagMOD*, field; the array keeps all four slots
    if (!ItfManagedParseObjectField(t, &slots[3], &slots[1], (tagMOD **)&slots[2]))
        return;
    if (!IMetaIsSafeLayout((tagCILMETASCOPE *)((char *)slots[2] + 0x2f4), (unsigned long)slots[3]))
        return;
    ItfManagedAddObjectFieldOffset(slots[3], slots[1]);
}

// @ 0x101ccad0 exact
long ItfManagedGetObjectFieldOffset(Tuple *t)
{
    int clsbase, field;
    tagMOD *mod;
    if (!ItfManagedParseObjectField(t, &clsbase, &field, &mod))
        return -1;
    ManagedOffset *list = tlsContext.tls_ebec;
    if (!list)
        return -1;
    for (ManagedOffset *p = list; p; p = p->next) {
        if (p->field_8 == clsbase && p->field_4 == field)
            return p->field_c;
    }
    return -1;
}
