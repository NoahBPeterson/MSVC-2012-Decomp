// The dynamic part of the list scheduler's priorities: raise the ready instructions that can be decoded together in
// this cycle, or that must be issued on their own.
#include "tuple.h"      // Tuple
#include "symtab.h"     // tls_850; tagGLOBALSTATE

struct tagDAGNODE;

struct tagDAGEDGE {
    tagDAGEDGE *nextSucc;           // 0: next edge from the same producer
    tagDAGEDGE *nextPred;           // 4: next edge to the same consumer
    tagDAGNODE *from;               // 8: the producer
    tagDAGNODE *to;                 // 0xc: the consumer
    unsigned mode;
    unsigned short latency;         // 0x14: cycles between the two
};

struct tagDAGNODE {
    tagDAGNODE *next, *prev;
    tagDAGEDGE *preds;              // 8: incoming edges from producers
    tagDAGEDGE *succs;              // 0xc: outgoing edges to consumers
    tagDAGNODE *nextReady;          // 0x10: next on the ready list
    tagDAGNODE *prevReady;
    int field_18;
    Tuple *atom;                    // 0x1c
    int field_20;
    unsigned short predCount;       // 0x24: dependences not yet satisfied
    unsigned short succCount;
    unsigned short breakablePreds;  // 0x28: those of them that can be broken
    unsigned short field_2a;
    int heuristic;                  // 0x2c: the static priority
    int priority;                   // 0x30
    unsigned position;              // 0x34: the earliest cycle
};

struct PairingHeuristics {
    short field_0[4];
    short field_8;                  // weight of an instruction that has a partner this cycle
};

struct FuncUnit {
    short field_0;
    short field_2;
    int field_4;
    int avail;                      // 8: cycles until the unit is free
};

// The target's side of the scheduler, one thread-local record.
struct SchedTarget {
    FuncUnit units[5];
    short issueWidth;               // 0x3c
    short field_3e;
    short unitCount;                // 0x40
};

extern __declspec(thread) PairingHeuristics *tls_1140c;
extern __declspec(thread) int tls_11450;        // scheduling before register allocation
extern __declspec(thread) SchedTarget tls_11c00;
extern __declspec(thread) short tls_11cb0;
extern __declspec(thread) short tls_11cb2;

void SchAtomPairing(tagDAGNODE *node, unsigned cycle);
int SchmdTupRequiresSeparaterResource(Tuple *atom);
int SchmdDagDecoder(tagDAGNODE *node);
unsigned SchHeurVal(unsigned value, int shift);

// SchHeurVal, as the original has it inlined where both partners get the pairing weight.
static __forceinline unsigned HeurVal(unsigned value, int shift)
{
    return shift >= 0 ? value << shift : value >> -shift;
}

// Find the instruction to decode together with `node`: the first other one on the ready list, or else the first that
// only waits for `node`, and without delay.
static __forceinline bool FindPartner(tagDAGNODE *node, tagDAGNODE *ready, unsigned cycle, tagDAGNODE *&partner)
{
    for (partner = ready; partner; partner = partner->nextReady) {
        if (partner->atom && partner->position <= cycle && node != partner)
            return true;
    }
    for (tagDAGEDGE *edge = node->succs; edge; edge = edge->nextSucc) {
        partner = edge->to;
        if (partner->predCount == 1 && edge->latency == 0 && partner->position <= cycle)
            return true;
    }
    return false;
}

// @ 0x100e5be0 forced 0,2,3,53,4,5,6,22,23,24,25,27,28,29,30,39,40,44,45,47,48,50,42,52,31,32,37,33,36,38,51,34,35,43,41,26,46,49/1,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21
void __fastcall SchmdComputeDynamicPriority(tagDAGNODE *ready, unsigned cycle)
{
    if (tls_850->flags_398 & 0x40) {
        SchAtomPairing(ready, cycle);
        return;
    }
    if (!ready || !ready->nextReady)
        return;
    if (!tls_11450 && tls_1140c->field_8 < 0)
        return;

    if (tls_11450) {
        if (tls_11cb0 + tls_11cb2 >= 8 && ready->priority != 0) {
            for (tagDAGNODE *node = ready; node; node = node->nextReady) {
                if (node->atom) {
                    node->priority = 0;
                    node->position = cycle;
                }
            }
            for (int i = 0; i < tls_11c00.unitCount; ++i)
                tls_11c00.units[i].avail = 0;
        } else if (ready->priority == 0 && tls_11cb0 + 2 < 8) {
            for (tagDAGNODE *node = ready; node; node = node->nextReady) {
                if (node->atom)
                    node->priority = node->heuristic;
            }
        }
        return;
    }

    for (tagDAGNODE *node = ready; node; node = node->nextReady) {
        if (!node->atom)
            continue;
        int heuristic = node->heuristic;
        node->priority = heuristic;
        if (node->position > cycle)
            continue;
        if (SchmdTupRequiresSeparaterResource(node->atom)) {
            node->priority = node->heuristic + SchHeurVal(1, 30);
            continue;
        }

        tagDAGNODE *other;
        if (!FindPartner(node, ready, cycle, other))
            continue;               // Both need the complex decoder, or neither does.
        int decoder = SchmdDagDecoder(node);
        int otherDecoder = SchmdDagDecoder(other);
        if ((decoder != 3 && otherDecoder != 3) || (decoder == 3 && otherDecoder == 3)) {
            node->priority = heuristic + HeurVal(1, tls_1140c->field_8);
            other->priority = other->heuristic + HeurVal(1, tls_1140c->field_8);
        }
    }
}
