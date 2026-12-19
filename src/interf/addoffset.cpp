// Adding a managed-object field-offset record.
#include "internal.h"
char *getmem(unsigned pool, unsigned size);

extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_ebec;

struct ManagedOffset {
    ManagedOffset *next;
    long field_4;
    long field_8;
    long field_c;
};

// @ 0x101cca50 exact
void ItfManagedAddObjectFieldOffset(int a, int b)
{
    int offset = -1;
    bool found = false;
    for (ManagedOffset *p = (ManagedOffset *)tls_ebec; p; p = p->next) {
        if (p->field_8 == a) {
            if (offset == -1)
                offset = p->field_c;
            if (p->field_4 == b) {
                found = true;
                break;
            }
        }
    }
    if (found)
        return;
    if (offset == -1)
        offset = 0;
    else
        offset += 8;
    ManagedOffset *node = (ManagedOffset *)getmem(8, 0x10);
    node->next = (ManagedOffset *)tls_ebec;
    node->field_4 = b;
    node->field_8 = a;
    node->field_c = offset;
    tls_ebec = node;
}
