// What a use costs when the definition of a spilled candidate is put into the instruction itself: extra bytes of code,
// or NoFold when it cannot be done. The definition is an address computation, a constant, an address or a load.
// build: ltcg /GS
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(kind)

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    tagSYM *base; // the symbol whose storage this one shares
    char field_10[0x14];
    int size;
    int offset;
    char field_2c[4];
    unsigned char alignment;
};
struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;
};
struct Module {
    char field_0[0x398];
    unsigned flags;
};

struct CompilerState {
    char pad_8[0x848];
    Module *module;                       // 0x850
    char pad_854[0xdccc - 0x854];
    tagFUNC *func;                        // 0xdccc
    char pad_dcd0[0x38];
    int favorSpeed;                       // 0xdd08
    char pad_dd0c[0x1073c - 0xdd0c];
    int field_1073c;
};
struct ThreadBlock {
    int field_0[2];
    CompilerState state;
};
__declspec(thread) ThreadBlock tls_0;

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

union tagYMMVALTYPE {
    unsigned char bytes[32];
    unsigned __int64 lanes[4];
};
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);

// Callees with bodies, for the link: which registers they leave alone and which arguments they do not use.
// As in src/misc/vectorzero.cpp.
__declspec(noinline) int MscIsVectorZero(tagYMMVALTYPE value, int size)
{
    struct { tagYMMVALTYPE value; int pad; } data;
    data.value = value;
    do {
        if (data.value.bytes[--size])
            return 0;
    } while (size > 0);
    return 1;
}

int NColMdCanReplaceCandWithMem(Tuple *, tagSYM *);
int MscCheckSymAlignmentConstraint(unsigned long op, tagSYM *sym, unsigned char alignment);
__declspec(noinline) int NColMdCanReplaceCandWithMemWithAlignment(Tuple *t, tagSYM *sym, int alignment)
{
    int result = NColMdCanReplaceCandWithMem(t, sym);
    if (result)
        result = MscCheckSymAlignmentConstraint(t->opcode, sym, alignment);
    return result;
}

Tuple *NColInstrContainsImmed(Tuple *, Tuple *);
unsigned __fastcall MdmOprEncodeCost(Tuple *);

enum { NoFold = 0x7fffffff };

// The base type and the size, read in place: with a profile the member functions of the class would be called.
static __forceinline unsigned BaseTypeOf(const TupleType &type)
{
    return (type.bits >> 12) & 0x1f;
}

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

// The value of an integer constant (kind 7).
static __forceinline const __int64 &ValueOf(Tuple *constant)
{
    return *(const __int64 *)&constant->field_28;
}

// The option through the address of the state, as a checked accessor gives it.
static __forceinline int FavorSpeed()
{
    CompilerState *state = &tls_0.state;
    __assume(state != 0);
    return state->favorSpeed;
}

// The bit of the operand's kind when the set has it, else 0. (`return mask` alone tests without the `and`.)
static __forceinline unsigned KindMask(unsigned char kind, unsigned set)
{
    unsigned mask = (1u << kind) & set;
    return mask ? mask : 0;
}

// Is the operand a constant? A kind is a bit number of KindMask's sets, so it is below 32.
static __forceinline bool IsConst(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    return kind == 7;
}

// Tests that stand in several places. They are macros because the profile has numbers of its own for each place.
#define IS_CANDIDATE(reg) ((reg)->sym->base == candidate)
#define FITS_BYTE(value) ((value) >= -0x80 && (value) <= 0x7f)
#define FITS_LONG(value) ((value) <= 0x7fffffff && (value) >= -0x80000000LL)
#define SIZE(type) ((unsigned short)(type).bits & 0xfff)
#define SCALE(op) ((op)->operandFlags & 0xf)
// A vector of at most 16 bytes.
#define IS_VECTOR_TYPE(type)                                                                                          \
    (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||                              \
     TupleType::EquivType(type, g_103e7368) || (BaseTypeOf(type) == 12 && SizeOf(type) <= 16) ||                      \
     (BaseTypeOf(type) == 13 && SizeOf(type) <= 16) || (BaseTypeOf(type) == 14 && SizeOf(type) <= 16))

__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base &&
                             (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned different = a.bits ^ b.bits;
    return ((different & 0xfff) | (different >> 12)) == 0;
}

// Stands in for src/ncolormd/canreplacewithimmed.cpp, whose lists of opcodes are left out: the link sees that it leaves
// edx alone.
__declspec(noinline) int __fastcall NColCanReplaceCandWithImmed(Tuple *t, tagSYM *candidate)
{
    for (Tuple *s = t->src; s; s = s->next)
        if (s->kind == KIND_REG && IS_CANDIDATE(s) && (s->operandFlags & 0x80))
            return 0;
    return 1;
}

// As in src/ncolor/replacewithmem.cpp: the link sees that the copy test ignores its second argument.
__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!IS_VECTOR_TYPE(t->src->type) || !IS_VECTOR_TYPE(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return SIZE(t->type) < 16;
    default:
        return 0;
    }
}

// @ 0x100cb140 forced 0,1,2,3,4,199,6,58,59,60,61,76,63,7,40,8,9,10,11,12,13,14,15,19,20,21,23,24,25,26,27,111,28,29,30,31,32,207,33,34,35,36,37,53,54,55,56,57,39,46,89,47,49,50,51,52,103,104,105,106,156,72,41,42,65,66,67,80,81,82,43,44,45,73,74,75,70,71,77,78,79,96,97,16,17,18,38,64,84,154,85,86,87,5,191,192,193,195,197,198~,91,90,98,99,100,101,102,158,159,160,179,180,181,183,184,185,186,187,188,189,69,22,92,93,112,94,113,114,115,116,153~,206~,117,126,127,128,95,118,119,120,121,122,123,124,125,155~,129,130,131,148,149,157,83,68,48~,88~,190,161,152,194,62,162,109,110~,196/163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,182,200,201,202,203,204,205,107,134,135,143,144,151,136,139,108,132,137,140,141,142,150,145,133,138,146,147; speed off; frame align on; cse L160#2 off; spill t1235; prio _terms$1 first; reg _terms$1 ebx; reg _def$GSCopy$1#2 ecx; counts entry=154673 fill @1=66231 @2=88442 @5=51474 @6=36968 @37=51748 @38=5 @65=0 @66=9501 @149=49417 @150=2057 @153=147 @154=1910 @161=1360 @162=550 @165=4 @166=592 @169=537 @170=55 @173=9 @174=46 @177=0 @178=546 @185=3609 @186=17312 @189=49254 @190=2261 @201=49044 @202=210 @209=5 @210=0 @257=48881 @258=536 @273=534 @274=0 @289=0 @290=49215 @297=49251 @298=0 @377=41973 @378=6900 @381=716 @382=41257 @385=0 @386=41257 @401=10313 @402=26655 @405=35261 @406=125 @417=0 @418=8954 @457=0 @458=35261 @461=53 @462=35208 @465=34905 @466=303 @471=0 @472=51753 @473=29718 @474=43690 @477=41617 @478=2073 @481=11 @482=31780 @485=31359 @486=421 @509=49147 @510=2606 @513=2069 @514=537 @517=537 @518=9 @533=42231 @534=9522 @537=51733 @538=20 @541=11 @542=51742 @545=51221 @546=521 @549=541 @550=0 @557=49147 @558=2606 @561=537 @562=2069 @565=0 @566=1507 @569=304 @570=1203 @573=677 @574=526 @577=51515 @578=0 @581=30594 @582=20921 @585=3609 @586=17312 @589=17312 @590=0 @593=534 @594=2 @601=41981 @602=6900 @605=0 @606=6900 @617=15716 @618=1485 @621=1485 @622=0 bi@165.0=0:0:0
int NColMdNoFoldBenefit(Tuple *t, Tuple *def, tagSYM *candidate, unsigned char extra)
{
    if (def->opcode != 0x114) {
        Tuple *op = def->src;
        unsigned char kind = op->kind;
        if (kind == 7) {
            if (SizeOf(op->type) > 4 && (ValueOf(op) > 0x7fffffff || ValueOf(op) < -0x80000000LL))
                return NoFold;
            if (!NColCanReplaceCandWithImmed(t, candidate))
                return NoFold;
            if (!(tls_0.state.module->flags & 0x40) && SizeOf(def->type) != 2 &&
                SizeOf(Tuple::FindSrcSym(t, candidate)->type) == 2)
                return NoFold;
            if (tls_0.state.favorSpeed) {
                if (SizeOf(t->type) >= 4 && !ValueOf(op) && t->opcode == 0x13b && t->dst->kind != KIND_REG)
                    return 1;
                return 0;
            }
            if (!ValueOf(op)) {
                if (t->opcode == 0x13b)
                    return t->dst->kind != KIND_REG;
                if (t->opcode == 0x32)
                    return t->src->kind != KIND_REG;
                return 1;
            }
            if (t->opcode == 0x13b)
                return SizeOf(t->type) - 1;
            if (FITS_BYTE(ValueOf(op)))
                return 1;
            return SizeOf(t->type);
        }

        if (KindMask(kind, 0x18)) {
            if (kind == 3 && (Tuple::FindSrcSym(t, candidate)->operandFlags & 0x80)) {
                Tuple *s; // a variable of its own: `mem` is tested for null again after the search
                for (s = t->src; s; s = s->next)
                    if (s->kind == 6 || s->kind == 5)
                        break;
                Tuple *mem = s;
                if (mem) {
                    if (mem->kind == 5)
                        return NoFold;
                } else {
                    mem = t->dst;
                }
                if (mem->opcode != 0x4fe || mem->indirectSym || mem->field_38 < 0)
                    return NoFold;
                return 0;
            }
            if (SizeOf(t->type) != 8 || t->dst->kind != KIND_REG || t->opcode != 0x13b || t->src->kind != KIND_REG ||
                t->src->sym != candidate)
                return NoFold;
            if (!tls_0.state.favorSpeed)
                return 4;
            if (Read_kind(t->dst) == KIND_REG && t->dst->reg && t->dst->reg->kind == 1)
                return 0;
            if (kind == 3 && (!op->sym->symbol || !(op->sym->symbol->flags & 0x400)))
                return 1;
            return 0;
        }

        tagYMMVALTYPE value;
        if (MscIsFloatOrVectorConstant(op, &value)) {
            if (!NColMdCanReplaceCandWithMemWithAlignment(t, candidate, op->sym->alignment))
                return NoFold;
            if (MscIsVectorZero(value, SIZE(op->type)))
                return MscIsTupCopy(t, 0) ? 0 : 5;
            return tls_0.state.favorSpeed ? 1 : 4;
        }

        kind = op->kind;
        if ((kind == 6 || IS_VECTOR_TYPE(t->src->type)) && SizeOf(t->src->type) > SizeOf(op->type))
            return NoFold;
        int alignment;
        if (kind == 2)
            alignment = op->sym->alignment;
        else if (op->opcode == 0x504 || !op->src || IsConst(op->src))
            alignment = 1;
        else
            alignment = (unsigned char)op->field_3c;
        if (!NColMdCanReplaceCandWithMemWithAlignment(t, candidate, alignment))
            return NoFold;
        if (kind == 2 && op->sym->base->size < candidate->size)
            return NoFold;
        if (FavorSpeed())
            return 1;
        int cost = MdmOprEncodeCost(op);
        if (t->opcode == 0x32) {
            Tuple *constant = NColInstrContainsImmed(t, op);
            if (constant && constant->kind == 7 && !ValueOf(constant))
                cost++;
        }
        return cost;
    }

    // An address computation goes into the memory operand that uses the candidate as base or index: at most two
    // registers, one scale, one symbol and a signed 32-bit offset.
    for (Tuple *s = t->src; s; s = s->next)
        if (Read_kind(s) == KIND_REG && IS_CANDIDATE(s) && !(s->operandFlags & 0x80))
            return NoFold;
    Tuple *mem;
    for (mem = t->src; mem; mem = mem->next)
        if ((mem->kind == 6 || mem->kind == 5) &&
            ((mem->src && IS_CANDIDATE(mem->src)) || (mem->dst && IS_CANDIDATE(mem->dst))))
            break;
    if (!mem)
        mem = t->dst;

    int uses = 0;
    if (mem->src && IS_CANDIDATE(mem->src))
        uses++;
    if (mem->dst && IS_CANDIDATE(mem->dst))
        uses++;
    Tuple *address = def->src;
    if (uses > 1 && (SCALE(address) || address->indirectSym))
        return NoFold;

    int terms = address->src != 0;
    if (address->dst)
        terms++;
    if (address->opcode == 0x500)
        terms++;
    int others; // the registers and the symbol the memory operand keeps
    if (mem->src) {
        if (!IS_CANDIDATE(mem->src)) {
            others = 1;
        } else {
            if (SCALE(address) && uses > 1)
                return NoFold;
            others = 0;
        }
    } else {
        others = 0;
    }
    if (mem->dst) {
        if (!IS_CANDIDATE(mem->dst))
            others++;
        else if (SCALE(mem) && (terms > 1 || address->indirectSym))
            return NoFold;
    }
    if (mem->opcode == 0x500)
        others++;
    if (extra && ((tls_0.state.func->flags & 0x80) || tls_0.state.field_1073c == 1))
        extra = 0;
    if (terms * uses + (extra ? 1 : 0) + others > 2)
        return NoFold;
    if (SCALE(mem) && SCALE(address))
        return NoFold;
    if (mem->indirectSym && address->indirectSym)
        return NoFold;

    __int64 offset = mem->field_38;
    if (!FITS_LONG(def->src->field_38 + offset))
        return NoFold;
    if (FavorSpeed())
        return 0;

    // The first register replaces the candidate's. Then the displacement: what it costs more in the new operand.
    int cost = terms - 1;
    int result;
    if (def->src->indirectSym && def->src->opcode != 0x500) {
        if (!mem->field_38)
            result = cost + 4;
        else if (FITS_BYTE(mem->field_38))
            result = cost + 3;
        else
            return cost;
    } else if (def->src->field_38) {
        if (!mem->field_38) {
            if (FITS_BYTE(def->src->field_38))
                result = cost + 1;
            else
                result = cost + 4;
        } else if (FITS_BYTE(mem->field_38) && (unsigned)(def->src->field_38 + 0x80 + mem->field_38) > 0xff)
            result = cost + 3;
        else
            return cost;
    } else {
        return cost;
    }
    return result;
}
