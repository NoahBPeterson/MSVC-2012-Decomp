// What is left to do when the SSA form of a function is done with (ssa_alias.obj).
#include "block.h"
struct RegisterInfo {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9[0x20 - 9];
    unsigned long number;           // 0x20
};

struct tagSYMBOL {
    unsigned char field_0[0x10];
    int field_10;                   // 0x10
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9;          // 0x09
    unsigned char field_a;          // 0x0a
    unsigned char field_b;
    tagSYMBOL *symbol;              // 0x0c
    unsigned char field_10[0x44 - 0x10];
    unsigned char field_44;         // 0x44
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 2 a symbol, 0x17 the entry
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[0x14 - 0xe];
    unsigned long tag;              // 0x14: bits 0 and 1 say what udLink is
    Tuple *udLink;                  // 0x18
    unsigned char field_1c[8];
    tagSYM *sym;                    // 0x24
    RegisterInfo *reg;              // 0x28
    Tuple *parameters;              // 0x2c
    Tuple *src;                     // 0x30
};


struct BlockList {
    unsigned char field_0[4];
    tagBLOCK *head;                 // 0x04
};

struct tagFUNC {
    unsigned char field_0[8];
    BlockList *blocks;              // 0x08
};

class ValidateNoWorkerWrite;
template<class T, class Validate>
class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern const unsigned long RegAttrib[];     // bit 2: a register the compiler does not follow

void SsaPartiallyAvailable(tagFUNC *func, int partial);

static __forceinline int KindIn(Tuple *t, int set)
{
    int mask = 1 << t->kind;
    mask &= set;
    __assume(mask >= 0);
    return mask;
}

static __forceinline bool IsUntrackedRegister(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4);
}

// @ 0x1008e570 forced 0,1,2,3,4,5,9,11,12,42,43,44,45,6,7,8~,13,14,15,16,21,22,23,24,28,20,30,31,32,17,18,19~,10,33,34,36,40,41,29~,35/37,38,39,25,26,27; speed on; shrinkwrap off; prio _t$1 first; reg _t$1 esi; prio _next$1 2; reg _next$1 edi; prio _end$1 3; reg _end$1 ebx; spill _linkAll$1; reg _leaf$1 ecx; reg _block$1 ecx; reg _parameter$1 edx; reg _source$1 eax; cse L38#4 off; cse L38#5 off; cse L32#12 off; cse L32#17 off; cse L32#22 off; reg t536 eax; reg t539 ecx; reg t538 edx; reg t553 ecx; reg t541 ecx
void SsaPostPass(tagFUNC *func, int partial, int linkAll)
{
    SsaPartiallyAvailable(func, partial);
    for (tagBLOCK *block = func->blocks->head; block; block = block->next_4) {
        Tuple *end = block->last;
        Tuple *next;
        for (Tuple *t = block->first->next; t != end; t = next) {
            next = t->next;
            if (t->flags & 1) {
                for (Tuple *source = t->src; source; source = source->next) {
                    if (!((1 << source->kind) & 0x66) || IsUntrackedRegister(source))
                        continue;
                    // volatile: the original reads all four bytes and masks the lowest.
                    unsigned char tag = (unsigned char)*(volatile unsigned long *)&source->tag & 3;
                    if (tag == 1)
                        source->udLink = t;
                }
            } else {
                // volatile, and the assumption: the original reads the kind into a register before it compares it.
                unsigned char kind = *(volatile unsigned char *)&t->kind;
                __assume(kind <= 0x1f);
                if (kind != 0x17)
                    continue;
                if (!linkAll) {
                    for (Tuple *leaf = t->parameters; leaf; leaf = leaf->next) {
                        if (NoCodeGenPass.value) {
                            if (leaf->kind == 1 || leaf->kind == 2 && (leaf->sym->field_44 & 4))
                                leaf->udLink = t;
                        } else if (leaf->kind == 1 ||
                                   leaf->kind == 2 && !leaf->sym->symbol->field_10 &&
                                       (leaf->sym->kind == 5 || leaf->sym->kind == 3 || leaf->sym->kind == 4 ||
                                        leaf->sym->kind == 6) &&
                                       (!(leaf->sym->field_9 & 2) || !(leaf->sym->field_a & 0x80))) {
                            leaf->udLink = t;
                        }
                    }
                } else {
                    for (Tuple *parameter = t->parameters; parameter; parameter = parameter->next) {
                        if ((KindIn(parameter, 6) || KindIn(parameter, 0x60)) && !IsUntrackedRegister(parameter))
                            parameter->udLink = t;
                    }
                }
            }
        }
    }
}
