// build: /GS
// Broadcast an SSA value to the type requested by the store chain.
#include <string.h>

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &t) : bits(t.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *parent;
    char field_10[16];
    unsigned long number;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    unsigned ssa;
    Tuple *ud_link;
    int field_1c;
    unsigned short line;
    char field_22[6];
    union { tagSYM *reg; int low; };
    union { int high; int field_2c; };
    Tuple *src;
    Tuple *dst;

    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *InsertSrc1(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    void set_ssa_DefNo(unsigned);
};

struct Chaintbl {
    char field_0[0xa8];
    TupleType vectorType;
    int width;
    int elementSize;
};

struct Use {
    Tuple **operand;
    Tuple *instruction;
};
struct UseList {
    unsigned count;
    int field_4;
    Use *uses;
};
union tagYMMVALTYPE {
    unsigned char bytes[32];
};
struct FunctionInfo {
    char field_0[0x363];
    unsigned char field_363;
};

struct RegBank {
    char field_0[0x384c];
    tagSYM *firstXmm;
};

extern __declspec(thread) RegBank *tls_113f4;
extern __declspec(thread) UseList *tls_114cc;
extern __declspec(thread) FunctionInfo *tls_850;
extern TupleType g_103fa2e4, g_103fa2f0;
extern const unsigned long RegAttrib[];

Tuple *PpSsaFindDef(Tuple *, Tuple **);
int PpSsaIsBroadcast(Tuple *, int);
int MscIsTupCopy(Tuple *, int);
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);
Tuple *MscMakeVectorConstTuple(TupleType, unsigned char *);
void PpSsaTupRemoveSrc(Tuple *, Tuple *);
unsigned long MapOpcode(unsigned long);
tagSYM *RegGetSubReg(tagSYM *, int, int);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
Tuple *PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
int PpSsaIsMemLeaf(Tuple *, long *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
unsigned SsaAddForwardEdge();

// Rebuilding uses can move a new use into the current slot. Advance only if
// the old one is still there. Never redirect the new broadcast's own input.
static __forceinline void redirectUses(Tuple *oldDef, Tuple *newDef, Tuple *except)
{
    unsigned id = oldDef->ssa >> 2;
    for (unsigned i = 0; i < tls_114cc[id].count; ) {
        Tuple **operand = tls_114cc[id].uses[i].operand;
        Tuple *user = tls_114cc[id].uses[i].instruction;
        if (!except || user != except) {
            SsaRemoveAllUses(user);
            (*operand)->ud_link = newDef;
            SsaAddAllUses(user);
        }
        if (tls_114cc[id].uses[i].operand == operand)
            ++i;
    }
}

static __forceinline bool isRegister(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1;
}

static __forceinline Tuple *definition(Tuple *leaf, unsigned char kind)
{
    unsigned mask = 1u << (kind & 31);
    if (!(mask & 6) && !(mask & 0x60))
        return 0;
    if (kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4))
        return 0;
    return leaf->ud_link;
}

static __forceinline void resizeRegister(Tuple *leaf, TupleType type, const int &width)
{
    Tuple::ChangeLeafType(leaf, type);
    leaf->reg = RegGetSubReg(leaf->reg->parent, width * 8, 0);
}

static __forceinline Tuple *broadcastRegister(tagSYM *reg, TupleType type, Tuple *source)
{
    Tuple *leaf = Tuple::MakePhysReg(reg->number, type);
    leaf->set_ssa_DefNo(0);
    leaf->ssa &= ~3u;
    leaf->ud_link = source;
    return leaf;
}

// @ 0x101b4380 open 85% layout: the compiler keeps the rewrite inline instead of splitting off the cold body
Tuple *PpSsaBroadcast(Tuple *t, Chaintbl &chain)
{
    TupleType type = chain.vectorType;
    Tuple *result;
    Tuple *def = PpSsaFindDef(t, &result);
    if (PpSsaIsBroadcast(def, chain.width))
        return result;

    Tuple *src = def->src;
    tagYMMVALTYPE value;
    if (MscIsTupCopy(def, 0)) {
        int size = MscIsFloatOrVectorConstant(src, &value);
        if (size) {
            int width = chain.width;
            bool repeated = false;
            if (size >= width) {
                int stride = chain.elementSize;
                int i = stride;
                for (; i < width; i += stride)
                    if (memcmp(value.bytes + i, value.bytes, stride))
                        break;
                repeated = (i == width);
            }
            if (!repeated) {
                int stride = chain.elementSize;
                for (int i = stride; i < width; i += stride)
                    memcpy(value.bytes + i, value.bytes, stride);
                Tuple *constant = MscMakeVectorConstTuple(type, value.bytes);
                PpSsaTupRemoveSrc(def, src);
                Tuple::InsertSrc1(def, constant);
            }
            def->opcode = MapOpcode(0x13d);
            def->type = type;
            Tuple::ChangeLeafType(def->src, type);
            resizeRegister(result, type, chain.width);
            return result;
        }
    }

    if (def->opcode == 0x52a) {
        Tuple *original = def->src->ud_link;
        def = original->ud_link;
        redirectUses(result, original, 0);
        result = original;
    }

    Tuple *broadcast;
    if (chain.width != 16) {
        if (def->opcode == 0x329) {
            def->opcode = MapOpcode(0x2eb);
            def->type = type;
            resizeRegister(result, type, chain.width);
            return result;
        }

        // A zero shuffle of two uses of one load can broadcast from memory.
        if (def->opcode == 0x3d6) {
            Tuple *a = def->src;
            Tuple *b = a->next;
            Tuple *selector = b->next;
            if (isRegister(a) && isRegister(b)) {
                unsigned char ak = a->kind, bk = b->kind;
                tagSYM *dst = MscGetCorrespondingXMMRegister(def->dst->reg, 0);
                tagSYM *input = MscGetCorrespondingXMMRegister(a->reg, 0);
                unsigned inputIndex = input->parent->number - tls_113f4->firstXmm->number;
                unsigned dstIndex = dst->parent->number - tls_113f4->firstXmm->number;
                if (dstIndex == inputIndex) {
                    Tuple *link = definition(a, ak);
                    if (link && link == definition(b, bk) &&
                        selector->kind == 7 && !(selector->low | selector->high)) {
                        Tuple *load = link->ud_link;
                        if (MscIsTupCopy(load, 0) && PpSsaIsMemLeaf(load->src, 0) &&
                            !PpSsaDefInRange(load->next, def, load->src)) {
                            def->opcode = MapOpcode(0x2ec);
                            def->type = type;
                            resizeRegister(result, type, chain.width);
                            PpSsaTupRemoveSrc(def, selector);
                            PpSsaTupRemoveSrc(def, b);
                            PpSsaTupRemoveSrc(def, a);
                            Tuple::InsertSrc1(def, Tuple::UseLeaf(load->src));
                            return result;
                        }
                    }
                }
            }
        }
        Tuple *reg = broadcastRegister(t->reg->parent, type, result);
        broadcast = Tuple::MakeBinary(0x315, type, reg, reg, reg, Tuple::InsertAfter, def);
        Tuple::AppendSrc(broadcast, Tuple::MakeIntConst(g_103fa2f0, 1));
        Tuple::ChangeLeafType(broadcast->src->next, def->type);
        Tuple *first = broadcast->src;
        first->next->reg = RegGetSubReg(first->next->reg->parent, chain.elementSize * 8, 0);
    } else {
        if (tls_850->field_363 && MscIsTupCopy(def, 0) && def->src->kind != 1 &&
            (def->src->type.bits & 0xfff) == 8) {
            def->opcode = MapOpcode(0x13f);
            def->type = type;
            Tuple::ChangeLeafType(result, type);
            return result;
        }
        tagSYM *xmm = MscGetCorrespondingXMMRegister(t->reg, 0);
        Tuple *reg = broadcastRegister(xmm, type, result);
        if (TupleType::EquivType(type, g_103fa2e4) ||
            ((type.bits & 0x1f000) == 0xc000 && (type.bits & 0xfff) <= 16)) {
            broadcast = Tuple::MakeBinary(0x28d, type, reg, reg, reg, Tuple::InsertAfter, def);
            Tuple::AppendSrc(broadcast, Tuple::MakeIntConst(g_103fa2f0, 0));
        } else {
            broadcast = Tuple::MakeBinary(0x2aa, type, reg, reg, reg, Tuple::InsertAfter, def);
        }
    }

    Tuple *dst = broadcast->dst;
    broadcast->line = def->line;
    broadcast->field_2c = def->field_2c;
    dst->set_ssa_DefNo(SsaAddForwardEdge());
    dst->ssa = (dst->ssa & ~1u) | 2;
    dst->ud_link = broadcast;
    SsaAddAllUses(broadcast);
    redirectUses(result, dst, broadcast);
    return dst;
}
