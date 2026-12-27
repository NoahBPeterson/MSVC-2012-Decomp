// Restricting a compare operand to the 32-bit signed-integer form.
#include "tuple.h"
#include "sym.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern const TupleType g_103e7fc0, g_103e7fcc, g_103e7fd0;
extern TupleType g_103e7fc4;

// The symbol bytes the unroller's simple-variable test reads.
struct SymLeafFlags {
    char pad[8];
    unsigned char kind;     // +8
    unsigned char fl5;      // +9
    unsigned char fl6;      // +a
};

static __forceinline bool IsSi32(const TupleType &type)
{
    return TupleType::EquivType(g_103e7fc0, type) || TupleType::EquivType(g_103e7fcc, type) ||
           TupleType::EquivType(*(TupleType *)&g_103e7fc4.bits, type) || TupleType::EquivType(g_103e7fd0, type);
}

// Whether the unroller can treat a leaf as a plain variable (lur.c: LurDeriveFinalSimpleLeaf): a register, or a symbol
// that is a temporary, an automatic or a parameter. The kind is read in both halves, as in the original.
static __forceinline int SimpleVarLeaf(Tuple *t, int noCodeGen)
{
    if (noCodeGen) {
        unsigned char kind = t->kind;
        return kind == 1 || (kind == 2 && (((unsigned char *)t->sym)[0x44] & 4));
    }
    unsigned char kind = t->kind;
    if (kind == 1)
        return 1;
    if (kind != 2)
        return 0;
    tagSYM *sym = t->sym;
    if (*(void **)((char *)sym->field_c + 0x10) != 0)
        return 0;
    SymLeafFlags *flags = (SymLeafFlags *)sym;
    if (flags->kind == 4 || flags->kind == 5 || flags->kind == 3 || flags->kind == 6)
        return !(flags->fl5 & 2) || !(flags->fl6 & 0x80);
    return 0;
}

// The kind again, after a leaf turned out not to be simple.
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }

// @ 0x100cd530 forced 0,5,6,7,8,12,17,37,42,43,44,45,49,52,53,54,55,57,79,56,58,63,64,65,66,70,73,74,75,76,77~,9,10,11,15,16~,46,47,48,51~,18,19,24,25,26,27,31,36,78,13,14,50,28,29,30,34,35~,67,72~/1,2,3,4,20,21,22,23,32,33,38,39,40,41,59,60,61,62,68,69,71; reg _noCodeGen$1 esi; prio _noCodeGen$1 first; reg t845 ebx; prio t845 first; reg _a$1 eax; reg _b$1#1 esi; reg _b$1#2 edi; reg _b$1#3 edi; reg _kind$1#4 dl; reg _kind$1#1 cl; reg _sym$1#2 edi; reg _sym$1#1 ecx; reg _sym$1#3 edx; reg _kind$1#3 cl; slot _a$1 -4; slot _b$1 -8; reg t835 edi; reg _sym$1#4 ecx
int LurTmpRestrictToSi32(Tuple *cmp)
{
    int noCodeGen = NoCodeGenPass.value;
    Tuple *a = cmp->src;
    Tuple *b = a->next;

    // The original asks for a->prev for both leaves here.
    if (((SimpleVarLeaf(a, noCodeGen) || KindOf(a) == 2) && a->prev) || ((SimpleVarLeaf(b, noCodeGen) || KindOf(b) == 2) && a->prev)) {
        if ((SimpleVarLeaf(a, noCodeGen) || KindOf(a) == 2) && a->prev && IsSi32(b->type))
            return 1;
        if ((SimpleVarLeaf(b, noCodeGen) || KindOf(b) == 2) && b->prev && IsSi32(a->type))
            return 1;
    }
    return 0;
}
