#include "fesymbol.h"
#include "context.h"
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct tagMOD {
    char field_0[0x24];
    tagSYMLIST *initializers;
};
tagSYMBOL *SsrAddInitializerSeg(tagSYMBOL *);
tagSYMBOL *SsrInitGetFirstSymbolic(tagSYMBOL *);
template<class T> T *MscListNew(int, T **);
template<class T> T *MscListGetTail(T *);

// @ 0x100f4820 forced 0,1,2,3,4,5,7,14,15,16,6,8,9,10,11,12,13; shrinkwrap off
void SsrAddInitializerSyms(tagSYMBOL *sym)
{
    if (sym->module != tlsContext.module || sym->kind != 1 || !(sym->flags & 0x400000))
        return;
    if (!(sym->flags & 0x20))
        SsrAddInitializerSeg(sym->segment);
    tagSYMLIST *node = MscListNew(31, &tlsContext.freeSymLists);
    node->symbol = sym;
    if (!tlsContext.module->initializers) {
        tlsContext.module->initializers = node;
        return;
    }
    tagSYMLIST *tail;
    if (SsrInitGetFirstSymbolic(sym)->initFlags & 1) {
        tagSYMLIST **link = &tlsContext.module->initializers;
        while (*link) {
            tail = *link;
            if (!(SsrInitGetFirstSymbolic(tail->symbol)->initFlags & 1)) {
                node->next = tail;
                *link = node;
                return;
            }
            link = &(*link)->next;
        }
    } else
        tail = MscListGetTail(tlsContext.module->initializers);
    node->next = tail->next;
    tail->next = node;
}
