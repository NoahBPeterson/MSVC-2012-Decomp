// Reuse one PAS per value number for all blocks at the loop's level.
#include "context.h"
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char pad_e[0x1a];
    unsigned pas;
    char pad_2c[4];
    Tuple *src;
    Tuple *dst;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *begin;
    Tuple *end;
    char pad_24[0x9a];
    unsigned short level;
};
struct tagLOOP {
    char pad_0[0x14];
    tagBLOCK *first;
    tagBLOCK *last;
};
char *__fastcall getmem(unsigned, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
unsigned __fastcall ItfGetValueNum(unsigned);
unsigned __fastcall ItfNewValuePas(unsigned);
void __fastcall ItfUpdatePasIndex(Tuple *, unsigned);

// @ 0x101722e0 forced 0,19,20,21,1,2,3,4,5,6,7,8,9,10,16,17,18,11,15,12,13,14,22; reg _operand$1 ebx
void __fastcall InterfInfoFixupProcessLoop(tagLOOP *loop)
{
    short level = -1;
    CContext *state = &tlsContext;
    __assume(state != 0);
    unsigned bytes = (state->lastValue + 1) * sizeof(unsigned);
    unsigned *cache = (unsigned *)getmem(8, bytes);
    memset(cache, 0, bytes);
    for (tagBLOCK *b = loop->first; b != loop->last->next; b = b->next) {
        if (level == -1)
            level = b->level;
        if (b->level != (unsigned short)level)
            continue;
        for (Tuple *t = b->begin->next; t != b->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            Tuple *operand = t->src;
            int pass = 0;
            while (operand || (!pass++ && (operand = t->dst))) {
                if (operand->kind == 6) {
                    unsigned value = ItfGetValueNum(operand->pas);
                    if (value) {
                        if (cache[value]) {
                            ItfUpdatePasIndex(operand, cache[value]);
                        } else {
                            unsigned pas = ItfNewValuePas(operand->pas);
                            ItfUpdatePasIndex(operand, pas);
                            cache[value] = pas;
                        }
                    }
                }
                operand = operand->next;
            }
        }
    }
}
