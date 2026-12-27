// Renames the operands an instruction reads and writes while a loop is walked.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
extern const unsigned long RegAttrib[];
// Whether the leaf is a register or memory operand, apart from registers that are not tracked.
static __forceinline bool IsTracked(Tuple *leaf)
{
    return (1 << leaf->kind & 0x66)
        && !(leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4));
}
enum SSACLASS { SSA_1 = 1, SSA_2 = 2, SSA_3 = 3 };
struct tagBLOCK;
void SsaLoptRenameRval(Tuple *leaf, Tuple *t, tagBLOCK *block, SSACLASS cls);
void SsaLoptRenameLval(Tuple *leaf, Tuple *t, tagBLOCK *block, int);
void SsaOptRenameOperation(Tuple *t, tagBLOCK *block);
void SsaOptKillReaching(Tuple *t, tagBLOCK *block, SSACLASS cls);
// @ 0x101e5950 forced conv ?SsaOptKillReaching@@YIXPAVTuple@@PAUtagBLOCK@@W4SSACLASS@@@Z dead=1; conv ?SsaLoptRenameLval@@YIXPAVTuple@@0PAUtagBLOCK@@H@Z dead=3
void SsaLoptRenameInstrOperation(Tuple *t, tagBLOCK *block, int reads)
{
    if (reads && t->opcode != 0x529) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
            if (IsTracked(leaf))
                SsaLoptRenameRval(leaf, t, block, SSA_2);
        if (t->kind == 0xc)
            SsaOptRenameOperation(t, block);
        if (t->kind == 0xc || t->kind == 0xe)
            SsaOptKillReaching(t, block, SSA_2);
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
        if (IsTracked(leaf) || t->opcode == 0x529 && leaf->kind == 7)
            SsaLoptRenameLval(leaf, t, block, 0);
}
