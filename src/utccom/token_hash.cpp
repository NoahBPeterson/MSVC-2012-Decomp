// The objects behind the tokens of the metadata.
#include "access.h"

struct OBJTKHASH {
    unsigned __int64 token;
    void *object;
    OBJTKHASH *next;
};
extern AccessControlled<OBJTKHASH *, ValidateNoWorkerAccess> g_103fa408[41];
char *getmem(unsigned, unsigned);

// @ 0x100f7d30 exact
void TkHashAdd(unsigned __int64 token, void *object)
{
    unsigned bucket = (unsigned)((token >> 2) % 41);
    OBJTKHASH *entry = (OBJTKHASH *)getmem(4, sizeof(OBJTKHASH));
    entry->next = g_103fa408[bucket].value;
    g_103fa408[bucket].value = entry;
    entry->token = token;
    entry->object = object;
}
