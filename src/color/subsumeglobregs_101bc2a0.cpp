// build: ltcg
// Subsume global registers that are copies of one another.
#include "tuple.h"
#include "context.h"

struct tagBV;
struct tagDEFLIST;
struct tagSYM;
struct tagBLOCK;
struct tagFUNC;

// The tuple list hangs off the function body.
struct tagFUNCBody {
    char pad[0x1c];
    Tuple *first;                                       // 0x1c
};
struct tagFUNC {
    char pad[8];
    tagFUNCBody **field_8;                              // 0x8
};

// The old allocator's symbol.
struct tagSYM {
    unsigned short field_0;                             // 0x00
    unsigned short field_2;                             // 0x02
    TupleType *field_4;                                 // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char flags;                                // 0x09
    unsigned char field_a;                              // 0x0a
    char pad_b[0x15];                                   // 0x0b..0x1f
    unsigned field_20;                                  // 0x20
    tagSYM *field_24;                                   // 0x24
    int field_28;                                       // 0x28
    char pad_2c[4];                                     // 0x2c
    tagBLOCK *field_30;                                 // 0x30
    tagSYM *classNext;                                  // 0x34
    char pad_38[4];                                     // 0x38
    tagSYM *field_3c;                                   // 0x3c
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    char pad_4[0x1c];                                   // 0x04..0x1f
    Tuple *field_20;                                    // 0x20
    char pad_24[0x24];                                  // 0x24..0x47
    tagBV *field_48;                                    // 0x48
    tagBV *field_4c;                                    // 0x4c
};

struct tagDEFLIST {
    tagDEFLIST *next;                                   // 0x00
    Tuple *tuple;                                       // 0x04
};

// Both callees ignore their second argument in the linked compiler.
__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) ||
        TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = (type.bits >> 12) & 31;
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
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
tagDEFLIST *__fastcall ColGetNewDefList();
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
int __fastcall ComponentKilled(tagSYM *sym, Tuple *t, Tuple *a, tagSYM *end);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long a, long b);
tagBLOCK *__fastcall ColGetInstrBlock(Tuple *t);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall ColRemoveGlobregFromHashTable(tagSYM *sym, int removeFromList);
void __fastcall ColFreeDefLists(tagDEFLIST *list);

extern const int RegClass[];

static __forceinline bool SameSize(TupleType a, const TupleType &b)
{
    return !((unsigned short)(a.bits ^ b.bits) & 0xfff);
}

// @ 0x101bc2a0 exact
void __fastcall SubsumeGlobregs(tagFUNC *func, tagBV **const bv)
{
    tagDEFLIST *head = 0;

    for (Tuple *t = (*func->field_8)->first; t; t = t->next) {
        if ((t->flags & 1) && t->dst) {
            for (Tuple *d = t->dst; d; d = d->next) {
                if (d->kind != 1 || d->reg->kind != 2)
                    continue;
                d->reg->field_28++;
                if (!MscIsTupCopy(t, 0))
                    continue;
                if (!d->prev)
                    continue;
                Tuple *s = t->src;
                if (s->kind != 1 || s->reg->kind != 2)
                    continue;
                if (s->sym->kind == 0xd || s->next || t->dst->next)
                    continue;
                tagDEFLIST *n = ColGetNewDefList();
                n->next = head;
                n->tuple = t;
                head = n;
            }
        }
    }

    for (tagDEFLIST *p = head; p; p = p->next) {
        Tuple *t = p->tuple;
        tagSYM *regElim = t->dst->reg;
        Tuple *boundary;
        tagSYM *symElim;
        tagSYM *symKeep;
        tagSYM *regKeep;
        Tuple *q;
        Tuple *op;

        if (regElim->field_28 != 1) {
            tagSYM *srcReg = t->src->reg;
            if (srcReg->field_28 != 1)
                continue;
            Tuple *prev = Tuple::FindPrevLabelOrInstr(t);
            if (!prev || !(prev->flags & 1) || prev->opcode == 0x518)
                continue;
            op = prev->dst;
            if (!op || op->kind != 1 || op->reg != srcReg)
                continue;
            if (!SameSize(op->type, t->type))
                continue;
            regKeep = regElim;
            regElim = srcReg;
            symKeep = t->dst->sym;
            symElim = t->src->sym;
        } else {
            regKeep = t->src->reg;
            symKeep = p->tuple->src->sym;
            symElim = p->tuple->dst->sym;
        }

        tagBLOCK *block = regElim->field_30;
        boundary = block->field_20;
        if (!SbvTestBit(block->field_4c, regElim->field_20)) {
            if (boundary->kind == 0x19)
                boundary = boundary->prev;
            Tuple *last = boundary;
            bool found = false;
            do {
                if (last->flags & 1) {
                    for (op = last->src; op; op = op->next) {
                        unsigned char kind = op->kind;
                        if (kind != KIND_REG)
                            continue;
                        tagSYM *reg = op->reg;
                        if (reg == regElim) {
                            found = true;
                            break;
                        }
                    }
                }
                if (!found)
                    last = last->prev;
            } while (!found);
            boundary = last;
        }

        if (ComponentKilled(symKeep, t, boundary, regElim))
            continue;
        if ((symElim->field_0 & 0xfff) > (symKeep->field_0 & 0xfff))
            continue;
        if (boundary->flags & 1)
            boundary = boundary->next;
        if (symElim->field_3c)
            symElim = symElim->field_3c;

        for (q = p->tuple->next; q != boundary; q = q->next) {
            if (!(q->flags & 1))
                continue;
            for (Tuple *op = q->src; op; op = op->next) {
                if (op->kind != 1 || op->reg != regElim)
                    continue;
                op->reg = regKeep;
                if (op->sym != symElim) {
                    unsigned short size = op->type.bits & 0xfff;
                    tagSYM *eq = SymMakeEquiv(symKeep, op->type, size,
                                              op->sym->field_28 - symElim->field_28);
                    op->sym = eq;
                    if (!symKeep->field_3c)
                        eq->field_3c = symKeep;
                    else
                        eq->field_3c = symKeep->field_3c;
                } else {
                    op->sym = symKeep;
                }
            }
        }

        tagBLOCK *b;
        for (b = ColGetInstrBlock(p->tuple);; b = b->next) {
            if (SbvTestBit(b->field_48, regElim->field_20)) {
                SbvClrBit(b->field_48, regElim->field_20);
                SbvSetBit(b->field_48, regKeep->field_20);
            }
            if (SbvTestBit(b->field_4c, regElim->field_20)) {
                SbvClrBit(b->field_4c, regElim->field_20);
                SbvSetBit(b->field_4c, regKeep->field_20);
            }
            if (b == regElim->field_30)
                break;
        }

        tagBLOCK *bp = regKeep->field_30;
        if (bp) {
            while (bp && bp != b)
                bp = bp->next;
            if (bp)
                regKeep->field_30 = b;
        }

        SbvClrBit(bv[RegClass[(regElim->field_4->bits >> 12) & 0x1f]], regElim->field_20);
        if (regElim->field_a & 4)
            regKeep->field_a |= 4;
        ColRemoveGlobregFromHashTable(regElim, 0);
        if (regKeep == p->tuple->dst->reg) {
            Tuple *dst = Tuple::FindPrevLabelOrInstr(p->tuple)->dst;
            dst->sym = symKeep;
            dst->reg = regKeep;
        }
        Tuple::Remove(p->tuple, 0);
    }

    for (int i = 0; i < 0x400; i++) {
        for (tagSYM *s = tlsContext.globregs[i]; s; s = s->classNext)
            s->field_28 = 0;
    }
    if (head)
        ColFreeDefLists(head);
}
