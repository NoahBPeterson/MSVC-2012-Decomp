// Recording one scatter/gather copy in the DDS list.
#include "pool.h"
#include "context.h"

struct tagSYM {
    char field_0[0x38];
    void *dds;                                      // 0x38
};

struct tagNCOLDDSSYM {
    tagSYM *first;                                  // 0x0
    tagSYM *second;                                 // 0x4
    tagSYM *third;                                  // 0x8
    tagNCOLDDSSYM *next;                                  // 0xc
};

// @ 0x1017ae70 exact
void NColDdsConsider(tagSYM *sym, tagSYM *second, tagSYM *third)
{
    tagNCOLDDSSYM *node = (tagNCOLDDSSYM *)getmem(8, sizeof(tagNCOLDDSSYM));
    node->first = sym;
    node->second = second;
    node->third = third;
    node->next = tlsContext.groups;
    tlsContext.groups = node;
    sym->dds = node;
}
