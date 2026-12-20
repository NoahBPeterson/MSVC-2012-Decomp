// Lowering of floating-point negation to an SSE xor with a sign-mask constant (misc.obj).
#include "tuple.h"

class rwlock;
extern rwlock *global_symtab_lock;
typedef rwlock *rwlock_ptr;

struct tagSYM {
    char pad_00[0x0b];
    unsigned char flags_b;                          // 0x0b
};

class InitSSEConstantNegDoubleMask {};
class InitSSEConstantNegFloatMask {};
template <class T, rwlock_ptr &Lock, class Init> class SingletonPtr {
public:
    operator T();
    volatile T value;
};
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask> MscSSENegDoubleMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask> MscSSENegFloatMask;

tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
void __fastcall ItfAddPasForTmpVar(tagSYM *sym);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x1014ea10 open 98% frame: the original places the float-mask branch after the ret (profile block order) and has a 12-byte frame (sub esp,0xc) where ours has 8 (push ecx x2); instructions otherwise identical
Tuple *__fastcall MscSSEFloatNeg(Tuple *t)
{
    TupleType type = t->type;
    unsigned short size = type.bits & 0xfff;
    tagSYM *mask;
    unsigned long op;
    if (size == 8) {
        mask = SymMakeUserVar(MscSSENegDoubleMask);
        op = 0x2b6;
    } else {
        mask = SymMakeUserVar(MscSSENegFloatMask);
        op = 0x2b7;
    }
    ItfAddPasForTmpVar(mask);
    mask->flags_b |= 0x10;
    Tuple *leaf = Tuple::MakeSym(0x4fd, type, SymMakeEquiv(mask, type, size, 0));
    Tuple::InsertAfterLeaf(t, t->src, leaf);
    t->opcode = MapOpcode(op);
    return t;
}
