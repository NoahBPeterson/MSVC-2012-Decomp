// Can `iv op constant` be folded into the address mode that uses it? And if so, do it.
#include "accessors.h"

struct tagGOPTLIST;

struct tagSYM {
    char field_0[0x60];
    tagGOPTLIST *uses;              // 0x60
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;
    unsigned short field_e;
    int type;
    int field_14;
    Tuple *prev;                    // 0x18
    union {
        unsigned operandFlags;      // 0x1c  (0x80 marks an operand of an address mode)
        unsigned scale : 4;         //       (of an address mode: the index is shifted by this)
    };
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    union {
        __int64 value;              // 0x28  (an integer constant)
        struct {
            int field_28;
            tagSYM *dataSym;        // 0x2c  (an address mode: the variable whose address it adds)
        };
    };
    Tuple *src;                     // 0x30  (an address mode: the base)
    Tuple *dst;                     // 0x34  (an address mode: the index)
    int offset;                     // 0x38

    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
};

unsigned long MapOpcode(unsigned long op);
tagGOPTLIST *GoptListAddUnique(tagGOPTLIST *list, Tuple *t);

enum {
    OP_ADD = 0x52c,
    OP_MUL = 0x52e,
    EA_BASE = 0x4fe,                // [base + offset]
    EA_BASE_INDEX = 0x4ff,          // [base + index * scale + offset]
    EA_INDEX = 0x501,               // [index * scale + offset]
};

enum { KIND_ADDRESS = 3, KIND_INTCONST = 7 };

// c2 reads these again where a plain read would be kept (accessors.h); with ScaleShift between the two factors the
// upper half of the constant is stored and never read, as in the original.
CHECKED_READ(kind)
CHECKED_READ(value)

// The mask is kept in a local and returned by value: the original has `and`, not `test` (docs/codegen.md).
static __forceinline int IsSymLeaf(Tuple *leaf)
{
    int mask = (1 << Read_kind(leaf)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned ScaleShift(Tuple *mem)
{
    __assume(mem != 0);
    return mem->scale;
}

static __forceinline void AddUse(Tuple *leaf, Tuple *instr)
{
    tagSYM *sym = leaf->sym;
    sym->uses = GoptListAddUnique(sym->uses, instr);
}

// `use` is the operand of the address mode `mem` in `instr` that stands for `iv op rc`. Without `doIt` it only answers.
// @ 0x101a07c0 forced 0,29,30,37,38,39,33,34,35,36,63,1,2,14,15,16,18,22,23,25,27,28,31,32,19,20,21,45,46,47,48,49,50,51,52,55,56,57,58,59,61,40,41,42,43,44,26,53,54~,60,3,8,62,4,5,6,7,9,10,11,12,13/17,24; prio _combined$1 1; prio _rc$1 2; reg _rc$1 esi; reg s770 ecx; recalcload _useSym$1 off; cse L80#2 off; reg _use$3#2 eax
unsigned char LoptFoldIntoAddressMode(Tuple *instr, Tuple *mem, Tuple *use, unsigned long op, Tuple *iv, Tuple *rc,
                                      unsigned char doIt)
{
    switch (mem->opcode) {
    case EA_BASE:
        if (op == OP_ADD) {
            if (IsSymLeaf(rc)) {
                if (doIt) {
                    Tuple::ReplaceSrc(instr, use, rc);
                    Tuple *index = Tuple::AppendSrc(instr, iv);
                    mem->dst = index;
                    index->operandFlags |= 0x80;
                    mem->opcode = MapOpcode(EA_BASE_INDEX);
                    AddUse(index, instr);
                }
                return 1;
            }
            if (Read_kind(rc) == KIND_INTCONST) {
                if (doIt) {
                    Tuple::ReplaceSrc(instr, use, iv);
                    mem->offset += (int)Read_value(rc);
                    AddUse(iv, instr);
                }
                return 1;
            }
            if (Read_kind(rc) == KIND_ADDRESS && !mem->dataSym) {
                if (doIt) {
                    Tuple::ReplaceSrc(instr, use, iv);
                    mem->dataSym = rc->sym;
                    AddUse(iv, instr);
                }
                return 1;
            }
        } else if (op == OP_MUL) {
            if (Read_kind(rc) == KIND_INTCONST
                && (Read_value(rc) == 1 || Read_value(rc) == 2 || Read_value(rc) == 4 || Read_value(rc) == 8)) {
                if (doIt) {
                    Tuple::ReplaceSrc(instr, use, iv);
                    __int64 shift = Read_value(rc) < 8 ? Read_value(rc) >> 1 : 3;
                    mem->scale = (unsigned char)shift;
                    mem->opcode = MapOpcode(EA_INDEX);
                    mem->dst = mem->src;
                    mem->src = 0;
                    AddUse(iv, instr);
                }
                return 1;
            }
        }
        break;

    case EA_BASE_INDEX:
        if (op == OP_ADD) {
            if (Read_kind(rc) == KIND_INTCONST) {
                if (doIt) {
                    int scale = 1;
                    if (mem->dst->sym == use->sym)
                        scale = 1 << mem->scale;
                    Tuple::ReplaceSrc(instr, use, iv);
                    mem->offset += (int)Read_value(rc) * scale;
                    AddUse(iv, instr);
                }
                return 1;
            }
            if (Read_kind(rc) == KIND_ADDRESS && !mem->dataSym && !(mem->dst->sym == use->sym && mem->scale)) {
                if (doIt) {
                    Tuple::ReplaceSrc(instr, use, iv);
                    mem->dataSym = rc->sym;
                    AddUse(iv, instr);
                }
                return 1;
            }
        } else if (op == OP_MUL) {
            if (Read_kind(rc) == KIND_INTCONST) {
                // Only the index can be scaled: a base has to change places with an index that is not scaled yet.
                tagSYM *useSym = use->sym;
                Tuple *base = mem->src;
                if (useSym == base->sym && mem->scale)
                    break;
                int combined = (int)(Read_value(rc) * ((__int64)1 << ScaleShift(mem)));
                if (combined == 8 || combined == 4 || combined == 2 || combined == 1) {
                    if (doIt) {
                        if (useSym == base->sym) {
                            mem->src = mem->dst;
                            mem->dst = base;
                        }
                        Tuple::ReplaceSrc(instr, use, iv);
                        mem->scale = (unsigned char)(combined < 8 ? combined >> 1 : 3);
                        AddUse(iv, instr);
                    }
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
