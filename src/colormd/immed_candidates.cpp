// build: ltcg /O2 /Oy /GS
// Immediate candidates in the machine-dependent part of global allocation.
// Local views of the shared classes: the copy constructor and the readers of the type are inline in the original here.
enum { KIND_REG = 1, KIND_LABEL = 0x1a };
enum { TUPLE_IS_INSTR = 1 };

struct tagSYM;
struct tagBLOCK;
struct tagREGION;

class TupleType {
public:
    unsigned bits;                          // bits 0..11: the size, bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[2];
    TupleType type;
    char pad_14[8];
    union { unsigned operandFlags; tagREGION *region; };
    char pad_20[4];
    tagSYM *sym;
    union { int field_28; tagSYM *reg; __int64 value; };
    Tuple *src;
    Tuple *dst;

    unsigned char get_kind();
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *ReplaceSrc(Tuple *instr, Tuple *old, Tuple *with);
};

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

// The switch reads the opcode again as an unsigned number: `sub` in front of both jump tables, not `add` of the negative.
// @ 0x1018dac0 forced 0,1,2,3,4,5,6,7,26,27,28,29,31,32,33,34,8,9,10,11,12,13,14,15,16,17,18,19,20,90,92,39,40,21,91,41,42,43,44,30,89~,22,23,24,25,35,36,37,38/45,46,47,48,49,50,51,52,53,54,55,74,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,75,76,77,78,79,80,81,82,83,84,85,86,87,88; reg _value$1 edx
int CmdCanEnregImmed(Tuple *instr)
{
    if (tls_0.field_123f4)
        return 0;
    if (!instr->opcode || (unsigned)instr->opcode >= 0x4f5)
        return 0;

    switch ((unsigned)instr->opcode) {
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
    case 0x13b: {
        Tuple *value = instr->src;
        if (value->kind == 7 && value->field_28 == 0 &&
            instr->dst->kind == KIND_REG && instr->dst->reg && instr->dst->reg->kind != 2)
            return 0;
        break;
    }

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
Tuple *LoLowerTuple(Tuple *);

// Its body is here so that the link knows which registers the call leaves alone, as the original's link did.
__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

// Stands in for the function of globregs.obj (src/globregs/rewriteimmed.cpp). The link needs to see that it counts through
// the pointer and does not keep it: then no other store can change the caller's counter.
__declspec(noinline) Tuple *GrgRewriteImmedAsReg(Tuple *instr, Tuple *src, unsigned long *count)
{
    tagSYM *sym = src->sym;
    sym->partialWrite = (*count)++;
    return Tuple::ReplaceSrc(instr, src, src);
}

// The region of the nearest tuple at or before this one that has one.
static __forceinline tagREGION *FindRegionBefore(Tuple *instr)
{
    for (Tuple *before = instr; before; before = Tuple::FindPrevLabelOrInstr(before)) {
        if (before->region)
            return before->region;
    }
    return 0;
}

// The region of the instruction: the next tuple's that has one, else the nearest one before.
static __forceinline tagREGION *FindRegion(Tuple *instr)
{
    for (Tuple *after = instr; after; ) {
        if (after->region)
            return after->region;
        after = after->next;
        while (after && !(after->flags & TUPLE_IS_INSTR) && after->kind != KIND_LABEL)
            after = after->next;
    }
    return FindRegionBefore(instr);
}

// The innermost region around the instruction that is not a region of kind 3.
static __forceinline tagREGION *FindOuterRegion(Tuple *instr)
{
    tagREGION *region = FindRegion(instr);
    while (region && region->kind == 3)
        region = region->parent;
    return region;
}

// Whether the kind is 3 or 4. The mask is returned by value (docs/codegen.md, Loops and conditions).
static __forceinline int IsMemoryKind(unsigned char kind)
{
    int mask = (1 << kind) & 0x18;
    if (!mask)
        return 0;
    return mask;
}

// Whether a write of this type sets the whole register.
static __forceinline bool IsFullWidth(const TupleType &type)
{
    if (type.BaseType() == 5)
        return false;
    if ((type.BaseType() == 12 && type.Size() <= 16) || (type.BaseType() == 13 && type.Size() <= 16) ||
        (type.BaseType() == 14 && type.Size() <= 16))
        return type.Size() == 16;
    return type.Size() == 8;
}

// Marks the base when the write covers only a part of it. Called in both arms of the operand test, as in the original:
// c2 merges the two copies again, together with the jump in front of them.
static __forceinline void MarkIfPartial(Tuple *dst)
{
    tagSYM *sym = dst->sym;
    if (dst->type.Size() < sym->base->size && sym->kind != 3)
        sym->base->partialWrite = 1;
}

// Marks the variables that the instruction writes only in part.
static __forceinline void MarkPartialWrites(Tuple *instr)
{
    for (Tuple *dst = instr->dst; dst; dst = dst->next) {
        if (IsFullWidth(dst->type))
            continue;
        if (dst->kind == KIND_REG) {
            if (!dst->reg || dst->reg->kind == 2)
                MarkIfPartial(dst);
        } else if (dst->kind == 2) {
            MarkIfPartial(dst);
        }
    }
}

// @ 0x10067bc0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,33,34,35,36,37,38,39,40,27,28,29,30,31,32,19,18,20,21,22,23,24,75,76,77,78,60,61,62,63,64,65,66,67,68,69,70,71,59,25,26,74,57,58,80,81,82,83,84,72,73,79,85,86,41,87,88,92,90,91/89,93; lines docs/forced/10067bc0.txt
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
            tagREGION *region = FindOuterRegion(instr);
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
                        if (instr->type.Size() < 4)
                            continue;
                        if (instr->opcode != 0x13b) {
                            if (src->value >= -128 && src->value <= 127)
                                continue;
                        }
                    }
                    src = GrgRewriteImmedAsReg(instr, src, &count);
                } else if (IsMemoryKind(src->kind)) {
                    if (instr->get_kind() != 0xe && instr->get_kind() != 0x11)
                        src = GrgRewriteImmedAsReg(instr, src, &count);
                } else if (!MscIsTupCopy(instr, 0)) {
                    tagYMMVALTYPE value;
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
