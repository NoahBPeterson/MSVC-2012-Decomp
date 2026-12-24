// build: /O2
// The renaming of one instruction's operands while a loop is walked: only those nothing else can reach.
#include "accessors.h"
CHECKED_READ(kind)

struct tagSYM;
struct tagBLOCK;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;             // 0x0c: 1 a register, 2 a symbol
    unsigned char flags;
    char field_e[0x18 - 0xe];
    Tuple *ud_link;                 // 0x18
    char field_1c[8];
    tagSYM *sym;                    // 0x24
    union { tagSYM *reg; int hash; };
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    char field_b;
    tagSYMBOL *symbol;              // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
    char field_24[0x20];
    unsigned char field_44;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern const unsigned long RegAttrib[];     // bit 2: a register the compiler does not follow
struct tagOPTRENAME;
enum SSACLASS { SSACLASS_THREE = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_TWO = 2 };
void SsaLoptRenameRval(Tuple *leaf, Tuple *t, tagBLOCK *block, SSACLASS cls);
int SsaOptHshLeaf(Tuple *leaf);
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int hash, tagBLOCK *block);

// The mask in a local, returned by value, keeps the `and`s of the original (docs/codegen.md).
static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsTracked(Tuple *leaf)
{
    return (KindMask(Read_kind(leaf), 6) || KindMask(Read_kind(leaf), 0x60))
        && !(leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4));
}

// Whether the leaf is a temporary or a variable nothing else can reach.
static __forceinline bool IsUnaliased(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || leaf->kind == 2 && (leaf->sym->field_44 & 4);
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *sym = leaf->sym;
    if (sym->symbol->field_10)
        return false;
    // volatile: the original compares the kind in memory each time.
    volatile unsigned char *kind = &sym->kind;
    return (*kind == 4 || *kind == 3 || *kind == 5 || *kind == 6) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

// The same with the kinds in another order, as the original tests them for a destination.
static __forceinline bool IsUnaliasedDst(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || leaf->kind == 2 && (leaf->sym->field_44 & 4);
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *variable = leaf->sym;
    if (variable->symbol->field_10)
        return false;
    // volatile: the original compares the kind in memory each time.
    volatile unsigned char *kind = &variable->kind;
    return (*kind == 3 || *kind == 4 || *kind == 5 || *kind == 6) && (!(variable->field_9 & 2) || !(variable->field_a & 0x80));
}

// @ 0x1005ce30 forced 0,1,2,3,5,6,7,9,14,15,16,17,21,23,24,25,26,28,29,30,32,37,46,48,49,50,51,4,38,39,40,44,45,31~,8~,18,19,20,10,11,12,13,27,33,34,35,36,41,42,43,22~,47; reg sym ecx; reg variable edx
void SsaLoptRenameInstrUnaliased(Tuple *t, tagBLOCK *block, int reads)
{
    if (reads && t->opcode != 0x529) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
            if (IsTracked(leaf) && IsUnaliased(leaf))
                SsaLoptRenameRval(leaf, t, block, SSACLASS_THREE);
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        unsigned char kind = leaf->kind;
        if (IsTracked(leaf) && IsUnaliasedDst(leaf)) {
            if (kind == 7) {
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, leaf, leaf->hash, block);
            } else {
                int hash = SsaOptHshLeaf(leaf);
                leaf->ud_link = t;
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, leaf, hash, block);
            }
        }
    }
}
