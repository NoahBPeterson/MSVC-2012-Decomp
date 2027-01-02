// PpSsaIsVectorConstant (ssapeepscommon.obj): the constant a vector operand stands for, when it is one. A symbol leaf
// whose symbol is an xmm or ymm constant (by the operand's size) is one; so is a register or symbol leaf with a use-def
// link whose definition is one of the vector moves (0x13c, 0x13d, 0x326, 0x327) when the source of that definition is
// such a leaf, and a source that could be followed the same way is followed. The constant's value is copied out.
#include "tuple.h"

struct tagSYMBOL;

union tagXMMVALTYPE { unsigned __int64 lanes[2]; };
union tagYMMVALTYPE { unsigned __int64 lanes[4]; };

struct SsaRegister {
    unsigned char pad_0[8];
    unsigned char kind;             // 0x08
    unsigned char pad_9[0x20 - 9];
    unsigned number;                // 0x20: its attribute in RegAttrib
};

struct SymRef {
    unsigned char pad_0[4];
    tagSYMBOL *field_4;             // 0x04
};

extern const unsigned long RegAttrib[];

tagSYMBOL *MscIsXmmConst(tagSYMBOL *symbol, tagXMMVALTYPE *value);
tagSYMBOL *MscIsYmmConst(tagSYMBOL *symbol, tagYMMVALTYPE *value);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);

// @ 0x101ade00 forced 0,1,7,8,9,10,11,12,13,14,15,30,31,17,18,22,25,26,27,28,19,20,21~,23,29/2,3,4,5,6,24,16; frame align pad; reg _def$1 edx
tagSYMBOL *__fastcall PpSsaIsVectorConstant(Tuple *t, tagYMMVALTYPE *value)
{
    for (;;) {
        unsigned size = (unsigned short)t->type.bits & 0xfff;
        if (t->kind == 2) {
            tagSYMBOL *sym = ((SymRef *)t->sym)->field_4;
            if (sym && (size == 0x10 ? MscIsXmmConst(sym, (tagXMMVALTYPE *)value) : MscIsYmmConst(sym, value)))
                return sym;
        }
        if (((1 << t->kind) & 0x66) == 0)
            return 0;
        if (t->kind == 1 && t->reg && ((SsaRegister *)t->reg)->kind == 1 && (RegAttrib[((SsaRegister *)t->reg)->number] & 4))
            return 0;
        if (!t->udLink)
            return 0;
        Tuple *found;
        Tuple *def = PpSsaFindDef(t, &found);
        switch (def->opcode_u32) {
        case 0x13c:
        case 0x13d:
        case 0x326:
        case 0x327:
            break;
        default:
            return 0;
        }
        Tuple *s = def->src;
        if (((1 << s->kind) & 0x66) && !(s->kind == 1 && s->reg && ((SsaRegister *)s->reg)->kind == 1 && (RegAttrib[((SsaRegister *)s->reg)->number] & 4))
            && s->udLink) {
            t = s;
            continue;
        }
        if (def->src->kind == 2) {
            tagSYMBOL *sym = ((SymRef *)def->src->sym)->field_4;
            if (sym)
                return size == 0x10 ? MscIsXmmConst(sym, (tagXMMVALTYPE *)value) : MscIsYmmConst(sym, value);
        }
        return 0;
    }
}
