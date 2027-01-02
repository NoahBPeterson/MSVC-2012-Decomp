// build: ltcg
// Checks where a returned reference comes from, and lets it live on the stack (lowerw.obj).
#include "module.h"
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "accessors.h"
#include "context.h"
#include "tuple.h"
#include "symbol.h"

struct tagSYM;

struct tagCORSIG {
    int length;
    unsigned char data[1];
};
struct tagCILMETASCOPE;
struct tagOOHASH;
struct _finally_info;
struct _eh_try_info;
struct tagOONODE {
    char field_0[0x34];
    unsigned char flags;
};

#pragma pack(push, 1)
#pragma pack(pop)

CHECKED_READ(clauses)
CHECKED_READ(line)

struct tagARC {
    tagARC *next;
    int field_4, field_8;
    tagBLOCK *target;
};



enum STATETYPE { ST_NONE = 0, ST_BYREF = 1, ST_BAD = 2 };

extern TupleType g_103f99c4;

char *getmem(unsigned pool, unsigned size);
unsigned short *__NMSG_TEXT(unsigned);
unsigned long IMetaGetFieldTypeDefToken(tagCILMETASCOPE *, unsigned long);
tagOONODE *ooFindType(tagOOHASH *, unsigned);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
Tuple *SehGetScopeGotoLabel(Tuple *, Tuple *, int, void (*)(Tuple *));
void TCFpushCatch(tagEXCEPTINFO *);
void TCFpushFinally(_finally_info *);
void TCFpushSEH(tagSEHINFO *);
void TCFpushTry(_eh_try_info *);

void WvmEmitVerifiableByrefError(const unsigned short *, int);
STATETYPE WvmProcessFindDef(Tuple *, int);

struct ClauseNode {
    int field_0, field_4;
    ClauseNode *next;
};

// The compiler hands out the address of its state elsewhere, so that a store through any pointer may change it.
void Opaque(const void *);
void TakeAddress() { Opaque(&tlsContext); }

static __forceinline void SetCurrentLine(Tuple *t)
{
    tlsContext.line = Read_line(t);
    if (t->line)
        tlsContext.sourceLine = tlsContext.func->firstLine + t->line;
}

STATETYPE WvmCheckGeneratingInstruction(Tuple *t, int report);

// @ 0x101f3d80 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; spill k0x5c8; reg k0x1 ebx; reg t365 ecx
STATETYPE WvmProcessFindDef(Tuple *t, int report)
{
    int found = 0;
    tagSYM *sym = t->src->sym;
    STATETYPE state = ST_BAD;
    if (sym->flags & 2) {
        WvmEmitVerifiableByrefError(__NMSG_TEXT(0xee), report);
        state = ST_BAD;
    }
    Tuple *def;
    for (def = t->prev; def; def = def->prev) {
        if (def->kind == KIND_BLOCK)
            break;
        switch (def->opcode) {
        case 0x5c8:
            if (def->src->sym == sym)
                found = 1;
            continue;
        case 0x5ce:
            if (def->src->sym != sym)
                continue;
            if (def->prev->opcode == 0x5c8) {
                found = 1;
                sym = def->prev->src->sym;
                if (!(sym->flags & 2))
                    continue;
                WvmEmitVerifiableByrefError(__NMSG_TEXT(0xee), report);
                state = ST_BAD;
            } else {
                state = WvmCheckGeneratingInstruction(def->prev, report);
            }
            break;
        default:
            continue;
        }
        break;
    }
    Tuple *stop = def;                      // a copy, so that the test for null stays
    if (!stop || stop->kind == KIND_BLOCK)
        WvmEmitVerifiableByrefError(__NMSG_TEXT(0xf1), report);
    if (state == ST_BYREF) {
        Tuple *end = t->next;
        Tuple *next;
        for (Tuple *p = def; p != end; p = next) {
            next = p->next;
            if (p->opcode == 0x5a1)
                Tuple::Remove(p, 0);
        }
        SetCurrentLine(def);
        if (found)
            Tuple::MakeInstr(0x670, g_103f99c4, Tuple::InsertBefore, def);
        else
            Tuple::Remove(def, 0);
        Tuple::Remove(t, 0);
    }
    return state;
}

// The nearest instruction or block tuple at t or before it.
static __forceinline Tuple *InstrOrBlockBefore(Tuple *t)
{
    for (; t; t = t->prev)
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_BLOCK)
            break;
    return t;
}

// @ 0x101f2a30 forced 0,3,4,44,5,6,7,9,10,13,14,21,22,23,32,33,36,37,38,12,39,41,45,46,40,1,2,42,43~,31,19,24,20,15,16,25,26,27,11,17,28,29,34,35,30,18,8; lines docs/forced/101f2a30.txt
STATETYPE WvmCheckGeneratingInstruction(Tuple *t, int report)
{
    STATETYPE state;
    int again = 1;
    if (!t || !(t->flags & TUPLE_IS_INSTR)) {
        WvmEmitVerifiableByrefError(__NMSG_TEXT(0xef), report);
        return ST_BAD;
    }
    while (again) {
        again = 0;
        switch ((unsigned long)t->opcode) {
        case 0x61b:
        case 0x61c:
        case 0x61d:
        case 0x682:
        case 0x696:
        case 0x6a1:
        case 0x6a2:
            state = ST_BYREF;
            break;
        case 0x670:
            again = 1;
            t = InstrOrBlockBefore(t->prev);
            if (!t || !(t->flags & TUPLE_IS_INSTR)) {
                WvmEmitVerifiableByrefError(__NMSG_TEXT(0xef), report);
                return ST_BAD;
            }
            break;
        case 0x5d5:
            WvmEmitVerifiableByrefError(__NMSG_TEXT(0xf2), report);
            state = ST_BAD;
            break;
        case 0x5c8:
            state = WvmProcessFindDef(t, report);
            break;
        case 0x695: {
            tagSYMBOL *field = t->src->sym->symbol;
            tagMOD *module = field->module;
            tagOONODE *type = ooFindType(module->types,
                IMetaGetFieldTypeDefToken(&module->metaScope, field->token));
            if (type->flags & 2) {
                state = WvmCheckGeneratingInstruction(t->prev, 0);
                if (state == ST_BAD)
                    WvmEmitVerifiableByrefError(__NMSG_TEXT(0xf7), report);
            } else {
                state = ST_BYREF;
            }
            break;
        }
        case 0x697:
        case 0x69d:
            WvmEmitVerifiableByrefError(__NMSG_TEXT(0xf3), report);
            state = ST_BAD;
            break;
        default:
            WvmEmitVerifiableByrefError(__NMSG_TEXT(0xef), report);
            state = ST_BAD;
            break;
        }
    }
    return state;
}

struct BlockList {
    tagBLOCK *block;
    BlockList *next;
};
struct EhInfo {
    int field_0, field_4;
    _finally_info *finallyInfo;
    int field_c;
    _eh_try_info *tryInfo;
};

// The real one's body, here for the link: the caller keeps values in the registers it leaves alone.
__declspec(noinline) int TCFinClause()
{
    return ((ClauseNode *&)tlsContext.clauses) != 0;
}

// @ 0x101f3ff0 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; reg _func$1#1 esi
void WvmStackAllocByRefReturnValues(tagFUNC *func)
{
    FgBuildFlowGraphMinimal(func, false);

    // Mark the blocks that can be reached.
    tagBLOCK *b = func->graph->first;
    tagBLOCK *next = 0;
    BlockList *pending = 0;
    b->flags |= 1;
    for (;;) {
        Tuple *last = b->end->prev;
        switch (last->opcode) {
        case 0x54c:
        case 0x54e:
            break;
        case 0x54b:
        case 0x551: {
            Tuple *label;
            if (last->opcode == 0x551) {
                label = last->dst_3c;
                if (!label)
                    break;
            } else {
                Tuple *region = last->src->symbol->ehRegion;
                Tuple *scope = Tuple::FindPrevOpcode(last, 0x578);
                label = SehGetScopeGotoLabel(0, region, scope->field_3c, 0);
            }
            Tuple *start = Tuple::FindPrev(label, KIND_BLOCK);
            if (!(start->owner->lowFlags & 1)) {
                next = start->owner;
                next->flags |= 1;
            }
            break;
        }
        default:
            for (tagARC *arc = b->successors; arc; arc = arc->next) {
                tagBLOCK *target = arc->target;
                if (!(target->flags & 1)) {
                    target->flags |= 1;
                    if (!next) {
                        next = target;
                    } else {
                        BlockList *node = (BlockList *)getmem(8, 0xc);
                        node->next = pending;
                        node->block = target;
                        pending = node;
                    }
                }
            }
            break;
        }
        if (next) {
            b = next;
            next = 0;
        } else {
            if (!pending)
                break;
            b = pending->block;
            pending = pending->next;
        }
    }

    tlsContext.freeClauses = 0;
    tlsContext.clauses = 0;
    for (b = func->graph->first; b; b = b->next) {
        if (func->flags & 0x4800000) {
            for (Tuple *t = b->begin->next; t != b->end; t = t->next) {
                if (t->kind != 0x14)
                    continue;
                switch ((unsigned long)t->opcode) {
                case 0x56d:
                    TCFpushSEH(t->sehInfo);
                    break;
                case 0x57d:
                    TCFpushTry(((EhInfo *)t->eh)->tryInfo);
                    break;
                case 0x57e:
                    TCFpushCatch(t->exceptInfo);
                    break;
                case 0x586:
                case 0x58b:
                    TCFpushFinally(((EhInfo *)t->eh)->finallyInfo);
                    break;
                case 0x570:
                case 0x572:
                case 0x57f:
                case 0x587:
                case 0x589: {
                    ClauseNode *outer = ((ClauseNode *)Read_clauses(&tlsContext))->next;
                    ((ClauseNode *)Read_clauses(&tlsContext))->next = ((ClauseNode *&)tlsContext.freeClauses);
                    ((ClauseNode *&)tlsContext.freeClauses) = ((ClauseNode *&)tlsContext.clauses);
                    ((ClauseNode *&)tlsContext.clauses) = outer;
                    break;
                }
                }
            }
        }
        if (!(b->flags & 1))
            continue;
        Tuple *begin = b->begin;
        Tuple *prev;
        int state = 0;
        for (Tuple *instr = b->end->prev; instr != begin; instr = prev) {
            prev = instr->prev;
            if (instr->flags & TUPLE_IS_INSTR) {
                if (!state) {
                    if (instr->opcode != 0x621)
                        break;
                    tlsContext.line = instr->line;
                    if (Read_line(instr))
                        tlsContext.sourceLine = Read_line(instr) + func->firstLine;
                    if (TCFinClause()) {
                        WvmEmitVerifiableByrefError(__NMSG_TEXT(0xf0), 1);
                        break;
                    }
                    if (instr->prev && (instr->prev->flags & TUPLE_IS_INSTR))
                        state = WvmCheckGeneratingInstruction(instr->prev, 1);
                    else
                        state = ST_BYREF;
                }
                if (state >= ST_BYREF)
                    break;
            }
        }
    }
}

