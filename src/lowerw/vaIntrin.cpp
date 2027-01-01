// Naming the symbol used for a vararg intrinsic call.
#include "fleet/lowerw_s007.h"
#include "fesymbol.h"

enum tagSSR_TYPE { SSR_FOUR = 4 };
enum tagMEMPOOL { MEMPOOL_FOUR = 4 };

tagSYMBOL *__fastcall newsym(tagSSR_TYPE, tagMEMPOOL);
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *, unsigned long);
char *__fastcall pstrdup(const char *, tagMEMPOOL);
void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *);

// @ 0x101f39c0 exact
tagSYMBOL *__fastcall WvmLoVaIntrinConvertName(tagSYMBOL *s)
{
    tagSYMBOL *n = newsym(SSR_FOUR, MEMPOOL_FOUR);
    n->flags_34 = 4;
    SSSetKey(n, newkey());
    char *name = pstrdup((const char *)s->name, MEMPOOL_FOUR);
    n->name = name;
    n->flags_20 = s->flags_20;
    n->flags_3b = (n->flags_3b & 0xfffffe87) | 0x4087;
    *(unsigned *)((char *)n->data_54 + 0xc) = s->field_51;
    *(unsigned *)((char *)n->data_54 + 0x10) = s->field_4d;
    s->flags_36 |= 2;
    SsrTryAddEntryPredefinedInfo(n);
    return n;
}
