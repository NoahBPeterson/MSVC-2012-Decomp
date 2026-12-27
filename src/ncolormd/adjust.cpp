// Moving one much used value of the several-block list ahead, so that it gets its register before the one-block values.
#include "tuple.h"
#include "context.h"

struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;       // 0x0
    tagSYM *sym;                 // 0x4
    char field_8[0x40];
    int priority;                // 0x48
};
struct FuncState {
    char field_0[0xe4];
    unsigned char field_e4;
};

// lists: the six lists of NColPrioritizeCandidates; 2 holds integers and pointers that live in one block, 3 those that
// live in several. The best value of list 3 goes to the front of list 2 when its priority is more than 16 times the best
// one there. Nothing moves when the function has no loop.
// @ 0x10185150 forced 0,19,1,2,6,3,5,4,7,8,9,10,12,13,14,15,16,18,11,17; cse L18 off; reg lists#1 eax; reg beforeFound#1 eax; reg beforeFound#3 eax; order 0 11 < 10
void __fastcall NColMdAdjustPriority(tagNCOLLIFETIME **lists, unsigned maxDepth)
{
    int best = 1;
    tagNCOLLIFETIME *life = lists[2];
    tagNCOLLIFETIME *beforeFound = 0;
    tagNCOLLIFETIME *found = 0;
    if (!maxDepth || (((FuncState *)tlsContext.func)->field_e4 & 0x80))
        return;
    for (; life; life = life->next)
        if (life->priority > best)
            best = life->priority;
    best <<= 4;
    life = lists[3];
    if (!life)
        return;
    tagNCOLLIFETIME *before = 0;
    do {
        if (!(((unsigned char *)life->sym)[9] & 2) && life->priority > best) {
            best = life->priority;
            found = life;
            beforeFound = before;
        }
        before = life;
        life = life->next;
    } while (life);
    if (found) {
        if (beforeFound)
            beforeFound->next = found->next;
        else
            lists[3] = found->next;
        found->next = lists[2];
        lists[2] = found;
    }
}
