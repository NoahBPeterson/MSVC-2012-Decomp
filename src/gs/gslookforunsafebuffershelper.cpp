// Notes that a function has a buffer that an overrun could start from.
#include "context.h"
struct tagFUNC;
struct tagSYM;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x28];
    unsigned number;                // 0x28
    int field_2c[2];
    unsigned char storage;          // 0x34
    char field_35[10];
    unsigned char field_3f_0 : 1;
    unsigned char category : 3;     // 0x3f
};
#pragma pack(pop)
struct SYMMAPNODE { SYMMAPNODE *next; tagSYMBOL *symbol; tagSYM *sym; };
int GSBufferCandidate(tagFUNC *func, tagSYMBOL *symbol);
// The variable of the back end for a symbol.
static __forceinline tagSYM *BESymOf(tagSYMBOL *symbol)
{
    SYMMAPNODE *node = ((SYMMAPNODE **)tlsContext.symbolMap)[symbol->number & 0x3ff];
    while (node && node->symbol != symbol)
        node = node->next;
    return node ? node->sym : 0;
}
// @ 0x1005f060 forced 0,1,6,12,2,4,5,7,8,10,11,3,9~
void GSLookForUnsafeBuffersHelper(void *func, tagSYMBOL *symbol)
{
    if (tlsContext.hasBuffer)
        return;
    if (!BESymOf(symbol) || symbol->storage != 1)
        return;
    if ((symbol->category == 1 || symbol->category == 3) && GSBufferCandidate((tagFUNC *)func, symbol))
        tlsContext.hasBuffer = 1;
}
