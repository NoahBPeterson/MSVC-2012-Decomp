// build: ltcg /Ob1
#include "symbol.h"
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
    char field_24[0x88];
    Tuple *loop;
};
Tuple *SduTreeTop(Tuple *);
bool VECT_IsInvariantStructAccess(Tuple *, Tuple *);
class DataDependence {
    static Tuple *DD_MarkIndexExpression(Tuple *, Tuple *, int);
    static bool DD_HoistStructAccessesInAddressExpressions(Tuple *, Tuple *, Tuple *);
    static Tuple *DD_CreateEquations(Tuple *, Tuple *, Tuple *, tagBLOCK *);
    static void DD_MarkNestWithBadDD(Tuple *);
    static void DD_AddUnParsableLoopReference(Tuple *, Tuple *, tagBLOCK *);
    static int DD_ParseIndir(Tuple *, Tuple *, tagBLOCK *);
    static void DD_AddReferenceToLoopNest(Tuple *, Tuple *, tagBLOCK *);
    static void DD_ParseAssignStmt(Tuple *, tagBLOCK *);
    static void DD_ParseStmt(tagBLOCK *);
};

// Keeping the predicate in the link lets the caller retain its statement in edx.
__declspec(noinline) unsigned char VNF_ShouldParseStatement(tagBLOCK *block)
{
    Tuple *t = block->last->prev;
    if ((t->flags & TUPLE_IS_INSTR) && t->opcode == 0x58d)
        return 0;
    return t->kind != KIND_LABEL && t->kind != KIND_BLOCK;
}

// Both operands are reloaded after the kind check.
// @ 0x1015f700 forced 0,1,2,3,4,7,10,11,8,9,5,6; shrinkwrap off
__declspec(noinline) void DataDependence::DD_ParseAssignStmt(Tuple *, tagBLOCK *block)
{
    int number = 0;
    for (Tuple *t = block->first->next; t != block->last; t = t->next)
        t->field_2c = number++;
    Tuple *end = block->last;
    for (Tuple *t = block->first->next, *next; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x512) {
            unsigned char kind = t->src->kind;
            _ReadWriteBarrier();
            if (kind == 6)
                DD_ParseIndir(t->src->src, t, block);
        }
        if (t->opcode == 0x510) {
            unsigned char kind = t->dst->kind;
            _ReadWriteBarrier();
            if (kind == 6)
                DD_ParseIndir(t->dst->src, t, block);
        }
    }
}

// @ 0x1015f630 forced 0,1,2,3,4,5,6,8,9,10,11,12,13,14,15,16,18,19,20,21,22,17/7; frame align pad; speed off
void DataDependence::DD_ParseStmt(tagBLOCK *block)
{
    Tuple *t = block->last->prev;
    if (!VNF_ShouldParseStatement(block))
        return;
    unsigned char kind = t->kind;
    if (kind == 0x14 || kind == 0x17 || kind == 0x18 || kind == 0x16 || kind == KIND_LABEL ||
        (kind == 0x15 && t->opcode == 0x555) || kind == 0x12)
        return;
    int op = t->opcode;
    if (op == 0x529 || op == 0x556 || op == 0x511 || op == 0x577)
        return;
    if (kind != 0x11 && kind != 0xf && kind != 0x13) {
        if (kind == 0xe) {
            DD_AddReferenceToLoopNest(0, t, block);
            return;
        }
        if (((1u << t->dst->kind) & 6) && t->dst->sym->kind == 3)
            return;
        if (op != 0x510)
            return;
    }
    DD_ParseAssignStmt(t, block);
}

static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1015f790 forced 0,1,2,10,11,13,14,12,3,4,6,7,8,5,9; reg stmt esi; reg def edi; frame align pad; shrinkwrap off; conv ?DD_CreateEquations@DataDependence@@CIPAVTuple@@PAV2@00PAUtagBLOCK@@@Z dead=3; cse L4#5 off; speed off
__declspec(noinline) int DataDependence::DD_ParseIndir(Tuple *address, Tuple *stmt, tagBLOCK *block)
{
    if (!kindMask(address->kind) || !address->sym->definition)
        return 0;
    Tuple *def = address->sym->definition;
    Tuple *start = DD_MarkIndexExpression(stmt, def, def->field_2c);
    if (DD_HoistStructAccessesInAddressExpressions(Tuple::FindBlock(def)->loop, stmt, def)) {
        Tuple *mem = stmt->opcode == 0x512 ? stmt->src : stmt->dst;
        Tuple *base = mem->src;
        if (((1u << base->kind) & 6) && base->sym->definition) {
            def = base->sym->definition;
            start = SduTreeTop(def)->next;
        } else {
            def = 0;
        }
    }
    Tuple *equations = DD_CreateEquations(start, def, stmt, block);
    if (!equations) {
        DD_AddUnParsableLoopReference(0, stmt, block);
        return 0;
    }
    DD_AddReferenceToLoopNest(equations, stmt, block);
    return 1;
}

// As in loops.cpp, the failed parse has no expression to pass on.
__declspec(noinline) void DataDependence::DD_AddUnParsableLoopReference(Tuple *, Tuple *ref, tagBLOCK *block)
{
    ref->field_14 = 0;
    Tuple *loop = block->loop;
    if (!VECT_IsInvariantStructAccess(ref, loop)) {
        DD_MarkNestWithBadDD(loop);
        DD_AddReferenceToLoopNest(0, ref, block);
    }
}
