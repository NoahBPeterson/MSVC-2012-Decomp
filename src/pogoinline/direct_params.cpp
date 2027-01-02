// build: ltcg /Ob1
// Finds the parameters that a function hands on unchanged to the functions it calls.
#include "partial_inline.h"
#include "accessors.h"

int MscNumFormalParameters(tagSYMBOL *);
tagSYM *SSGetBESym(tagSYMBOL *);
int InlParamBasedSrc(Tuple *, Tuple *, tagSYM **, int *);
int PogoInlineGetSymParamNumber(Tuple *, tagSYM *, tagSYM *);
void PogoInlineSetParamMapping(tagCALLGRAPHNODE *, unsigned long, unsigned long, unsigned long, unsigned long);
void PogoInlineMarkDataAddrParam(tagCALLGRAPHNODE *, unsigned long, unsigned long);

enum { KIND_REGISTER = 1, KIND_VARIABLE = 2, KIND_DATAADDR = 3 };
CHECKED_READ(definition)
CHECKED_READ(kind)

static __forceinline bool IsRegisterOrVariable(Tuple *t)
{
    int found = 1 << Read_kind(t) & (1 << KIND_REGISTER | 1 << KIND_VARIABLE);
    __assume(found <= 6);
    return found != 0;
}
static __forceinline Tuple *Definition(Tuple *t) { return Read_definition(t->sym); }

// @ 0x10211df0 forced prio _node$1 first; reg _node$1 ebx; frame align pad; reg s318 eax
void PogoInlineTryDirectSubstParams(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->sym->node;
    if (!node->profile->callees)
        return;
    int params;
    Tuple *entry;
    tagSYM *result;
    if (node->profile->first) {
        params = MscNumFormalParameters(func->sym);
        entry = Tuple::FindNext(func->blocks->first->first, KIND_ENTRY);
        result = func->result ? SSGetBESym(func->result) : 0;
    }
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR) || t->kind != KIND_CALL)
            continue;
        tagPROBEINFO *info = t->probe;
        if (!info || info->callSiteId < 1 || info->callSiteId >= node->profile->callees)
            continue;
        tagSYMBOL *symbol = node->profile->symbols[info->callSiteId - 1];
        if (!symbol || !Bit(symbol->bits, 15))
            continue;
        tagCALLGRAPHNODE *callee = symbol->node;
        // field_fc_16, read as a byte: c2 would test it together with the other bit.
        if (!callee || (((unsigned char *)&callee->flags)[2] & 1) || !(callee->flags & 0x2000))
            continue;
        int number = 0;
        for (Tuple *arg = t->src->next; arg; arg = arg->next) {
            if (!IsRegisterOrVariable(arg) || !arg->sym->definition)
                continue;
            if (Definition(arg)->opcode != OP_ASSIGN && Definition(arg)->opcode != OP_CONVERT)
                continue;
            if (Read_kind(Definition(arg)->src) == KIND_DATAADDR)
                PogoInlineMarkDataAddrParam(node, info->callSiteId - 1, number);
            else if (node->profile->first && IsRegisterOrVariable(Definition(arg)->src)) {
                tagSYM *source;
                int offset;
                if (InlParamBasedSrc(Definition(arg)->src, Definition(arg), &source, &offset) && ((SymbolOwner *)source->owner)->isParameter)
                    PogoInlineSetParamMapping(node, info->callSiteId - 1, params, number,
                                              PogoInlineGetSymParamNumber(entry, source, result));
            }
            number++;
        }
    }
}
