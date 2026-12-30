// build: ltcg
// Which reference of a register is the last one, worked out again for the blocks that a spill changed.
#include "bitvector.h"

enum GLOBREGLASS_ENUM { GLOBREGLASS_I, GLOBREGLASS_F };
enum tagMEMPOOL { MEMPOOL_9 = 9 };
class Tuple;
struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags;                    // 0x08, 0x09
    char pad_a[2];
    tagSYM *root;                                 // 0x0c  the register this one is a part of
    int benefit;                                  // 0x10
    tagSYM *assigned;                             // 0x14  a globreg's physical register, or 0
    char pad_18[8];
    unsigned long number;                         // 0x20
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    char pad_8[0x10];
    unsigned flags;                               // 0x18  0x80000: the marks are to be made again
    Tuple *first, *last;                          // 0x1c, 0x20
    char pad_24[0x20];
    tagBV *physOut;                               // 0x44
    tagBV *liveIn, *liveOut;                      // 0x48, 0x4c
};
struct tagFUNC {
    char pad_0[8];
    tagBLOCK **blocks;                            // 0x08
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
    unsigned short Size() const { return bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 31; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;                              // 0x08
    unsigned char kind, flags;                    // 0x0c, 0x0d
    char pad_e[2];
    TupleType type;                               // 0x10
    int field_14;
    Tuple *prev;                                  // 0x18
    unsigned flags2;                              // 0x1c  0x4000: a last use, or all of a definition
    unsigned short line, field_22;                // 0x20, 0x22
    tagSYM *sym, *reg;                            // 0x24, 0x28
    int field_2c;
    Tuple *src, *dst;                             // 0x30, 0x34
};

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
Tuple *RegFindInSrcList(tagSYM *, Tuple *);
Tuple *RegFindInDstList(tagSYM *, Tuple *);
int ColOprIsPhysreg(Tuple *, tagSYM *);
int UsedAgain(Tuple *);
int RegUsedAgain(Tuple *);
int UsedAgainPhysreg(Tuple *);

// As in spillcosts.cpp and splits2.cpp. The link can drop the unused argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && type.Size() <= 16;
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
        return t->type.Size() < 16;
    default:
        return 0;
    }
}

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    return bv;
}

// The register of an operand, with an assert on the operand's kind. Together with the kind read through a function it is
// why the original has the kind of a definition in al (`mov al, [opr+0xc] / cmp al, 1`).
static __forceinline unsigned char KindOf(Tuple *opr) { return opr->kind; }
static __forceinline tagSYM *RegOf(Tuple *opr)
{
    __assume(opr->kind == 1);
    return opr->reg;
}

// The set of live pseudo-registers is neither filled from the block nor freed: the original has it so.
// @ 0x101b82a0 exact
void __fastcall CorrectDeadBits(tagFUNC *func, GLOBREGLASS_ENUM)
{
    tagBV *live = NewSet();
    tagBV *physical = NewSet();
    tagBV *pseudos = NewSet();
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        if (!(block->flags & 0x80000))
            continue;
        block->flags &= ~0x80000U;
        SbvCopy(live, block->liveOut);
        SbvCopy(physical, block->physOut);
        for (Tuple *t = block->last; t != block->first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (KindOf(dst) != 1)
                    continue;
                tagSYM *reg = RegOf(dst);
                switch (reg->kind) {
                case 1:
                    if (dst->sym->kind == 1)
                        break;
                    if (!RegFindInSrcList(reg, t))
                        dst->flags2 |= 0x4000;
                    else
                        dst->flags2 &= ~0x4000U;
                    if (MscIsTupCopy(t, 0) && ColOprIsPhysreg(t->src, reg) && dst == t->dst)
                        break;
                    SbvClrBit(physical, reg->root->number);
                    break;
                case 2:
                    SbvClrBit(live, reg->number);
                    reg = reg->assigned;
                    if (!reg)
                        break;
                    if (MscIsTupCopy(t, 0) && ColOprIsPhysreg(t->src, reg) && dst == t->dst)
                        break;
                    SbvClrBit(physical, reg->number);
                    break;
                case 3:
                    if (!RegFindInSrcList(reg, t)) {
                        SbvClrBit(pseudos, reg->number);
                        dst->flags2 |= 0x4000;
                    } else {
                        dst->flags2 &= ~0x4000U;
                    }
                    break;
                }
            }
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind == 1) {
                    tagSYM *reg = src->reg;
                    src->prev = 0;
                    switch (reg->kind) {
                    case 1: {
                        if (src->sym->kind == 1)
                            break;
                        Tuple *dst = RegFindInDstList(reg, t);
                        if (dst && dst->sym->kind == 3) {
                            src->flags2 &= ~0x4000U;
                        } else {
                            unsigned long bit = reg->root->number;
                            if (!SbvTestBit(physical, bit) && !UsedAgainPhysreg(src)) {
                                SbvSetBit(physical, bit);
                                src->flags2 &= ~0x200U;
                            } else {
                                src->flags2 |= 0x200;
                            }
                            src->flags2 |= 0x4000;
                        }
                        break;
                    }
                    case 2:
                        if (!SbvTestBit(live, reg->number) && !UsedAgain(src)) {
                            src->flags2 |= 0x4000;
                            SbvSetBit(live, reg->number);
                            if (reg->assigned) {
                                unsigned long bit = reg->assigned->number;
                                if (!SbvTestBit(physical, bit) && !UsedAgainPhysreg(src)) {
                                    SbvSetBit(physical, bit);
                                    src->flags2 &= ~0x200U;
                                } else {
                                    src->flags2 |= 0x200;
                                }
                            }
                        } else {
                            src->flags2 &= ~0x4000U;
                        }
                        break;
                    case 3:
                        if (!SbvTestBit(pseudos, reg->number) && !RegUsedAgain(src)) {
                            SbvSetBit(pseudos, reg->number);
                            src->flags2 |= 0x4000;
                        } else {
                            src->flags2 &= ~0x4000U;
                        }
                        break;
                    }
                } else if (src->kind == 2) {
                    src->prev = 0;
                }
            }
        }
    }
    SbvFree(live);
    SbvFree(physical);
}
