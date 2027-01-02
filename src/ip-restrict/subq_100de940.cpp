// Turning an "address of symbol" source operand into a plain symbol source.
#include "fesymbol.h"
#include "symbol.h"
enum TyBaseType { TY_UINT = 2 };
enum TyFEAlign { TY_ALIGN_NONE };

#pragma pack(push, 1)
// What a symbol of storage class 4 points to.
struct SymbolInfo {
    char field_0[0x40];
    unsigned char bit0 : 1;        // 0x40
    unsigned char : 7;
};
#pragma pack(pop)

enum tagSSR_TYPE { SSR_0, SSR_1 };
enum tagMEMPOOL { POOL_0 };

tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);

// Copies the size and the base type only.
static __forceinline void AssignType(TupleType &to, const TupleType &from) { to.sizeBits = from.sizeBits; to.baseBits = from.baseBits; }

static __forceinline int InfoBit(tagSYM *sym) { SymbolInfo *info = (SymbolInfo *)sym->symbol; unsigned bit = info->bit0; __assume(sym != 0); return bit; }

namespace InterProceduralRestrictAnalysis {
void ChangeAddrSrcToSymSrc(Tuple *t);
}

// @ 0x100de940 forced frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
void InterProceduralRestrictAnalysis::ChangeAddrSrcToSymSrc(Tuple *t)
{
    Tuple *next;
    for (Tuple *src = t->src; src; src = next) {
        next = src->next;
        if (src->kind != 3)
            continue;
        tagSYM *sym = src->sym;
        if (sym && sym->parent == sym && sym->parent->symbol && sym->storage == 4 && !InfoBit(sym)) {
            tagSYMBOL *address = sym->addressSymbol;
            if (!address) {
                for (tagSYM *part = sym->parent; part; part = part->nextPart)
                    part->fl6_7 = 1;
                address = newsym(SSR_1, POOL_0);
                sym->addressSymbol = address;
                SSSetKey(address, newkey());
                address->size = 8;
                address->field_3b_0 = 3;
                address->field_3f_1_3 = 1;
            }
            tagSYM *var = SymMakeUserVar(address);
            var->pointee = sym;
            AssignType(var->type, TupleType(TY_UINT, (unsigned short)var->size, TY_ALIGN_NONE));
            var->field_b_5 = 1;
            Tuple::ReplaceSrc(t, src, Tuple::MakeSym(0x4fc, var->type, var));
        }
    }
}
