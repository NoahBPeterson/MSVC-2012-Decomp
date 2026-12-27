#include "context.h"
struct tagDAGNODE;
class Tuple;

struct tagDAGEDGE {
    tagDAGEDGE *field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
    tagDAGNODE *field_c;
    int field_10;
    unsigned short field_14;
};

struct tagDAGNODE {
    int field_0;
    int field_4;
    tagDAGEDGE *successors;
    tagDAGEDGE *predecessors;
    tagDAGNODE *field_10;
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;
    int field_20;
    unsigned short count_a;
    unsigned short field_26;
    unsigned short count_b;
    unsigned short field_2a;
    int heuristic;
    int priority;
    unsigned position;
};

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
    if (tlsContext.beforeRegalloc || !node || !node->field_10 || tlsContext.tls_1140c->field_8 < 0)
        return;

    while (node && (!node->atom || node->position > cycle))
        node = node->field_10;
    if (!node)
        return;

    int port = SchmdDagIssuePort(node);
    if (port == 0x30)
        return;

    tagDAGNODE *pair = 0;
    for (tagDAGNODE *other = node->field_10; other; other = other->field_10) {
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
        for (tagDAGEDGE *edge = node->predecessors; edge; edge = edge->field_0) {
            tagDAGNODE *other = edge->field_c;
            if (other->count_a == 1 && !edge->field_14 && other->atom &&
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
