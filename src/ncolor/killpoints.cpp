// Where each physical register is killed in a lifetime.
#include "fleet/ncolor_internal_s003.h"
#include "context.h"

extern "C" void *__cdecl memset(void *, int, size_t);

struct KillNode {
    KillNode *next;                                 // 0x0
    int block;                                      // 0x4
};

struct tagNCOLLIFETIME {
    char pad[0x14];
    KillNode *kills;                                // 0x14
};

struct tagNCOLMINLIVE {
    int first;                                      // 0x0
    int last;                                       // 0x4
    int pad[2];                                     // total 0x10
};

// @ 0x100ca260 forced 0,4,1,2,3,5; reg node edx
void NColSetKillPoints(tagNCOLLIFETIME *life, unsigned start, unsigned end)
{
    memset(&tlsContext.tls_f68c[start], 0, (end - start + 1) * sizeof(tagNCOLMINLIVE));
    for (KillNode *node = life->kills; node; node = node->next) {
        int position = node->block;
        unsigned block = tlsContext.blockOf[position];
        if (!tlsContext.tls_f68c[block].first)
            tlsContext.tls_f68c[block].first = position;
        tlsContext.tls_f68c[block].last = position;
    }
}
