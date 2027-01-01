// Check whether a loop is a good candidate: look for an edge and for a tagged opcode in its header chain.
struct tagLOOP;
struct tagFUNC;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;

#include "loop.h"

tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *a, tagGRAPHNODE *b);

struct Node {
    char pad_0[8];
    unsigned field_8;                       // 8
    unsigned char opcode;                   // 0xc
    unsigned char flag_d;                   // 0xd
    char pad_e[0xa];
    Node *next;                             // 0x18
    char pad_1c[0x20];
    unsigned field_3c;                      // 0x3c
};
struct Inner10 {
    char pad_0[0x1c];
    Node *field_1c;                         // 0x1c
};

// @ 0x101061d0 forced 0,1,3,7,8,4,5,6,9,10,19,2,11,12,18/13,14,15,16,17; reg _node$1 ecx
void __fastcall GoptCheckLoop(tagLOOP *loop, tagFUNC *func)
{
    (void)func;
    int flags = loop->flags_int;
    if (flags & 1)
        return;
    if (!GrFindEdge((tagGRAPHNODE *)loop->field_18, (tagGRAPHNODE *)loop->field_14))
        loop->flags_int = flags | 1;
    Node *node = ((Inner10 *)loop->field_10)->field_1c;
    while (node) {
        unsigned char op = node->opcode;
        if (op == 0x1a)
            return;
        if (node->flag_d & 1) {
            if (op == 0x11 && node->field_3c == 0) {
                unsigned v = node->field_8;
                if (v != 0x54d) {
                    if (v <= 0x5bb)
                        loop->flags_int |= 1;
                    else if (v >= 0x71d || v == 0x627 || v == 0x63f || v == 0x6ae || v == 0x6af)
                        loop->flags_int |= 1;
                }
            }
            return;
        }
        node = node->next;
    }
}
