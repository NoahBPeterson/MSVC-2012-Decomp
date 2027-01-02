#include "dagnode.h"
#include "context.h"
struct tagDAGNODE;
class Tuple;

struct PairingHeuristics {
    short field_0[4];
    short field_8;
};

int SchmdDagIssuePort(tagDAGNODE *node);
int SchAtomCanBePaired(tagDAGNODE *a, tagDAGNODE *b);
unsigned SchHeurVal(unsigned, int);

// @ 0x10226160 exact
void __fastcall SchAtomPairing(tagDAGNODE *node, unsigned int cycle)
{
    if (tlsContext.beforeRegalloc || !node || !node->nextReady || tlsContext.tls_1140c->field_8 < 0)
        return;

    while (node && (!node->atom || node->position > cycle))
        node = node->nextReady;
    if (!node)
        return;

    int port = SchmdDagIssuePort(node);
    if (port == 0x30)
        return;

    tagDAGNODE *pair = 0;
    for (tagDAGNODE *other = node->nextReady; other; other = other->nextReady) {
        if (!other->atom || other->position > cycle || !SchAtomCanBePaired(node, other))
            continue;

        int otherPort = SchmdDagIssuePort(other);
        if (port == 0x40) {
            if (otherPort == 0x10) {
                pair = other;
                break;
            }
            if (otherPort == 0x20) {
                if (!pair || SchmdDagIssuePort(pair) == 0x40)
                    pair = other;
                continue;
            }
        } else if (port == 0x10) {
            if (otherPort == 0x20) {
                pair = other;
                break;
            }
        } else if (otherPort == 0x10) {
            pair = other;
            break;
        }
        if (!pair && otherPort == 0x40)
            pair = other;
    }

    if (!pair) {
        for (tagDAGEDGE *edge = node->successors; edge; edge = edge->nextSucc) {
            tagDAGNODE *other = edge->to;
            if (other->predCount == 1 && !edge->latency && other->atom &&
                other->position <= cycle && SchAtomCanBePaired(node, other)) {
                pair = other;
                break;
            }
        }
    }
    if (pair) {
        node->priority = node->heuristic + SchHeurVal(1, tlsContext.tls_1140c->field_8);
        pair->priority = pair->heuristic + SchHeurVal(1, tlsContext.tls_1140c->field_8);
    }
}
