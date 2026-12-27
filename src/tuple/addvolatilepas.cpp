#include "context.h"
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    unsigned type;
    char field_14[4];
    Tuple *prev;
    unsigned operandFlags;   // 0x1c
    char field_20[4];
    struct tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static void AddVolatilePAS(Tuple *t, int everywhere, Tuple *(__fastcall *make)(Tuple *, unsigned));
};

// Add the volatile pseudo-statement in front of t: everywhere asks for the general one (4).
// @ 0x101a2530 forced 0,2,3,1
void __fastcall Tuple::AddVolatilePAS(Tuple *t, int everywhere, Tuple *(__fastcall *make)(Tuple *, unsigned))
{
    unsigned pas = everywhere ? 4 : tlsContext.volatileSet;
    Tuple *tmp = make(t, pas);
    tmp->operandFlags |= 0x100;
}
