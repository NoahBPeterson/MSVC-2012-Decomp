struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    char field_10[0x10];
    unsigned number;
    char field_24[0x64 - 0x24];
};

enum TyBaseType { TY_NONE, TY_BASE_MAX = 31 };
enum TyFEAlign { TY_ALIGN };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
    unsigned short Size() const { return bits & 0xfff; }
    TyBaseType Base() const { return (TyBaseType)((bits >> 12) & 31); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    char field_1c[0xc];
    tagSYM *reg;
    unsigned field_2c;
    Tuple *src;
    Tuple *dst;
};

extern __declspec(thread) tagSYM *tls_113f4;
struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;
void SsaRemoveUse(unsigned id, Tuple **link);
void PpSsaTupRemove(Tuple *instruction);
void SsaAddUse(unsigned id, Tuple **link, Tuple *instruction);
tagSYM *RegGetSubReg(tagSYM *root, int width, int offset);
Tuple *SzoRetypeLeaf(Tuple *leaf, TupleType type, int flags);

// @ 0x1019b320 forced 0,1,2,6,7,15,3,4,8,9,10,12,13,14,11,5; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _t$1 edi; reg _dst$1 ebx; reg _i$1 ebx; reg _number$1 edi; reg t426 ecx
int PpSsaExtendByteToWord(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    TupleType wider;                // assigned, not constructed: its value stays in a register over the calls
    wider = TupleType(dst->type.Base(), 4);
    t->type = wider;
    unsigned number = dst->reg->root->number;
    dst->reg = RegGetSubReg(&tls_113f4[number], 32, 0);
    SzoRetypeLeaf(t->dst, wider, 0);

    unsigned id = t->dst->field_14 >> 2;
    SsaDefUses *uses = &tls_114cc[id];
    unsigned count = uses->count;
    for (unsigned i = 0; i < count; ++i) {
        Tuple *u = uses->list[i].instruction;
        if (u->opcode != 0x52a || *uses->list[i].link != u->src || u->field_2c != t->field_2c)
            continue;
        // Move every user before removing the redundant instruction.
        unsigned uid = u->dst->field_14 >> 2;
        for (unsigned j = 0; j < tls_114cc[uid].count; ) {
            SsaUse target = tls_114cc[uid].list[j];
            SsaRemoveUse(uid, target.link);
            (*target.link)->prev = t->dst;
            SsaAddUse(id, target.link, target.instruction);
            if (tls_114cc[uid].list[j].link == target.link)
                ++j;
        }
        PpSsaTupRemove(u);
        break;
    }
    *out = t;
    return 1;
}
