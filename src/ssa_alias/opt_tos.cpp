// SsaOptTos (ssa_alias.obj): the thread's renames of `n` to look a leaf up in. Most leaves share the table at
// +0x11460 of the thread's block; a register leaf, and a constant leaf whose symbol stands for a value that is
// not renamed (its base has no renames and it is of class 3 to 6 with the flags for it), have the one at +0x11464,
// and so has a leaf that is an instruction or of kind 5 after those tests; without the code generation pass the
// constant leaf is told by bit 2 at +0x44 of its symbol.
#include "tuple.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct tagOPTRENAME;

struct Base {
    char pad_0[0x10];
    int field_10;
};

struct tagSYM {
    char field_0[8];
    unsigned char field_8;                         // 0x08: the symbol's class
    unsigned char field_9;                         // 0x09: bit 1
    unsigned char field_a;                         // 0x0a: bit 0x80
    char pad_b;
    Base *field_c;                                 // 0x0c
    char pad_10[0x44 - 0x10];
    unsigned char field_44;                        // 0x44: bit 2
};

// Does a constant leaf's symbol stand for a value that is not renamed?
static __forceinline bool notRenamed(tagSYM *sym)
{
    if (sym->field_c->field_10 != 0)
        return false;
    unsigned char cls = sym->field_8;
    return (cls == 5 || cls == 3 || cls == 4 || cls == 6) &&
           (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

// One return of the second table for both passes, reached through `special`: with a return inside each branch, the
// cold one keeps a block of its own that only jumps to the other, and the cold test comes out `je` where the original
// has `jne`. The class is read after the test of +0x10: read first, it is loaded before that test.
// @ 0x1005e7c0 forced 0,5,6,7,14,15,16,19,8,12,13,18,9,10,11/1,2,3,4,17
tagOPTRENAME *SsaOptTos(int n, Tuple *t)
{
    unsigned char kind = t->kind;
    bool special;
    if (NoCodeGenPass)
        special = kind == 1 || (kind == 2 && (((tagSYM *)t->sym)->field_44 & 4));
    else
        special = kind == 1 || (kind == 2 && notRenamed((tagSYM *)t->sym));
    if (special)
        return tlsContext.killsBySymbol[n];
    if ((t->flags & TUPLE_IS_INSTR) || kind == 5)
        return tlsContext.tls_11468[n];
    return tlsContext.stacks[n];
}
