// Global rename of a right-hand-side operand, and the choice of the rename stack for an operand.
#include "accessors.h"

struct tagBV;

struct SymScope {
    int field_0[4];                                     // 0x00
    int field_10;                                       // 0x10
};

struct tagSYM {
    int field_0[2];                                     // 0x00
    unsigned char kind;                                 // 0x08
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    unsigned char field_b;                              // 0x0b
    SymScope *field_c;                                  // 0x0c
    int field_10[13];                                   // 0x10
    unsigned char field_44;                             // 0x44
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e[6];                           // 0x0e
    unsigned ssaState : 2;                              // 0x14
    unsigned defNo : 30;                                // 0x14, the number of the definition, 0: none
    Tuple *ud_link;                                     // 0x18
    int field_1c[2];                                    // 0x1c
    tagSYM *sym;                                        // 0x24
};

struct tagBLOCK {
    int field_0[0x27];                                  // 0x00
    tagBV *dominators;                                  // 0x9c, by block number
    int field_a0[6];                                    // 0xa0
    unsigned number;                                    // 0xb8
};

struct tagOPTRENAME {
    int state;                                          // 0x00, 3: killed
    tagBLOCK *block;                                    // 0x04
};

enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern __declspec(thread) int *tls_11488;               // definition number -> hash value
extern __declspec(thread) tagOPTRENAME **tls_11460;     // the rename stacks and which of them are in use:
extern __declspec(thread) tagOPTRENAME **tls_11464;
extern __declspec(thread) tagOPTRENAME **tls_11468;
extern __declspec(thread) tagBV *tls_11474;             // with tls_11464
extern __declspec(thread) tagBV *tls_11478;
extern __declspec(thread) tagBV *tls_1147c;

CHECKED_READ(ssaState)
CHECKED_READ(defNo)
CHECKED_READ(ud_link)

int SsaIgnoreSrcMd(Tuple *a, Tuple *b);
unsigned char FbvTestBit(tagBV *bv, unsigned long bit);
tagOPTRENAME *SsaOptTos(int hash, Tuple *t);
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int hash, tagBLOCK *block);
void SsaOptWireRvalUse(Tuple *leaf, Tuple *instr, int hash, tagBLOCK *block, tagOPTRENAME *top);
void SsaGoptCseWithPhi(tagBLOCK *block, Tuple *instr, Tuple *leaf, tagOPTRENAME *top);

// Whether nothing but its own name can touch the operand: a register, or a scalar whose address nobody takes.
static __forceinline bool IsUnaliased(Tuple *t)
{
    if (!NoCodeGenPass) {
        if (t->kind == 1)
            return true;
        if (t->kind == 2) {
            tagSYM *sym = t->sym;
            if (!sym->field_c->field_10
                && (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6)
                && (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                return true;
        }
    } else {
        if (t->kind == 1)
            return true;
        if (t->kind == 2 && (t->sym->field_44 & 4))
            return true;
    }
    return false;
}


static __forceinline unsigned DefNoOf(Tuple *leaf, Tuple *def)
{
    if (!def)
        return leaf->defNo;
    unsigned defNo = def->defNo;
    if (!defNo)
        defNo = def->ud_link->defNo;
    return defNo;
}

static __forceinline bool HasState2(Tuple *def)
{
    if (!def)
        return false;
    return def->ssaState == 2;
}

// @ 0x1008f070 forced 0,1,6,7,8,12,13,14,15,26,22,27,9,10,11,2,3,4,5/23,24,25,16,17,18,19,20,21~; frame align pad
void SsaGoptRenameRval(tagBLOCK *block, Tuple *instr, Tuple *leaf, int)
{
    if (SsaIgnoreSrcMd(instr, leaf))
        return;
    if (leaf->ud_link && leaf->ud_link->ssaState == 2)
        return;
    unsigned defNo;
    Tuple *def = leaf->ud_link;
    if (def) {
        defNo = def->defNo;
        if (!defNo)
            defNo = def->ud_link->defNo;
    } else {
        defNo = leaf->defNo;
    }
    int hash = tls_11488[defNo];
    tagOPTRENAME *top = SsaOptTos(hash, leaf);
    if (!top || top->state == 3 || !FbvTestBit(block->dominators, top->block->number)) {
        if (!IsUnaliased(leaf))
            SsaOptPushDefRename(instr, SSA_CONTEXT_ONE, leaf, hash, block);
        return;
    }
    SsaOptWireRvalUse(leaf, instr, hash, block, top);
    SsaGoptCseWithPhi(block, instr, leaf, top);
}

// @ 0x1005df70 forced 0,1,17,2,3,8,9,13,14,15,23,24,25,6,10,11,12,22,26,27,28,4,5,16~,18,19,20,21/29,7; counts entry=1000 fill; reg _instr$1 edi; codemotion L21#1 off; codemotion L15#1 off
tagOPTRENAME **SsaObtainStackAndBv(Tuple *instr, Tuple *leaf, tagBV **bvOut)
{
    tagOPTRENAME **stacks;
    tagBV *inUse;
    if (IsUnaliased(leaf)) {
        stacks = tls_11464;
        inUse = tls_11474;
    } else if (leaf->flags & 1) {
        stacks = tls_11468;
        inUse = tls_1147c;
    } else if (leaf->kind == 2 || leaf->kind == 6) {
        stacks = tls_11460;
        inUse = tls_11478;
    } else if (leaf->kind == 5) {
        stacks = tls_11468;
        inUse = tls_1147c;
    } else if (instr->flags & 8) {
        stacks = tls_11460;
        inUse = tls_11478;
    } else {
        stacks = tls_11468;
        inUse = tls_11478;
    }
    *bvOut = inUse;
    return stacks;
}
