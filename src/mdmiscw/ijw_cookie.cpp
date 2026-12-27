// build: ltcg /Ob1
#include "managed.h"
#include "context.h"
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
typedef void (*Insert)(Tuple *, Tuple *);
class Tuple {
public:
    char field_0[0x34];
    Tuple *dst;
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpInstrNoSrc(unsigned long, TupleType, Insert, Tuple *);
    static Tuple *MakePhysRegTmpReg(unsigned long, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
extern TupleType g_103fa140, g_103fa144;
tagSYMBOL *funcnewlabel(tagFUNC *);
void WvmChangeNativeToManagedThunkSegment(tagSYMBOL *);
tagSYM *SymMakeTmpReg(TupleType);
struct RegisterEntry { char data[100]; };

// As in tuple/builder_symbols.cpp, the linked helper specializes register 353.
__declspec(noinline) Tuple *Tuple::MakePhysRegTmpReg(unsigned long, TupleType type)
{
    tagSYM *reg = (tagSYM *)&((RegisterEntry *&)tlsContext.registers)[353];
    return MakeReg(0x4fb, type, SymMakeTmpReg(type), reg);
}

// @ 0x1014d1f0 forced 0,2,3,1; reg func#2 ecx; reg t193 eax; speed off
__declspec(noinline) Tuple *WvmGenIJWCookie(tagFUNC *func, Tuple *where, int)
{
    if (!func->symbol->cookie)
        return where;
    Tuple *resume = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *load = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *branch = Tuple::MakeBranch(0x103, 0, resume, 0, 0, Tuple::InsertAfter, where);
    Tuple *instr = Tuple::MakeTmpInstrNoSrc(0x2a7, g_103fa140, Tuple::InsertAfter, branch);
    Tuple *reg = Tuple::MakePhysRegTmpReg(353, g_103fa144);
    Tuple::ReplaceDst(instr, instr->dst, reg);
    Tuple::InsertAfter(instr, load);
    Tuple *cookie = Tuple::MakeUserVar(func->symbol->cookie);
    branch = Tuple::MakeBranch(0x103, 0, cookie, 0, 0, Tuple::InsertAfter, load);
    Tuple::InsertAfter(branch, resume);
    return resume;
}

// @ 0x1014d160 forced frame align pad; reg t169 edx
void WvmMdMakeUnmanagedThunk(tagFUNC *func, Tuple *where)
{
    Tuple *after = WvmGenIJWCookie(func, where, 0);
    Tuple *target = Tuple::MakeUserVar(func->symbol->target);
    Tuple::MakeBranch(0x103, 0, target, 0, 0, Tuple::InsertAfter, after);
    WvmChangeNativeToManagedThunkSegment(func->symbol);
    func->symbol->typeFlags |= 0x40000;
    tlsContext.managed = 0;
    tlsContext.tls_12400 = 0;
}
