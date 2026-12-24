// build: ltcg /O2 /Oy /GS
// Immediate candidates in the machine-dependent part of global allocation.
#include "tuple.h"

struct tagSYM {
    TupleType type;
    char pad_4[4];
    unsigned char kind;
    char pad_9[3];
    tagSYM *base;                           // 0x0c
    char pad_10[0x14];
    int size;                               // 0x24
    char pad_28[0x18];
    int partialWrite;                       // 0x40
    char pad_44[0x20];
};

struct tagREGION {
    int field_0;
    int kind;
    char pad_8[8];
    tagREGION *parent;
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x14];
    unsigned flags;
    Tuple *first;
    Tuple *end;
};

struct tagFG {
    tagBLOCK *blocks;
};

struct tagFUNC {
    char pad_0[8];
    tagFG *fg;
};

struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};

struct SymbolPool {
    char pad_0[0x10];
    SymbolPage *pages;
};

// The thread's block, from its start.
struct ThreadState {
    char field_0[0xdd08];
    int field_dd08;                         // 0xdd08
    char field_dd0c[0x113f4 - 0xdd0c];
    tagSYM *registers;                      // 0x113f4: the physical registers
    char field_113f8[0x11534 - 0x113f8];
    SymbolPool *symbols;                    // 0x11534
    char field_11538[0x123f4 - 0x11538];
    int field_123f4;                        // 0x123f4
};
__declspec(thread) ThreadState tls_0;

union tagYMMVALTYPE {
    unsigned char bytes[32];
    unsigned __int64 words[4];
};

// Favor size for the opcode switch and speed for the walk with aligned loops.
#pragma optimize("s", on)
// Each use reads again: the results stay apart on account of the assertions (docs/codegen.md, Reading fields).
static __forceinline Tuple *NextOf(Tuple *t) { return *(Tuple *volatile *)&t->next; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }

// @ 0x1018dac0 open 93% layout: the original puts the 0x13b case before the low opcodes and the opcodes above 0x2c0 in a cold piece. It also has the operand of the 0x13b case in edx, which leaves the zero of the compare chain in eax, and sub eax, N before both jump tables where this has add eax, -N. A switch on the signed opcode gives the sub, but then jg for the original's ja.
int CmdCanEnregImmed(Tuple *instr)
{
    if (tls_0.field_123f4)
        return 0;
    unsigned op = instr->opcode;
    if (!op || op >= 0x4f5)
        return 0;

    switch (op) {
    case 0x003: case 0x29e:
        if (instr->dst->kind == KIND_REG &&
            (instr->dst->reg == &tls_0.registers[22] || instr->dst->reg == &tls_0.registers[21]))
            return 0;
        break;
    case 0x032: {
        Tuple *left = instr->src;
        if (KindOf(NextOf(left)) == 7 && NextOf(left)->field_28 == 0 &&
            left->kind == KIND_REG && left->reg && left->reg->kind != 2)
            return 0;
        break;
    }
    case 0x13b:
        if (instr->src->kind == 7 && instr->src->field_28 == 0 &&
            instr->dst->kind == KIND_REG && instr->dst->reg && instr->dst->reg->kind != 2)
            return 0;
        break;

    case 0x012: case 0x013: case 0x014: case 0x015: case 0x016: case 0x017:
    case 0x07f: case 0x082: case 0x0f4: case 0x0f5: case 0x0f6: case 0x0f8:
    case 0x0fa: case 0x12c: case 0x170: case 0x1b2: case 0x1c8:
    case 0x1de: case 0x1df: case 0x1e0: case 0x1e1: case 0x1e2: case 0x1e3:
    case 0x1e4: case 0x1e5: case 0x1e6: case 0x1e7: case 0x1e8: case 0x1e9:
    case 0x1ea: case 0x1eb: case 0x200: case 0x203:
    case 0x212: case 0x215: case 0x216: case 0x21a: case 0x23d:
    case 0x241: case 0x242: case 0x245: case 0x246: case 0x247: case 0x248:
    case 0x24a: case 0x24d: case 0x250: case 0x251: case 0x252:
    case 0x254: case 0x255: case 0x256:
    case 0x26e: case 0x26f: case 0x270: case 0x271: case 0x272: case 0x273:
    case 0x274: case 0x275: case 0x288: case 0x289: case 0x28a: case 0x28b:
    case 0x28c: case 0x28d: case 0x2b8: case 0x2b9: case 0x2ba: case 0x2bb:
    case 0x2be: case 0x2c0: case 0x2d4: case 0x2d5: case 0x2e1:
    case 0x2e6: case 0x2e7: case 0x2e8: case 0x2e9:
    case 0x2ed: case 0x2ee: case 0x2ef: case 0x2f0:
    case 0x30d: case 0x30e: case 0x30f: case 0x310: case 0x315: case 0x316:
    case 0x346: case 0x35c: case 0x361: case 0x362: case 0x363:
    case 0x368: case 0x369: case 0x36e: case 0x36f: case 0x370: case 0x371:
    case 0x373: case 0x375: case 0x376: case 0x377: case 0x378: case 0x381:
    case 0x382: case 0x383: case 0x384: case 0x3ab: case 0x3ac: case 0x3ad:
    case 0x3b1: case 0x3b2: case 0x3b3: case 0x3b4: case 0x3b5:
    case 0x3b6: case 0x3b7: case 0x3b8: case 0x3b9: case 0x3ba:
    case 0x3cf: case 0x3d0: case 0x3d1: case 0x3d2: case 0x3d5: case 0x3d6:
    case 0x41c: case 0x41d: case 0x432: case 0x433: case 0x434: case 0x435:
    case 0x436: case 0x437: case 0x438: case 0x439:
    case 0x448: case 0x449: case 0x44a: case 0x44b: case 0x46d: case 0x46e:
    case 0x475: case 0x47c: case 0x4c2: case 0x4c3: case 0x4c4:
    case 0x4cb: case 0x4cc: case 0x4ce: case 0x4e4: case 0x4f2:
    case 0x51b: // Still in the high subtree despite the initial opcode limit.
        return 0;
    }
    return 1;
}
#pragma optimize("", on)

int MscIsTupCopy(Tuple *, int);
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);
int MscIsVectorZero(tagYMMVALTYPE, int);
Tuple *GrgRewriteImmedAsReg(Tuple *, Tuple *, unsigned long *);
Tuple *LoLowerTuple(Tuple *);

static __forceinline tagREGION *FindRegion(Tuple *instr)
{
    for (Tuple *t = instr; t; ) {
        if (t->region)
            return t->region;
        t = t->next;
        while (t && !(t->flags & TUPLE_IS_INSTR) && t->kind != KIND_LABEL)
            t = t->next;
    }
    for (Tuple *t = instr; t; t = Tuple::FindPrevLabelOrInstr(t)) {
        if (t->region)
            return t->region;
    }
    return 0;
}

static __forceinline unsigned short TupleSize(const Tuple *tuple)
{
    return tuple->type.bits & 0xfff;
}

// Whether the kind is 3 or 4. The mask is returned by value (docs/codegen.md, Loops and conditions).
static __forceinline int IsMemoryKind(unsigned char kind)
{
    int mask = (1 << kind) & 0x18;
    if (!mask)
        return 0;
    return mask;
}

// Full-width writes bypass the partial-write check for eligible base types.
static __forceinline void MarkPartialWrites(Tuple *instr)
{
    for (Tuple *dst = instr->dst; dst; dst = dst->next) {
        unsigned baseType = dst->type.BaseType();
        if (baseType != 5) {
            if ((baseType == 12 && TupleSize(dst) <= 16) ||
                (baseType == 13 && TupleSize(dst) <= 16) ||
                (baseType == 14 && TupleSize(dst) <= 16)) {
                if (TupleSize(dst) == 16)
                    continue;
            } else if (TupleSize(dst) == 8)
                continue;
        }
        if ((dst->kind == KIND_REG && (!dst->reg || dst->reg->kind == 2)) ||
            dst->kind == 2) {
            tagSYM *sym = dst->sym;
            if (TupleSize(dst) < sym->base->size && sym->kind != 3)
                sym->base->partialWrite = 1;
        }
    }
}

// @ 0x10067bc0 open 89% frame: the original's 8-aligned frame is the whole-program one: without the align(8) on value and with c2force's frame:align=on, conv of MscIsTupCopy dead=1, prio:k0xfff=first and a guessed profile, the frame is 0x3c with ebx saved, and 67 instructions still differ. Left: the TupleType copy for MakeTmpUnary is called instead of inlined, the 0xfff in esi, and block order.
unsigned long CmdIdentifyImmedCandidates(tagFUNC *func)
{
    unsigned long count = 1;
    const unsigned largeBlock = 0x40000000;
    for (tagBLOCK *block = func->fg->blocks; block; block = block->next) {
        unsigned instructions = 0;
        for (Tuple *t = block->first->next; t != block->end; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR)
                ++instructions;
        }
        if (instructions > 4000)
            block->flags |= largeBlock;
    }

    for (SymbolPage *page = tls_0.symbols->pages; page; page = page->next) {
        for (tagSYM *sym = page->symbols; sym < page->end; ++sym) {
            if (sym->kind != 0x10)
                sym->partialWrite = 0;
        }
    }

    for (tagBLOCK *block = func->fg->blocks; block; block = block->next) {
        for (Tuple *instr = block->first->next; instr != block->end; instr = instr->next) {
            if (!(instr->flags & TUPLE_IS_INSTR))
                continue;
            tagREGION *region = FindRegion(instr);
            while (region && region->kind == 3)
                region = region->parent;
            if (region && region->kind != 2)
                continue;

            MarkPartialWrites(instr);
            if (instr->opcode == 0x114 || (block->flags & largeBlock))
                continue;

            for (Tuple *src = instr->src; src; src = src->next) {
                if (src->kind == 7 && !(src->operandFlags & 0x80)) {
                    if (!CmdCanEnregImmed(instr))
                        continue;
                    if (tls_0.field_dd08) {
                        if (TupleSize(instr) < 4)
                            continue;
                        if (instr->opcode != 0x13b) {
                            __int64 value = *(__int64 *)&src->field_28;
                            if (value >= -128 && value <= 127)
                                continue;
                        }
                    }
                    src = GrgRewriteImmedAsReg(instr, src, &count);
                } else if (IsMemoryKind(src->kind)) {
                    if (instr->get_kind() != 0xe && instr->get_kind() != 0x11)
                        src = GrgRewriteImmedAsReg(instr, src, &count);
                } else if (!MscIsTupCopy(instr, 0)) {
                    // The 32-byte temporary is 8-byte aligned in the profiled build.
                    __declspec(align(8)) tagYMMVALTYPE value;
                    int size = MscIsFloatOrVectorConstant(src, &value);
                    if (size && MscIsVectorZero(value, size)) {
                        Tuple *tmp = Tuple::MakeTmpUnary(0x510, src->type, src, Tuple::InsertBefore, instr);
                        LoLowerTuple(tmp);
                        src = Tuple::ReplaceSrc(instr, src, tmp->dst);
                    }
                }
            }
        }
    }
    return count;
}
