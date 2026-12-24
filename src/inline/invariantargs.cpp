// InlInvariantArgs (inline.obj): is every argument of a call that sits in a loop the same on each iteration?
// The symbols the arguments read are collected (a fifth one gives up), then every instruction of the loop is checked for
// a store to them, or for a change to memory when an argument is read through a pointer.
// Two more members of Tuple, declared here through the name of a third. In tuple.h they would renumber the temporaries
// of every file that includes it, and forced markers name those (NColSubsumption's `reg t642#1 ebx` stopped proving).
#define QuerySideEffect(arg) \
    QuerySideEffect(arg); \
    static int QueryCallSideEffect(Tuple *call); \
    static Tuple *FindMemRef(Tuple *t, Tuple *use, Tuple **found)
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(info)
CHECKED_READ(dst)

#undef QuerySideEffect
#include "bottomup.h"

struct tagBV;
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// A symbol as this function reads it.
struct InlSym {
    char field_0[8];
    unsigned char kind;                              // 0x8
    InlSym *base;                                    // 0xc   the symbol this one is a part of
    char field_10[8];
    Tuple *definition;                               // 0x18  set when the operand is a single-definition value
    char field_1c[8];
    long size;                                       // 0x24
    long offset;                                     // 0x28
};

struct InlFuncInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;                    // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned : 15;
    unsigned hasSummary : 1;                         // 0x3b bit 15
    char field_3f[0x19];
    InlFuncInfo *info;                               // 0x58
};
#pragma pack(pop)

// The loop, and the chain from a block tuple to it.
struct tagBLOCK {
    tagBLOCK *next;                                  // 0x0
    char field_4[0x18];
    Tuple *first;                                    // 0x1c
    Tuple *end;                                      // 0x20
};

struct InlLoop {
    char field_0[0x14];
    tagBLOCK *header;                                // 0x14
    tagBLOCK *latch;                                 // 0x18
};

struct InlNest {
    char field_0[0xac];
    InlLoop *loop;                                   // 0xac
};

static __forceinline InlSym *symOf(Tuple *t)
{
    return (InlSym *)t->sym;
}

// A register or variable operand (kind 1 or 2) with one definition.
// The mask is kept in a local and returned by value: it gives the original's `and eax, 6`.
static __forceinline int isValueOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool isDefinedValue(Tuple *t)
{
    return isValueOperand(t) && symOf(t)->definition;
}

// Written out for the same reason as isValueOperand.
static __forceinline int hasSummary(tagSYMBOL *s)
{
    int set = s->hasSummary;
    if (!set)
        return 0;
    return set;
}

// Is t one of the two instructions that pass an argument?
static __forceinline bool isArgumentPass(Tuple *t)
{
    return t->opcode == 0x50d || t->opcode == 0x524;
}

// Is what t writes a value with one definition?
static __forceinline bool hasDefinedDst(Tuple *t)
{
    Tuple *dst = t->dst;
    return dst && isDefinedValue(dst);
}

// The __assume keeps the load where it is written.
static __forceinline InlSym *baseOf(InlSym *sym)
{
    __assume(sym != 0);
    return sym->base;
}

// Do two symbols share a byte of the same variable?
static __forceinline bool overlaps(InlSym *a, InlSym *b)
{
    if (baseOf(a) != b->base)
        return false;
    return a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// @ 0x10192070 forced 0,1,9,10,12,13,20,14,121,15,16,17,18,2,3,4,5,6,7,24,8,25,50,26,27,28,29,30,32,33,34,35,36,37,38,39,40,31,41,47,48,49,42,43,44,45,80,53,54,74,75,78,76,77,64,73,90,85,86,114,87,65,66,67,68,69,71,72,88,89,91,46,51,92,22,23,60,61,62,63,106,107,108,93,94,95,115,116,97,98,99,96,100,101,104,110,111,112,113~,55,56,57,58,59,81,21,82,117,118,119,70,102,103,122,52,79,11,19/83,84,105,109,120; speed off; reg _x$1 edi; recalc s1497 off; prio _use$1 first; reg _use$1 esi; slot _block$1 -28; slot _d$1 -12; slot _found$1 -16; copyprop L78 off; counts entry=96000 fill @7=1000 @8=96000 @5=108000 @6=506000 L48#1=82000/1000 L54#1=370000/82000 L54#2=1000/82000 L56#1=370000/1000 L53#1=1000/370000 L10#1=1498000/378000 L16#1=181000/3000 L26#1=118000/52000 L39#1=102000/68000 L39#2=16000/52000 L63#1=38000/382000 L64#1=338000/4655000 L66#1=2069000/2586000 L70#1=48000/2021000 L100#1=1954000/103000 L103#1=97000/298000 @451=2025000 @452=1378000 L123#2=36000/276000 L130#1=1316000/36000 L130#2=36000/1000 L58#1=370000/1000 L71#1=2009000/3362000 L72#1=96000/3266000 L75#1=42000/102000 L74#1=54000/48000 L22#1=11000/1000 L107#1=1000/195000 L109#1=96000/20000 L111#1=30000/6000 L110#1=14000/16000 L123#3=1000/276000 @483=1000 @484=276000 @481=250000 @482=72000 L28#1=1000/52000 L28#2=1000/52000 L29#1=1000/1000 L32#1=1000/1000 L32#2=1000/1000 L22#2=1000/1000 L22#3=1000/1000 L40#1=154000/1000 L43#1=154000/1000 L92#1=1000/24000 L92#2=1000/24000 L92#3=1000/24000 L92#4=24000/1000 L39#3=1000/52000 L39#4=1000/52000 L39#5=1000/52000 L113#1=96000/1000 L83#1=36000/6000 L85#1=1000/36000 L87#1=24000/12000 L28#3=52000/1000 L107#3=1000/99000 L107#4=79000/20000
int __fastcall InlInvariantArgs(Tuple *call)
{
    InlSym *syms[5];
    int count = 0;
    int depth = 0;
    int memoryChanges = 0;
    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
    int argNumber = 0;

    for (Tuple *a = call->src; a; a = a->next) {
        if (!isDefinedValue(a))
            continue;
        Tuple *pass = symOf(a)->definition;
        if (!isArgumentPass(pass))
            continue;
        Tuple *value = pass->src;
        if (Read_kind(value) == 6)
            return 0;
        // A value computed by a call has to be a call without side effects whose own arguments are invariant.
        if (isDefinedValue(value)) {
            if (Read_kind(symOf(value)->definition) != 0xe
                || Tuple::QueryCallSideEffect(symOf(value)->definition)
                || !InlInvariantArgs(symOf(value)->definition))
                return 0;
        }
        // An address the callee may write through: it must not also be read through.
        if (Read_kind(value) == 3) {
            if (!callee || !Read_info(callee)->bottomUp.get_ipKillDerefParamsBv()
                || SbvTestBit(Read_info(callee)->bottomUp.get_ipKillDerefParamsBv(), argNumber)) {
                if (symOf(value)->kind == 7)
                    return 0;
                if (!Read_info(callee)->bottomUp.get_ipRefDerefParamsBv()
                    || SbvTestBit(Read_info(callee)->bottomUp.get_ipRefDerefParamsBv(), argNumber))
                    return 0;
            }
        }
        if (Read_kind(value) == 2
            || (Read_kind(value) == 3
                && (!callee || !Read_info(callee)->bottomUp.get_ipRefDerefParamsBv()
                    || SbvTestBit(Read_info(callee)->bottomUp.get_ipRefDerefParamsBv(), argNumber)))) {
            if (symOf(value)->kind == 7)
                return 0;
            syms[count++] = symOf(value);
            if (count >= 5)
                return 0;
        }
        ++argNumber;
    }
    if (!count)
        return 1;

    // Walk back to the start of the block the call is in, outside any region opened before it.
    Tuple *start;
    for (start = call; start; start = start->prev) {
        if (Read_kind(start) == KIND_BLOCK && !depth)
            break;
        if (start->opcode == 0x5a3)
            ++depth;
        else if (start->opcode == 0x5a4)
            --depth;
    }

    InlLoop *loop = ((InlNest *)start->field_28)->loop;
    for (tagBLOCK *block = loop->header; block != loop->latch->next; block = block->next) {
        for (Tuple *t = block->first->next; t != block->end; t = t->next) {
            Tuple *d;                                    // shared by the two walks below, as its stack slot shows
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;

            // Uses of the addresses that were collected.
            if (!memoryChanges) {
                for (Tuple *s = t->src; s; s = s->next) {
                    if (Read_kind(s) != 3)
                        continue;
                    for (int i = 0; i < count; ++i) {
                        if (syms[i]->base != symOf(s)->base)
                            continue;
                        Tuple *use = 0;
                        Tuple *found = use;
                        Tuple *x = t;
                        while (hasDefinedDst(x)) {
                            x = Tuple::FindUse(x, &found);
                            use = found;
                            if (Read_kind(x) == 0xe)
                                break;
                            if (use->operandFlags & 0x80) {
                                Tuple::FindMemRef(x, use, &d);
                                if (d == Read_dst(x))
                                    return 0;
                                break;
                            }
                        }
                        if (Read_kind(x) == 0xe || (x->dst && (!use || !(use->operandFlags & 0x80))))
                            memoryChanges = 1;
                        break;
                    }
                }
            }

            // A call in the loop that may change what an address argument points to.
            if (Read_kind(t) == 0xe) {
                int number = 0;
                tagSYMBOL *other = Tuple::GetCallFeSym(t);
                for (Tuple *a = t->src; a; a = a->next) {
                    if (!isDefinedValue(a) || !isArgumentPass(symOf(a)->definition))
                        continue;
                    if (!other || !hasSummary(other) || !Read_info(other)->bottomUp.get_ipKillDerefParamsBv()
                        || SbvTestBit(Read_info(other)->bottomUp.get_ipKillDerefParamsBv(), number)) {
                        Tuple *value = symOf(a)->definition->src;
                        if (Read_kind(value) == 3) {
                            for (int i = 0; i < count; ++i)
                                if (symOf(value)->base == syms[i]->base)
                                    return 0;
                        } else if (memoryChanges) {
                            return 0;
                        }
                    }
                    ++number;
                }
            }

            // Stores to the collected variables.
            for (d = t->dst; d; d = d->next) {
                if (!isDefinedValue(d) && Read_kind(d) == 2 && symOf(d)->kind != 7) {
                    InlSym *sym = symOf(d);              // not used, but it decides the registers of the loop below
                    for (int i = 0; i < count; ++i) {
                        if (overlaps(syms[i], symOf(d)))
                            return 0;
                    }
                }
                if (Read_kind(d) == 6 && memoryChanges)
                    return 0;
            }
        }
    }
    return 1;
}
