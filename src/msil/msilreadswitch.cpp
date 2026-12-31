// Reads the targets of a switch into a list of integer constant tuples.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagCILMETASCOPE;
Tuple *MSILReadI4(tagCILMETASCOPE *, unsigned char **, unsigned *);
// @ 0x102004d0 exact
Tuple *MSILReadSwitch(tagCILMETASCOPE *scope, unsigned char **pp, unsigned *counter)
{
    unsigned count = *(unsigned *)*pp;
    CContext *state = &tlsContext;
    __assume(state != 0);
    *counter -= 4;
    *pp += 4;
    Tuple *head = 0;
    if (!state->noConsts) {
        Tuple *tail = 0;
        while (count) {
            count--;
            Tuple *t = MSILReadI4(scope, pp, counter);
            if (tail)
                tail->next = t;
            else
                head = t;
            tail = t;
        }
        return head;
    }
    *counter -= count * 4;
    *pp += count * 4;
    return 0;
}
