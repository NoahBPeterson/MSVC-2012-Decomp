// The ready list: nodes whose dependencies are all resolved, kept ordered by priority.
#include "dagnode.h"
#include "context.h"

// Take a node off the ready list, stitching its neighbours together.
// Reading the links in their branches lets c2 keep the node in esi and use
// ecx to stitch the neighbours together without register overrides.
// @ 0x100e5e40 forced 0,1,3,4,6,5,2
void SchRemoveFromReadyList(tagDAGNODE *node)
{
    --tlsContext.readyCount;
    if (tlsContext.readyHead == node)
        tlsContext.readyHead = node->nextReady;
    else
        node->prevReady->nextReady = node->nextReady;
    if (tlsContext.readyTail == node)
        tlsContext.readyTail = node->prevReady;
    else
        node->nextReady->prevReady = node->prevReady;
    node->nextReady = 0;
    node->prevReady = 0;
}

// Insert a node by descending priority; equal priorities are ordered by the 16-bit field at 0x3a.
// @ 0x100e5ea0 forced 0,1,2,3,4,6,7,8,10,11,12,13,5~,9
void SchAddToReadyList(tagDAGNODE *node)
{
    ++tlsContext.readyCount;
    tagDAGNODE *cur = tlsContext.readyHead;
    if (!cur) {
        tlsContext.readyTail = node;
        tlsContext.readyHead = node;
        node->nextReady = 0;
        node->prevReady = 0;
        return;
    }
    unsigned prio = node->priority;
    tagDAGNODE *ins = 0;
    do {
        if (prio > cur->priority) { ins = cur; break; }
        if (prio == cur->priority) {
            if ((unsigned short)node->id < (unsigned short)cur->id) { ins = cur; break; }
        }
        cur = cur->nextReady;
    } while (cur);
    if (!ins) {
        tlsContext.readyTail->nextReady = node;
        node->prevReady = tlsContext.readyTail;
        tlsContext.readyTail = node;
        node->nextReady = 0;
        return;
    }
    node->nextReady = ins;
    node->prevReady = ins->prevReady;
    if (ins->prevReady)
        ins->prevReady->nextReady = node;
    else
        tlsContext.readyHead = node;
    ins->prevReady = node;
}
