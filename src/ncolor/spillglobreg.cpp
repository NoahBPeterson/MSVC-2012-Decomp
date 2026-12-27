// build: ltcg
// Putting a global register back into memory over the part of the function it was given.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(field_28)

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c
};
struct tagSYM {
    int field_0;
    tagSYM *value;                                  // 0x4, what the register holds
    char pad_8[0x24];
    tagBLOCK *firstBlock;                           // 0x2c
    tagBLOCK *lastBlock;                            // 0x30
};
enum { KIND_6 = 6, OP_ENTER = 0x518, OP_EXIT = 0x519 };

void LoLegalize(Tuple *);
Tuple *CmdInsertExit(tagSYM *, tagSYM *, Tuple *);
void NColSpillGlobregInInstr(tagFUNC *, Tuple *, tagSYM *, Tuple *);
void NColAddGlobregLoadStores(tagFUNC *, Tuple *, tagSYM *, Tuple *);

static __forceinline int IsReg(Tuple *o, tagSYM *reg) { return o->kind == KIND_REG && o->reg == reg; }

// `alone`: no later instruction reads the register before it is written again, so this one works on memory directly.
// Otherwise the register stays, with a load in front of the instruction or a store behind it.
static __forceinline void SpillInstr(tagFUNC *func, Tuple *t, tagSYM *reg, Tuple *home, int alone)
{
    if (alone) {
        NColSpillGlobregInInstr(func, t, reg, home);
        LoLegalize(t);
    } else {
        NColAddGlobregLoadStores(func, t, reg, home);
    }
}

// Walks the instructions from the first to the end of the last block the register was given. `pending` is the
// first instruction of a run that uses it: it is rewritten at the next definition, at a label, at the register's own
// load, and at the end, when it is known whether anything else in the run read the register. Returns 0 when something
// did, so that the register is still needed for part of the way.
// @ 0x10186460 forced 0,3,4,5,6,7,8,9,12,13,14,18,19,20,21,17,22,23,24,25,26,27,28,29,30,31,32,33,46,47,51,52,53,54,10,11,41,42,43,44,2,49,50,15,16,34,35,45,37,38,55,39,40,56,48,36,1/57,58; speed off; frame align on; counts entry=7137 fill L2#1=100/7037 L13#1=27946/141445 L14#1=138352/3093 L15#1=3049/44 L17#1=117318/21034 L18#1=12098/8936 L19#1=8936/0 L22#1=8918/18 L28#1=3103/114215 L29#1=61398/143788 L31#1=20/7168 L39#1=117318/137861 L41#1=34/10 L44#1=22/12 L45#1=12/0 L50#1=12/6 L63#1=22802/5144 L64#1=5088/56 L68#1=4512/18290 L68#2=0/18290 L69#1=11153/7137 L71#1=4016/7137 L76#1=33/7104; reg _src$1 ecx; recalc k1#2 off; recalc k1#1 off; ftail L44#1 off; reg k0 eax; prio k0 last; recalc k0#2 off; order 14 3 < 1
int NColSpillGlobreg(tagFUNC *func, tagSYM *reg)
{
    if (!reg->firstBlock)
        return 0;
    tagBLOCK *lastBlock = reg->lastBlock;
    Tuple *t = reg->firstBlock->first;
    int inLastBlock = 0;
    int result = 1;
    int alone = 0;
    Tuple *pending = 0;
    Tuple *home = 0;
    for (;;) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            if (t->opcode == OP_EXIT) {
                if (t->src->reg == reg)
                    Tuple::Remove(t, 0);
            } else if (t->opcode == OP_ENTER) {
                if (t->dst->reg == reg) {
                    if (t->src->kind == KIND_6)
                        home = Tuple::Copy(t->src, MEMPOOL_DEFAULT);
                    Tuple::Remove(t, 0);
                    if (pending) {
                        SpillInstr(func, pending, reg, home, alone);
                        pending = 0;
                    }
                }
            } else {
                for (Tuple *src = t->src; src; src = src->next) {
                    if (IsReg(src, reg)) {
                        alone = 0;
                        if (!pending) {
                            pending = t;
                            alone = 1;
                        } else {
                            result = 0;
                        }
                    }
                }
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (IsReg(dst, reg)) {
                        if (!pending) {
                            pending = t;
                            alone = 1;
                        } else if (pending != t) {
                            if (dst->sym != reg->value) {
                                alone = 0;
                                result = 0;
                                CmdInsertExit(reg->value, reg, t);
                            } else {
                                if (alone) {
                                    NColSpillGlobregInInstr(func, pending, reg, home);
                                    LoLegalize(pending);
                                } else {
                                    NColAddGlobregLoadStores(func, pending, reg, home);
                                    alone = 1;
                                }
                                pending = t;
                            }
                        }
                    }
                }
            }
        } else if (t->kind == KIND_LABEL) {
            if (pending) {
                SpillInstr(func, pending, reg, home, alone);
                pending = 0;
            }
        } else if (t->kind == KIND_BLOCK && Read_field_28(t)) {
            if (inLastBlock)
                break;
            if ((tagBLOCK *)Read_field_28(t) == lastBlock)
                inLastBlock = 1;
        }
        t = next;
    }
    if (pending)
        SpillInstr(func, pending, reg, home, alone);
    return result;
}

// Here for the link to see that the second argument is not read (the original's call does not set it); the function
// itself is in tuple/list_edits.cpp.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}
