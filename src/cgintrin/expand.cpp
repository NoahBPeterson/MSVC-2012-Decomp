// Expansions into a few ordinary instructions around temporaries.
#include "expand.h"
#include "context.h"

// @ 0x10249af0 forced frame align on
Tuple *CgiExpandBswap(Tuple *instr, Tuple **args)
{
    TupleType type = instr->type;
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple *t = Tuple::MakeUnary(0x13b, type, result, args[0], Tuple::InsertBefore, instr);
    unsigned short intrinsic = instr->intrinNum;
    if (intrinsic != 0x347)
        Tuple::MakeUnary(0x11, type, result, result, Tuple::InsertBefore, instr);
    else                                            // two bytes: a rotation by 8
        Tuple::MakeBinary(0x216, type, result, result, Tuple::MakeIntConst(g_103fa5cc, 8), Tuple::InsertBefore, instr);
    if (instr->dst)
        Tuple::MakeUnary(0x13b, type, instr->dst, result, Tuple::InsertBefore, instr);
    return t;
}

// @ 0x10249e50 forced frame align pad
Tuple *CgiExpandLWPVAL(Tuple *instr, Tuple **args)
{
    Tuple *data = Tuple::MakeTmpUnary(0x13b, args[0]->type, args[0], Tuple::InsertBefore, instr);
    Tuple *data2 = Tuple::MakeTmpUnary(0x13b, g_103fa5e4, args[1], Tuple::InsertBefore, instr);
    Tuple *t = Tuple::MakeUnaryNoDst(0x46d, g_103fa5ec, data->dst, Tuple::InsertBefore, instr);
    Tuple::AppendSrc(t, data2->dst);
    Tuple::AppendSrc(t, args[2]);
    Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
    Tuple::AppendDst(t, Tuple::MakeSymSet(1));
    return t;
}

// @ 0x1024a1e0 forced frame align on; reg _instr$1#2 ecx
Tuple *CgiExpandXbegin(Tuple *instr, Tuple **args)
{
    TupleType type = instr->type;
    Tuple *status = LoMakeTmpVarReg(type);
    status->reg = &tlsContext.registers[17];
    Tuple::MakeUnary(0x13b, type, status, Tuple::MakeIntConst(type, -1), Tuple::InsertBefore, instr);
    Tuple *t = Tuple::MakeUnary(0x4f0, type, status, status, Tuple::InsertBefore, instr);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
        Tuple::AppendDst(t, Tuple::MakeSymSet(1));
    }
    Tuple *dst = instr->dst;
    if (dst && dst->kind != KIND_SYMSET)
        t = Tuple::MakeUnary(0x13b, type, dst, status, Tuple::InsertBefore, instr);
    return t;
}

// The full product: the low half is the result, the high half goes to the third register.
// @ 0x1024d870 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
Tuple *CgiMul(unsigned long opcode, Tuple *instr, Tuple **args)
{
    if (!instr->dst)
        return instr->next;
    TupleType type;
    {
        TupleType wide((TyBaseType)instr->type.Base(), 8, TYFEA_DEFAULT);
        type = wide;
    }
    Tuple *first = LoMakeTmpVarReg(type);
    Tuple *second = LoMakeTmpVarReg(type);
    Tuple *low = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, first, LoForceOprToType(args[0], type, instr), Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, type, second, LoForceOprToType(args[1], type, instr), Tuple::InsertBefore, instr);
    CContext *state = &tlsContext;
    __assume(state != 0);
    tagSYM *reg = RegGetSubReg(&state->registers[3], type.Size() * 8, 0);
    Tuple *high = Tuple::MakeReg(0x4fb, type, reg, reg);
    Tuple *t = Tuple::MakeBinary(opcode, type, low, first, second, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, high);
    return LoAssignResult(instr->dst, low, instr);
}

// @ 0x10249f00 forced frame align pad
Tuple *CgiExpandMMPrefetch(Tuple *instr, int, Tuple **const args)
{
    unsigned long opcode;
    TupleType type;
    switch (instr->intrinNum) {
    case 0x20b:
        type = instr->type;
        switch ((unsigned long)args[1]->value) {
        case 0: opcode = 0x1d8; break;
        case 1: opcode = 0x1d9; break;
        case 2: opcode = 0x1da; break;
        default: opcode = 0x1db; break;
        }
        break;
    case 0x23a:
        opcode = 0x1d7;
        type = g_103fa5dc;
        break;
    case 0x23b:
        opcode = 0x1dc;
        type = g_103fa5dc;
        break;
    }
    CContext *state = &tlsContext;
    __assume(state != 0);
    unsigned pas = state->optimizing && !FWvmSafe.value ? MscGetSrcPasIndex(instr) : 1;
    Tuple *base = LoMakeTmpVarReg(g_103fa5e8);
    Tuple::MakeUnary(0x13b, g_103fa5e8, base, args[0], Tuple::InsertBefore, instr);
    Tuple *t = Tuple::MakeInstr(opcode, type, Tuple::InsertBefore, instr);
    Tuple::AppendSrc(t, Tuple::MakeIndir(0x4fe, g_103fa5dc, 0, 0, base, 0, pas, 0xff));
    return t;
}

// Copies a large argument that is passed by value into a variable of its own and passes that variable's address.
// @ 0x1024b2f0 forced 0,1,2,3,4,5,6,8,7,9,10; conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7; frame align pad; reg _source$1 ecx; reg t345 eax
Tuple *CgiLargeMbarg(Tuple *instr, Tuple **args)
{
    tagSYM *copy = SymMakeUserVar(newname(6, (long)args[1]->value, 1, MEMPOOL_0, 1, 0));
    Tuple *address = Tuple::MakeDataAddr(0x4fc, copy);
    Tuple *t = Tuple::MakeMultiSrc(0x20c, g_103fa5cc, address, args[0], LoForceOprToType(args[1], g_103fa5e8, instr), 0,
                                   0, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, instr->type, instr->dst, address, Tuple::InsertBefore, instr);
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->optimizing && !FWvmSafe.value) {
        unsigned pas = 1;
        Tuple *source = args[0];
        if (source->kind == KIND_SYM_ADDRESS)
            pas = SSGetPASIndex(source->sym->root->symbol);
        else if (source->kind == KIND_INDIR)
            pas = source->indirPas;
        Tuple::AppendSrc(t, Tuple::MakeSymSet(pas));
        copy->flags |= 2;
        ItfAddPasForTmpVar(copy);
        Tuple::AppendDst(t, Tuple::MakeSymSet(SSGetPASIndex(copy->symbol)));
        Tuple *use = Tuple::FindUse(instr, 0);
        while (use->kind != KIND_INSTR)
            use = use->next;
        Tuple::AppendSrc(use, t->dst);
    }
    return t;
}

// Gives the comparison another result, and the one instruction that reads the old result too.
// @ 0x1024d5f0 exact
void CgiMemcmpReplaceMemcmpDst(Tuple *compare, Tuple *result)
{
    Tuple *old = compare->dst;
    tagSYM *sym = old->sym->root;
    Tuple::ReplaceDst(compare, old, result);
    compare->type = result->type;
    CContext *state = &tlsContext;
    __assume(state != 0);
    for (Tuple *t = state->func->graph->entry->first; t; t = t->next) {
        if (!(t->flags & KIND_IS_INSTR))
            continue;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (HasSymbol(leaf) && leaf->sym->kind == 3 && leaf->sym->root == sym) {
                Tuple::ReplaceSrc(t, leaf, result);
                t->type = result->type;
                for (Tuple *src = t->src; src; src = src->next)
                    src->type = result->type;
                break;
            }
        }
    }
}
