// build: ltcg /Ob1
// Building the interference graph for the old allocator.
#include <string.h>
#include "tuple.h"

enum tagMEMPOOL { Temp = 9 };
enum { RegCount = 0x160, LastUse = 0x4000 };
struct tagBV {
    void *head;
    unsigned char pool;
};
#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 remaining;
};
struct tagFBVNEXTPOS {
    void *word;
    unsigned __int64 remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    signed char flags;                  // signed: 0x80 is then not kept as a constant that wants a register
    char pad_a[2];
    tagSYM *base, *nextAlias;
    char pad_14[4];
    int field_18;
    char pad_1c[4];
    unsigned long number;
    int size, offset;
    char pad_2c[8];
    tagSYM *preferred;
    char pad_38[4];
    int field_3c;
    char pad_40[0x24];
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first, *last;
    char pad_24[0x20];
    tagBV *liveOut;
};
struct tagFUNC {
    char pad_0[8];
    tagBLOCK **blocks;
    char pad_c[0x3c];
    unsigned baseLine;
};
struct RegState {
    char pad_0[0xdcb0];
    unsigned currentLine;
    char pad_dcb4[8];
    unsigned relativeLine;
    char pad_dcc0[0x108f4 - 0xdcc0];
    tagSYM *regmap[RegCount];
    tagBV *conflicts[RegCount];
    tagSYM *physical;
};
__declspec(thread) RegState tls_0;
extern const unsigned long RegAttrib[];

tagBV *BvAllocPbv(tagMEMPOOL);
void BvFreePbv(tagBV *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
void SbvCopy(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
Tuple *RegFindInDstList(tagSYM *, Tuple *);
Tuple *RegFindInSrcList(tagSYM *, Tuple *);
int RegUsedAgain(Tuple *);

// As in peeps/storedst.cpp, the link drops the unused second argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

// From regasg/reset.cpp. It stands here because it passes the address of a part of the thread's block: with that, a store
// into the block may change what a pointer points to, and t->line is read again after it, as in the original.
void __fastcall RegResetRegMap(Tuple *t)
{
    for (Tuple *u = (Tuple *)t->field_28; u; u = u->next) {
        memset(tls_0.regmap, 0, sizeof(tls_0.regmap));
        tagSBVNEXTPOS pos;
        for (unsigned long r = SbvNextEx(*(tagBV **)((char *)u + 0x40), &pos); r != ~0UL; r = SbvNextEx(0, &pos))
            tls_0.regmap[r] = &tls_0.physical[r];
        break;
    }
}

// The members of a tuple are read through these three. The original's reads are not shared the way reads of plain members
// are: `t->dst->reg` is loaded again for its second use, and t->line is loaded before the thread's block is found. An
// assertion in the accessor (`__assume` in a release build) gives both.
static __forceinline unsigned short lineOf(Tuple *t)
{
    __assume(t->flags & TUPLE_IS_INSTR);
    return t->line;
}

static __forceinline tagSYM *regOf(Tuple *opr)
{
    __assume(opr->kind == KIND_REG);
    return opr->reg;
}

static __forceinline TupleType &typeOf(Tuple *opr)
{
    __assume(opr->kind != KIND_BLOCK);
    return opr->type;
}

static __forceinline void setLine(tagFUNC *func, Tuple *t)
{
    tls_0.relativeLine = lineOf(t);
    if (lineOf(t))
        tls_0.currentLine = func->baseLine + lineOf(t);
}

static __forceinline bool tracked(tagSYM *s)
{
    return s->kind == 3 && s->field_18;
}

static __forceinline unsigned excluded(unsigned long reg)
{
    return RegAttrib[reg] & 2;
}

// The kind read through a function of its own: that keeps it in al (`mov al, [opr+0xc] / cmp al, 1`), as in the original.
static __forceinline unsigned char kindOf(Tuple *opr) { return opr->kind; }
static __forceinline bool isReg(Tuple *opr) { return kindOf(opr) == KIND_REG; }

static __forceinline void addConflicts(unsigned long reg, tagBV *live)
{
    SbvOr(tls_0.conflicts[reg], live);
    tls_0.physical[reg].flags |= 0x10;
}

static __forceinline void byteOperand(Tuple *operand)
{
    if (((unsigned short)operand->type.bits & 0xfff) == 1) {
        SbvSetBit(tls_0.conflicts[7], regOf(operand)->number);
        SbvSetBit(tls_0.conflicts[8], regOf(operand)->number);
        SbvSetBit(tls_0.conflicts[6], regOf(operand)->number);
        regOf(operand)->flags |= 0x80;
    }
}

static __forceinline void byteSymbol(tagSYM *s)
{
    SbvSetBit(tls_0.conflicts[7], s->number);
    SbvSetBit(tls_0.conflicts[8], s->number);
    SbvSetBit(tls_0.conflicts[6], s->number);
    s->flags |= 0x80;
}

// @ 0x101e3040 forced frame align pad
void __fastcall RegBuildConflict(tagFUNC *func)
{
    tagBV *physical = FbvCreate(Temp, RegCount);
    tagBV *live = BvAllocPbv(Temp);
    live->pool = Temp;
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        setLine(func, t);

        for (Tuple *u = t->src; u; u = u->next) {
            if (!isReg(u) || !tracked(u->sym))
                continue;
            tagSYM *sym = regOf(u);
            if (sym->kind == 1) {
                unsigned long reg = sym->base->number;
                if (reg < RegCount) {
                    FbvClrBit(physical, reg);
                    u->operandFlags |= LastUse;
                }
            } else {
                if (!RegFindInDstList(sym, t)) {
                    SbvClrBit(live, sym->number);
                    if (MscIsTupCopy(t, 0) && isReg(t->dst) &&
                        regOf(t->dst)->kind == 1 && !(u->operandFlags & 0x80) &&
                        !excluded(regOf(t->dst)->base->base->number))
                        sym->preferred = regOf(t->dst)->base;
                }
                byteOperand(u);
            }
        }

        for (Tuple *d = t->dst; d; d = d->next) {
            if (d->kind == KIND_REG) {
                if (tracked(d->sym)) {
                    tagSYM *sym = regOf(d);
                    if (sym->kind == 1) {
                        unsigned long reg = sym->base->number;
                        if (!excluded(reg)) {
                            FbvSetBit(physical, reg);
                            addConflicts(reg, live);
                        }
                    } else {
                        unsigned long n = sym->number;
                        if (!SbvTestBit(live, n)) {
                            SbvSetBit(live, n);
                            if (MscIsTupCopy(t, 0) && t->src->kind == KIND_REG &&
                                regOf(t->src)->kind == 1 && !excluded(regOf(t->src)->base->base->number))
                                sym->preferred = regOf(t->src)->base;
                            else
                                sym->preferred = 0;
                        }
                        tagFBVNEXTPOS pos;
                        for (unsigned long r = FbvNextEx(physical, &pos); r != ~0UL; r = FbvNextEx(0, &pos))
                            SbvSetBit(tls_0.conflicts[r], n);
                        byteOperand(d);
                    }
                } else if (d->sym->kind == 1) {
                    unsigned long reg = regOf(d)->base->number;
                    if (!excluded(reg))
                        addConflicts(reg, live);
                }
            } else if (d->kind == 10) {
                tagSBVNEXTPOS pos;
                for (unsigned long r = SbvNextEx((tagBV *)d->field_24, &pos); r != ~0UL; r = SbvNextEx(0, &pos))
                    if (!excluded(r))
                        addConflicts(r, live);
            }
        }
    }
    SbvFree(live);
    BvFreePbv(physical);
}

static __forceinline void usePhysical(Tuple *u, unsigned long r, tagBV *physical, tagBV *live)
{
    if (!SbvTestBit(physical, r) && !RegUsedAgain(u)) {
        SbvOr(tls_0.conflicts[r], live);
        SbvSetBit(physical, r);
        u->operandFlags |= LastUse;
    } else {
        u->operandFlags &= ~LastUse;
    }
}

// Does t copy a physical register that is not excluded into d?
static __forceinline bool isPhysicalCopy(Tuple *t, Tuple *d)
{
    return MscIsTupCopy(t, 0) && isReg(t->src) && regOf(t->src)->kind == 1 && typeOf(t->src).IsCompatibleWith(d->type) &&
        !excluded(regOf(t->src)->base->base->number);
}

// @ 0x101e3400 forced frame align on; prio _t$1 65; swap 439; swap 441
void __fastcall RegBuildGlobalConflict(tagFUNC *func)
{
    tagBV *physical = BvAllocPbv(Temp);
    physical->pool = Temp;
    tagBV *live = BvAllocPbv(Temp);
    live->pool = Temp;

    // Seed the physical set from each block's live-out set, then walk back to the block marker.
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        SbvCopy(physical, block->liveOut);
        for (Tuple *t = block->last; t != block->first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            setLine(func, t);

            for (Tuple *d = t->dst; d; d = d->next) {
                if (d->kind == KIND_REG) {
                    if (tracked(d->sym)) {
                        tagSYM *sym = regOf(d);
                        if (sym->kind == 1) {
                            sym->base->field_3c = 0x1000000;
                            if (!RegFindInSrcList(sym, t)) {
                                unsigned long r = sym->base->number;
                                if (!excluded(r)) {
                                    SbvClrBit(physical, r);
                                    tls_0.physical[r].flags |= 0x10;
                                }
                            }
                        } else {
                            if (((unsigned short)d->type.bits & 0xfff) == 1)
                                byteSymbol(sym);
                            if (!RegFindInSrcList(sym, t)) {
                                SbvClrBit(live, sym->number);
                                if (isPhysicalCopy(t, d))
                                    sym->preferred = regOf(t->src)->base;
                            }
                        }
                    } else if (d->sym->kind == 1) {
                        unsigned long r = regOf(d)->base->number;
                        if (!excluded(r)) {
                            addConflicts(r, live);
                            regOf(d)->base->field_3c = 0x1000000;
                        }
                        // Kill only aliases fully covered by this write, unless the instruction also reads it.
                        if (!Tuple::FindSrcRegInterf(t, &tls_0.physical[r])) {
                            tagSYM *reg = regOf(d);
                            for (tagSYM *alias = reg->base; alias; alias = alias->nextAlias) {
                                if (reg->offset <= alias->offset &&
                                    reg->size + reg->offset >= alias->size + alias->offset)
                                    SbvClrBit(physical, alias->number);
                            }
                        }
                    } else if (d->type.BaseType() != 5) {
                        unsigned long r = regOf(d)->base->number;
                        SbvClrBit(physical, r);
                        tls_0.physical[r].flags |= 0x10;
                    }
                } else if (d->kind == 10) {
                    tagSBVNEXTPOS pos;
                    for (unsigned long r = SbvNextEx((tagBV *)d->field_24, &pos); r != ~0UL; r = SbvNextEx(0, &pos)) {
                        if (!excluded(r)) {
                            addConflicts(r, live);
                            tls_0.physical[r].field_3c = 0x1000000;
                            SbvClrBit(physical, r);
                        }
                    }
                }
            }

            for (Tuple *u = t->src; u; u = u->next) {
                if (u->kind != KIND_REG)
                    continue;
                if (tracked(u->sym)) {
                    tagSYM *sym = regOf(u);
                    if (sym->kind == 1) {
                        unsigned long r = sym->base->number;
                        if (excluded(r))
                            continue;
                        usePhysical(u, r, physical, live);
                    } else {
                        if (((unsigned short)u->type.bits & 0xfff) == 1)
                            byteSymbol(sym);
                        unsigned long n = sym->number;
                        if (SbvTestBit(live, n) || RegUsedAgain(u)) {
                            u->operandFlags &= ~LastUse;
                            continue;
                        }
                        u->operandFlags |= LastUse;
                        SbvSetBit(live, n);
                        if (physical->head) {
                            tagSBVNEXTPOS pos;
                            for (unsigned long r = SbvNextEx(physical, &pos); r != ~0UL; r = SbvNextEx(0, &pos))
                                SbvSetBit(tls_0.conflicts[r], n);
                        }
                        if (MscIsTupCopy(t, 0) && isReg(t->dst) &&
                            regOf(t->dst)->kind == 1 && !(u->operandFlags & 0x80) &&
                            typeOf(t->dst).IsCompatibleWith(u->type) && !excluded(regOf(t->dst)->base->base->number))
                            sym->preferred = regOf(t->dst)->base;
                        else
                            sym->preferred = 0;
                    }
                } else if (u->sym->kind != 1) {
                    if (u->type.BaseType() != 5) {
                        unsigned long r = regOf(u)->base->number;
                        usePhysical(u, r, physical, live);
                    }
                } else {
                    unsigned long r = regOf(u)->number;
                    if (!excluded(r))
                        SbvSetBit(physical, r);
                }
            }
        }
    }
    SbvFree(live);
    SbvFree(physical);
}
