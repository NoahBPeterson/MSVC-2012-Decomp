// code.obj, misc.obj and mod.obj helpers (batch 152).
#include "fesymbol.h"
#include "tuple.h"
#include "context.h"
#include "symbol.h"

struct tagMOD;

// A symbol record. The gaps are fields these functions do not read; several
// fields are not naturally aligned, so the whole record is packed.
#pragma pack(push, 1)
#pragma pack(pop)

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> STls;

// Thread-local state, by offset in the thread's block: the physical register
// table at 0x113f4, and the module being compiled at 0x850.
#pragma pack(push, 1)
#pragma pack(pop)
// Displacement size (0, 1 or 4) -> ModRM mod bits.
extern const int g_1001b2dc[5];
// The opcode of the symbol operand kind: SymExtractOpcode[kind].
extern const unsigned long SymExtractOpcode[];

tagSYM *__fastcall get_local_base_reg(Tuple *, long *);
// Tuple::SetManagedInfoFromTuple, not declared in tuple.h.

// @ 0x100c3c80 forced 0,2,3,4,8,22,9,16,20,21,1,7,5,6,10,11,12,15,19,17,18/13,14
int __fastcall get_mod(Tuple *, Tuple *op, int *mod)
{
    tagSYM *base = op->opcode == 0x4fc ? op->sym : op->indirectSym;
    if (!base) {
        int disp = op->field_38;
        if (disp || op->src->reg->symbol_c->number == 0xe || op->src->reg->symbol_c->number == 6)
            *mod = (char)disp == disp ? 1 : 4;
        else
            *mod = 0;
    } else if (op->opcode == 0x4fc || op->opcode == 0x500) {
        long disp;
        base = get_local_base_reg(op, &disp);
        // A base register whose r/m field is 6 needs a disp8 even with a
        // zero displacement: registers 6 and 14 are RSI and R14.
        if (disp || base == (tagSYM *)(((char *&)tlsContext.registers) + 0x258) || base == (tagSYM *)(((char *&)tlsContext.registers) + 0x578))
            *mod = (char)disp == disp ? 1 : 4;
        else
            *mod = 0;
    } else {
        tagSYM *sym = base->symbol_c->field_4_sym;
        if (sym && (sym->number & 0x1000) && (tagSYM *)sym->symbol_c == (tagSYM *)STls.value)
            *mod = 1;
        else
            *mod = 4;
    }
    return g_1001b2dc[*mod];
}

// The size of an access whose field holds log2(size) + 1.
static __forceinline __int64 SizeOfLog(unsigned char log)
{
    return 1i64 << (unsigned char)(log - 1);
}

static __forceinline long OffsetOf(tagSYM *s)
{
    __assume(s != 0);
    return s->offset;
}

static __forceinline unsigned AlignField(tagSYM *type)
{
    unsigned bits = type->field_42 >> 1 & 0xf;
    __assume(bits < 16);
    return bits;
}

// @ 0x10193410 forced 0,16,22,23,1,2,4,6,7,8,9,10,11,12,14,17,18,19,3,5,13/15,20,21; frame align on; spill _where$1; prio _result$2 last; reg t494 bl
Tuple *__fastcall MscNewLeafForLVO(Tuple *where, Tuple *t, tagSYM *sym, tagSYM *opSym, int flag)
{
    Tuple *result = 0;
    if (t->kind == 2 && t->sym->symbol_c == sym) {
        if (flag == 0)
            return t;
        result = Tuple::MakeSym(SymExtractOpcode[opSym->kind], opSym->type, opSym);
        if (OffsetOf(t->sym) != 0)
            result = Tuple::MakeTmpBinary(0x52c, result->type, result,
                Tuple::MakeIntConst(result->type, OffsetOf(t->sym)),
                Tuple::InsertBefore, where)->dst;
        unsigned char x = t->sym->alignmentLog2Plus1;
        unsigned char cc = x;
        tagSYM *type = t->sym->symbol_c->field_4_sym;
        if (type) {
            unsigned char n = AlignField(type) + 1;
            if (SizeOfLog(n) < 0x10 && SizeOfLog(x) >= 0x10)
                cc = n;
        }
        result = Tuple::MakeIndir(0x4fe, t->type, 0, 0, result, 0, 0, cc);
        Tuple::SetManagedInfoFromTuple(result, t);
        if (t->operandFlags & 0x80)
            result = Tuple::MakeTmpUnary(0x510, result->type, result, Tuple::InsertBefore, where)->dst;
    } else if (t->kind == 3 && t->sym->symbol_c == sym) {
        if (flag == 0)
            return t;
        result = Tuple::MakeSym(SymExtractOpcode[opSym->kind], t->type, opSym);
        if (OffsetOf(t->sym) != 0)
            result = Tuple::MakeTmpBinary(0x52c, t->type, result,
                Tuple::MakeIntConst(t->type, OffsetOf(t->sym)),
                Tuple::InsertBefore, where)->dst;
    }
    return result;
}

// The table of symbols replaced by SSR symbols, by key.
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[512]; };
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;

tagSYMBOL *add_import(tagSYMBOL *);
tagSYMBOL *ModReplaceL2Ssr(tagSYMBOL *, tagSYMBOL *, int);
void __fastcall MscSwapSsrToBeAllocatedSegs(tagSYMBOL *, tagSYMBOL *);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *, unsigned);
void ModDeleteSsrInNameSymtab(tagSYMBOL *);
void ModAddSsrInNameSymtab(tagSYMBOL *, unsigned long);
void ModReplaceSsrInNameSymtab(tagSYMBOL *, tagSYMBOL *);
unsigned long ModHashName(const char *);
