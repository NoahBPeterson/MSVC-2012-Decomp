// interf.obj: give every operand of a loop with the same value number the same PAS value.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_8[];                // the thread's state; the counter of the values made is at 0xec94 in it

char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *memset(void *dst, int value, unsigned size);
unsigned __fastcall ItfGetValueNum(unsigned pas);
void __fastcall ItfUpdatePasIndex(Tuple *t, unsigned pas);
unsigned ItfNewValuePas(unsigned pas);

// A block of the loop as this function sees it.
struct LoopBlock {
    LoopBlock *next;                                    // 0x00
    char pad_4[0x18];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0xbe - 0x24];
    unsigned short field_be;                            // 0xbe
};

struct tagLOOP {
    char pad_0[0x14];
    LoopBlock *header;                                  // 0x14
    LoopBlock *end;                                     // 0x18
};

// @ 0x101722e0 open 91% regalloc: original keeps the block number in ebx and the block in edi, and never copies the loop pointer to a register (only [ebp-0x10]); this build swaps ebx/edi and copies it. The operand-loop body is also placed after the loop in the original (profile block order)
void __fastcall InterfInfoFixupProcessLoop(tagLOOP *loop)
{
    LoopBlock *blk;
    short key = -1;                                     // the first block's number; the others must have the same
    char *state = tls_8;
    __assume(state != 0);                               // keeps the state pointer apart (docs/codegen.md, "Thread-local state")
    unsigned size = *(unsigned *)(state + 0xec94) * 4 + 4;
    unsigned *table = (unsigned *)getmem(8, size);
    memset(table, 0, size);
    for (blk = loop->header; blk != loop->end->next; blk = blk->next) {
        if (key == -1)
            key = blk->field_be;
        if (blk->field_be != (unsigned short)key)
            continue;
        for (Tuple *t = blk->first->next; t != blk->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *opnd = t->src;
            int pass = 0;
            for (;;) {
                if (!opnd) {
                    if (pass++)
                        break;
                    opnd = t->dst;
                    if (!opnd)
                        break;
                }
                if (opnd->kind == 6) {
                    unsigned num = ItfGetValueNum(opnd->field_28);
                    if (num) {
                        if (table[num])
                            ItfUpdatePasIndex(opnd, table[num]);
                        else {
                            unsigned pas = ItfNewValuePas(opnd->field_28);
                            ItfUpdatePasIndex(opnd, pas);
                            table[num] = pas;
                        }
                    }
                }
                opnd = opnd->next;
            }
        }
    }
}
