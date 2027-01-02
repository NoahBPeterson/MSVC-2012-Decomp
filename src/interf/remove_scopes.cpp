// build: ltcg
// Takes the scope markers out of a function. A local whose storage other locals share is marked as changed where its
// scope begins (interf.obj).
#include "func.h"
#include "fesymbol.h"
#include "block.h"
#include "accessors.h"
#include "context.h"
#include "symbol.h"

struct tagBV;
class Tuple;

struct ScopeLocal {
    ScopeLocal *next;               // 0x00
    tagSYMBOL *symbol;              // 0x04
};

struct FuncCode {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

// The map from the front end's symbols to ours.
struct SymMapEntry {
    SymMapEntry *next;              // 0x00
    tagSYMBOL *symbol;              // 0x04
    tagSYM *sym;                    // 0x08
};

tagSYM *SSGetBESym(tagSYMBOL *symbol);
unsigned SSGetPASIndex(tagSYMBOL *symbol);
int StkIsScopeSensitiveLocal(tagSYM *sym);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

extern const unsigned long SymExtractOpcode[];

static __forceinline tagSYM *Lookup(tagSYMBOL *symbol)
{
    SymMapEntry **map = ((SymMapEntry **)tlsContext.symbolMap);
    __assume(map != 0);
    SymMapEntry *entry = map[symbol->key & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    return entry ? entry->sym : 0;
}

// The bodies of src/tuple/search.cpp: the caller relies on Prev keeping ecx and Next keeping edx.
__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & 1)
            return t;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

// @ 0x100cc6d0 forced 0,1,41,42,2,4,39,40,5,6,7,8,9,10,12,13,15,16,17,19,20,22,35,36,37,38,3,11,18,23,24,25,33,34,26,27,28,29,30,31,32,14,21; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; cse L15#4 off; cse L15#6 off; cse L15#7 off; reg symbol ebx; spill end#2; reg __tls_index#2 ecx; reg __tls_array#1 ecx; reg __tls_array#2 edx; reg t536 edx
void ItfRemoveScopes(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->first->next, *next; t != end; t = next) {
        next = t->next;
        if (t->kind != 0x16)
            continue;
        ((unsigned &)tlsContext.line) = t->line;
        if (t->line)
            ((unsigned &)tlsContext.sourceLine) = t->line + func->line_u;
        if (t->opcode == 0x598) {
            if (t->prev->opcode != 0x592 && !tlsContext.managed) {
                for (ScopeLocal *local = (ScopeLocal *)t->locals; local; local = local->next) {
                    tagSYMBOL *symbol = local->symbol;
                    if (Lookup(symbol) && StkIsScopeSensitiveLocal(Lookup(symbol))
                        && SbvTestBit(tlsContext.tls_ebfc, SSGetPASIndex(symbol))) {
                        tagSYM *sym = SSGetBESym(local->symbol);
                        Tuple *except = Tuple::MakeExcept(0x577, sym->type);
                        except->exceptFlags |= 1;
                        Tuple *before = Tuple::FindPrevInstr(t);
                        Tuple *after = Tuple::FindNextInstr(t);
                        if (after && after->kind == 0x11 && before && before->opcode == 0x53d) {
                            // Not between a comparison and the branch on it.
                            Tuple *at = after->next;
                            while (at && !(at->flags & 1))
                                at = at->next;
                            if (at)
                                Tuple::InsertBefore(at, except);
                        } else {
                            Tuple::InsertAfter(t, except);
                        }
                        Tuple::AppendDst(except, Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym));
                        func->flags_e4 |= 0x80000000;
                    }
                }
            }
            Tuple::Remove(t, 0);
        } else if (t->opcode == 0x599) {
            Tuple::Remove(t, 0);
        }
    }
    tlsContext.line = 0;
}
