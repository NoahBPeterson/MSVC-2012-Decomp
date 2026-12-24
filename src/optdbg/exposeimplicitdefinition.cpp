// Makes the implicit definition of a register visible to the debug info: the destination of a tuple gets the symbol
// tag of the tuple, and its register is narrowed to the alias that holds the symbol.
// A file of its own: the original calls GetNormalizedSym, which is defined with the other generator methods.
struct tagSYM {
    unsigned short number;                          // 0x0: the low 12 bits are the register number
    char field_2[6];
    unsigned char kind;                             // 0x8
    char field_9[3];
    tagSYM *aliases;                                // 0xc: the first alias of a register
    tagSYM *nextAlias;                              // 0x10
    char field_14[4];
    int field_18;
    char field_1c[4];
    unsigned attrib;                                // 0x20: index into RegAttrib
    int offset;                                     // 0x24; for a symbol, its register
    int size;                                       // 0x28
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;                             // 0xc
    char field_d[0x17];
    tagSYM *sym;                                    // 0x24
    tagSYM *reg;                                    // 0x28
    char field_2c[4];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    static tagSYM *__fastcall GetSymbolTag(Tuple *t);
    static Tuple *__fastcall FindRegUseBB(Tuple *t, tagSYM *sym, Tuple **out);
};
int __fastcall MscIsTupCopy(Tuple *t, int);
extern "C" const unsigned long g_10001a40[];       // RegAttrib: one attribute byte every 4 bytes

// The mask written twice keeps the full-width `and` of the original, without a local that would take a stack slot.
static __forceinline int KindMask(unsigned char kind)
{
    if (!((1 << kind) & 0x1e))
        return 0;
    return (1 << kind) & 0x1e;
}

namespace OptDbg {
class CDbgInfoGenerator {
public:
    static tagSYM *__fastcall GetNormalizedSym(tagSYM *sym);
protected:
    void ExposeImplicitDefinition(Tuple *t);
};

// @ 0x101dbd50 forced conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; spill _whole$1; slot _number$1$2682 8; slot tv464 -4
void CDbgInfoGenerator::ExposeImplicitDefinition(Tuple *t)
{
    if (!Tuple::GetSymbolTag(t))
        return;
    Tuple *dst = t->dst;
    if (!dst)
        return;
    tagSYM *tag = Tuple::GetSymbolTag(t);
    if (!KindMask(dst->kind) || dst->sym == tag || dst->kind != 1)
        return;
    tagSYM *reg = dst->reg;
    if (!reg || reg->kind != dst->kind || (((const unsigned char *)g_10001a40)[reg->aliases->attrib * 4] & 2))
        return;
    if (tag->kind == 3 && tag->field_18 == 0 && !(dst->sym->kind == 3 && dst->sym->field_18 == 0)) {
        dst->sym = tag;
        return;
    }
    {   // the block ends the life of use, whose slot is free after it
        Tuple *use;
        use = Tuple::FindRegUseBB(t, reg, &use);
        if (use && MscIsTupCopy(use, 0)) {
            Tuple *useDst = use->dst;
            if (KindMask(useDst->kind) && GetNormalizedSym(useDst->sym) == GetNormalizedSym(tag))
                return;
        }
    }
    dst->sym = tag;
    dst = t->dst;
    if (dst->kind != 1)
        return;
    int number = dst->sym->offset;
    tagSYM *whole = dst->reg;
    int regNumber = whole->number & 0xfff;
    if (number == regNumber)
        return;
    for (tagSYM *alias = whole->aliases; alias; alias = alias->nextAlias) {
        if ((alias->number & 0xfff) != number)
            continue;
        if (number > regNumber) {
            if (alias->size <= whole->size && alias->offset + alias->size >= whole->offset + whole->size) {
                dst->reg = alias;
                return;
            }
        } else if (alias->size == whole->size) {
            dst->reg = alias;
            return;
        }
    }
}
}
