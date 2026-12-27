// Records a data RVA in the sorted list of RVAs the method refers to, once.
#include "access.h"

struct RVAMapStruct;
struct RvaNode;
struct RvaLink {
    RvaNode *next;
};
struct RvaNode : RvaLink {
    unsigned long rva;
    RVAMapStruct *map;
    int field_c;
    int token;
};
struct RvaList : RvaLink {
    RvaNode *tail;
};
struct RVAMapElem;
extern AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa174;      // the list; its last element follows
static __forceinline RvaList &TokenRvas() { return (RvaList &)g_103fa174; }
char *getmem(unsigned, unsigned);
RVAMapStruct *MSILGetRvaMapElem(unsigned long);
// @ 0x101f9f20 forced frame align pad; copyprop L11#1 off
void MSILAddRVA(unsigned long rva, int token)
{
    RvaLink *prev = TokenRvas().tail;
    if (!prev || rva < TokenRvas().tail->rva) {
        prev = &TokenRvas();
        if (TokenRvas().next) {
            RvaNode *n = TokenRvas().next;
            do {
                if (rva <= n->rva)
                    break;
                prev = n;
                n = prev->next;
            } while (n);
        }
    }
    if (prev->next && rva == prev->next->rva)
        return;
    RvaNode *node = (RvaNode *)getmem(0, sizeof(RvaNode));
    node->rva = rva;
    node->map = MSILGetRvaMapElem(rva);
    node->token = token;
    node->next = prev->next;
    prev->next = node;
    if (!node->next)
        TokenRvas().tail = node;
}
