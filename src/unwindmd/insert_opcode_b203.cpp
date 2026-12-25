// UWInsertUnwindOpcode: the unwind code (x64) that describes one prologue instruction.

enum _UNWIND_CODE_OPS {
    UWOP_PUSH_NONVOL = 0,
    UWOP_ALLOC_LARGE = 1,
    UWOP_ALLOC_SMALL = 2,
    UWOP_SET_FPREG = 3,
    UWOP_SAVE_NONVOL = 4,
    UWOP_SAVE_NONVOL_FAR = 5,
    UWOP_SAVE_XMM128 = 8,
    UWOP_SAVE_XMM128_FAR = 9
};

// Numbers of the registers that can address the frame.
enum { REG_AX = 1, REG_SP = 5, REG_R10 = 11, REG_R11 = 12 };

struct tagSYM {
    char field_0[8];
    unsigned char storage;                  // +0x08: 1 is a register
    char field_9[0x20 - 9];
    unsigned long number;                   // +0x20
    char field_24[8];
    unsigned index;                         // +0x2c: the number in the instruction encoding
};

// A leaf (operand) or an instruction. An instruction's result is `dst`, its operand `src`.
class Tuple {
public:
    char field_0[4];
    Tuple *next;                            // +0x04
    int opcode;                             // +0x08
    unsigned char kind;                     // +0x0c: 1 register, 6 memory, 7 constant
    char field_d[0x18 - 0xd];
    Tuple *prev;                            // +0x18
    char field_1c[0x28 - 0x1c];
    union {
        tagSYM *reg;                        // +0x28
        __int64 value;
    };
    union {
        Tuple *dst;                         // +0x30
        Tuple *base;                        // of a memory operand
    };
    Tuple *src;                             // +0x34
    int displacement;                       // +0x38

    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *reg);
};

struct tagFUNCLOC {
    char field_0[0x10];
    unsigned char flags;                    // +0x10
};

struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;
};

struct tagWRAPRGN {
    char field_0[0x2e];
    unsigned char slots;                    // +0x2e
    unsigned char frameRegister : 4;        // +0x2f
    unsigned char frameOffset : 4;
    char field_30[4];
    tagUWLIST *codes;                       // +0x34
    char field_38[4];
    Tuple *early[4];                        // +0x3c: saves that stand before the frame is allocated
    unsigned char earlyCount;               // +0x4c
    char field_4d[0x58 - 0x4d];
    unsigned char hasAlloc : 1;             // +0x58
    unsigned char : 3;
    unsigned char hasPush : 1;
    unsigned char : 3;
};

struct FrameInfo {
    char field_0[0x20];
    unsigned long frameRegister;            // +0x20
};
struct tagFUNC {
    char field_0[0x70];
    int localSize;                          // +0x70
    char field_74[8];
    FrameInfo *frame;                       // +0x7c
    char field_80[0xa8 - 0x80];
    int outgoingSize;                       // +0xa8
    char field_ac[0xe4 - 0xac];
    unsigned flags;                         // +0xe4
};
struct RegisterSymbol {
    tagSYM sym;
    char field_30[0x64 - 0x30];
};

// The compiling thread's state, from offset 8 of its thread-local block.
struct ThreadState {
    char field_8[0x113f4 - 8];
    RegisterSymbol *registers;              // the symbols of the registers, by number
};
extern __declspec(thread) ThreadState tls_8;
extern const unsigned long RegAttrib[];

__declspec(noreturn) void assert(const unsigned short *file, int line);
char *getmem(unsigned pool, unsigned size);
tagFUNCLOC *UWGetFuncLoc(Tuple *t);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int);
void UWAddSaveItem(tagUWLIST *code, unsigned long reg);
void UWMakeUnwindOp(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op, unsigned char info, const char *const name);
void UWMakeUnwindOpShort(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op, unsigned char info,
                         const char *const name, unsigned value);
void UWMakeUnwindOpLong(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op, unsigned char info,
                        const char *const name, unsigned value);

// Reads with an assertion: the original reads these again at every use (docs/codegen.md, *Reading fields*).
static __forceinline tagSYM *RegOf(Tuple *t)
{
    __assume(t != 0);
    return t->reg;
}

static __forceinline Tuple *BaseOf(Tuple *t)
{
    __assume(t != 0);
    return t->base;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline bool isRegister(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->storage == 1;
}

static __forceinline bool isRegisterSymbol(tagSYM *sym)
{
    return sym && sym->storage == 1;
}

// The makers with no name for the code: they do not read it.
static __forceinline void makeOp(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op, unsigned char info)
{
    const char *name;
    UWMakeUnwindOp(region, offset, op, info, name);
}

static __forceinline void makeOpShort(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op, unsigned char info,
                                      unsigned value)
{
    const char *name;
    UWMakeUnwindOpShort(region, offset, op, info, name, value);
}

static __forceinline void makeOpLong(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op, unsigned char info,
                                     unsigned value)
{
    const char *name;
    UWMakeUnwindOpLong(region, offset, op, info, name, value);
}

// UWMakeUnwindOp (src/unwindmd/codes.cpp), where it was inlined.
static __forceinline void makeUnwindOp(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op, unsigned info)
{
    tagUWLIST *code = (tagUWLIST *)getmem(0, sizeof(tagUWLIST));
    code->slots = 1;
    code->offset = (unsigned char)offset;
    code->operation = (unsigned char)op;
    code->info = (unsigned char)info;
    code->next = region->codes;
    ++region->slots;
    region->codes = code;
}

// The cases stand in the order of their rare blocks. A case that fails leaves the switch: with `return 0` in each one, c2
// gives the symbol of the base in case 0x141 another register.
// @ 0x10113ff0 forced 0,1,2,3,25,11,12,4,5,6,7,21,22,35,36,53,54,55,56,83,84,85,86,87,88,91,10,8,29,30,31,50,51,52,26,39,40,63,64,65,66,67,80,81,13,14,15,43,44,45,46,74,75,76,111,112,114,148,149,150,167,168,173,142,143,144,145,132,16,17,18,19,20,47,48,49,32,33,34,174,176,169,170,101,102,103,104,89,90~,23,24,37,38,58,59,60,61,62,77,78,79,123,125,133,134,146,147,158,159,128,129,130,131,113,154,155,115,139,140,141,124,136,126,127,27,28,41,42,68,69,70,71,72,92,93,94,108,109,96,175,57,97,98,99,100,118,152,116,153,119,120,117,160,110,95/73,137,138,163,164,165,166,135,82,105,106,107,121,122,9,156,157,171,172,161,162,151; counts entry=100000 v@1=0:20000,1:10000,2:20000,4:10000,6:10000,8:10000,10:10000,12:10000 L143#2=1/99 L135#3=90/10 L135#4=9/1 fill; speed off; frame align on; conv ?UWMakeUnwindOp@@YIXPAUtagWRAPRGN@@HW4_UNWIND_CODE_OPS@@EQBD@Z dead=4; conv ?UWMakeUnwindOpShort@@YIXPAUtagWRAPRGN@@HW4_UNWIND_CODE_OPS@@EQBDI@Z dead=4; conv ?UWMakeUnwindOpLong@@YIXPAUtagWRAPRGN@@HW4_UNWIND_CODE_OPS@@EQBDI@Z dead=4; reg t1873 ecx; reg t1880 ecx; reg s2204 ecx; slot _bytes$2$3437 -12; order 9 6 < 15; order 14 10 < 12 < 13
int UWInsertUnwindOpcode(tagFUNC *func, Tuple *t, tagWRAPRGN *region, int offset, int early)
{
    unsigned long frameRegister = func->frame->frameRegister;

    switch (t->opcode) {
    default: {
        unsigned count = region->earlyCount;
        for (unsigned i = 0; i < count; i++) {
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                if (leaf->kind == 1 && leaf->reg->number == region->early[i]->dst->reg->number)
                    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\unwindmd.c", 0x7ba);
            }
        }
        break;
    }
    case 0x29e: {                           // sub sp, n
        if (!isRegister(t->dst) || t->dst->reg->number != REG_SP || region->hasAlloc)
            break;
        region->hasAlloc = 1;
        Tuple *size;
        if (KindOf(NextOf(t->dst)) == 7) {
            size = NextOf(t->dst);
        } else {
            // The size was put into ax before: look for that instruction.
            Tuple *def = t->prev;
            while (def) {
                if (def->opcode == 0x13b && KindOf(def->src) == 1) {
                    ThreadState *state = &tls_8;
                    __assume(state != 0);
                    if (Tuple::FindDstRegInterf(def, &state->registers[REG_AX].sym))
                        break;
                }
                def = def->prev;
            }
            size = def->dst;
        }
        __int64 bytes = size->value;
        if (bytes <= 0x80) {
            makeUnwindOp(region, offset, UWOP_ALLOC_SMALL, (unsigned char)((bytes - 8) / 8));
        } else if (bytes < 0x80000) {
            makeOpShort(region, offset, UWOP_ALLOC_LARGE, 0, (unsigned)(bytes / 8));
        } else {
            makeOpLong(region, offset, UWOP_ALLOC_LARGE, 1, (unsigned)bytes);
        }
        for (int i = 0; i < region->earlyCount; i++)
            UWInsertUnwindOpcode(func, region->early[i], region, offset, 1);
        region->earlyCount = 0;
        return 1;
    }

    case 0x141: {                           // movaps [frame + n], register
        if (!isRegister(t->dst) || !(RegAttrib[t->dst->reg->number] & 1))
            break;
        Tuple *to = t->src;
        if (to->kind != 6 || !isRegister(to->base))
            break;
        unsigned long base = to->base->reg->number;
        if (base != frameRegister && base != REG_AX && base != REG_R11 && base != REG_R10 && base != REG_SP)
            break;
        int displacement = to->displacement;
        if (base == REG_AX || base == REG_R11 || base == REG_R10) {
            displacement += func->outgoingSize + func->localSize;
        } else if (base == REG_SP) {
            if (!region->hasAlloc)
                displacement += func->localSize;
        } else if (region->frameOffset) {
            displacement += region->frameOffset * 16;
        }
        UWGetFuncLoc(t)->flags |= 0x10;
        int scale = 16;
        if (displacement < 0x100000)
            makeOpShort(region, offset, UWOP_SAVE_XMM128, (unsigned char)t->dst->reg->index,
                                displacement / scale);
        else
            makeOpLong(region, offset, UWOP_SAVE_XMM128_FAR, (unsigned char)t->dst->reg->index,
                               displacement);
        if (!(func->flags & 0x80000))
            UWAddSaveItem(region->codes, MscGetCorrespondingXMMRegister(t->dst->reg, 0)->number);
        return 1;
    }

    case 0x13b:                             // mov frame register, sp
        if (!isRegister(t->src) || !isRegister(t->dst) || t->dst->reg->number != REG_SP ||
            t->src->reg->number != frameRegister)
            break;
        makeOp(region, offset, UWOP_SET_FPREG, 0);
        region->frameOffset = 0;
        region->frameRegister = (unsigned char)t->src->reg->index;
        return 1;

    case 0x114: {                           // lea frame register, [sp + n]
        if (!isRegister(t->src) || t->src->reg->number != frameRegister)
            break;
        Tuple *from = t->dst;
        if (!isRegister(from->base))
            break;
        unsigned long base = from->base->reg->number;
        if (base != REG_SP && base != REG_AX && base != REG_R10 && base != REG_R11)
            break;
        int displacement = from->displacement;
        if (base == REG_AX || base == REG_R10 || base == REG_R11)
            displacement += func->outgoingSize + func->localSize;
        int scale = 16;
        displacement /= scale;
        makeOp(region, offset, UWOP_SET_FPREG, (unsigned char)displacement);
        region->frameOffset = (unsigned char)displacement;
        region->frameRegister = (unsigned char)(frameRegister - 1);
        return 1;
    }

    case 0x81:                              // push
        if (isRegister(t->dst) && (RegAttrib[t->dst->reg->number] & 1)) {
            region->hasPush = 1;
            makeUnwindOp(region, offset, UWOP_PUSH_NONVOL, t->dst->reg->index);
            return 1;
        }
        // fall through
    case 0x1fe:
        region->hasPush = 1;
        makeOp(region, offset, UWOP_ALLOC_SMALL, 0);
        return 1;

    case 0x7e: {                            // mov [frame + n], register
        if (!isRegister(t->dst) || !(RegAttrib[t->dst->reg->number] & 1))
            break;
        if (t->src->kind != 6 || KindOf(BaseOf(t->src)) != 1 || !isRegisterSymbol(RegOf(BaseOf(t->src))))
            break;
        if (RegOf(BaseOf(t->src))->number != frameRegister && RegOf(BaseOf(t->src))->number != REG_AX &&
            RegOf(BaseOf(t->src))->number != REG_R10 && RegOf(BaseOf(t->src))->number != REG_R11 &&
            RegOf(BaseOf(t->src))->number != REG_SP)
            break;
        int displacement = t->src->displacement;
        if (RegOf(BaseOf(t->src))->number == REG_AX || RegOf(BaseOf(t->src))->number == REG_R10 ||
            RegOf(BaseOf(t->src))->number == REG_R11) {
            displacement += func->outgoingSize + func->localSize;
            if (!region->hasAlloc && (func->localSize || func->outgoingSize) && !early) {
                region->early[region->earlyCount] = t;
                region->earlyCount++;
                break;
            }
        } else if (RegOf(BaseOf(t->src))->number == REG_SP) {
            if (early) {
                displacement += func->outgoingSize + func->localSize;
            } else if (!region->hasAlloc && (func->localSize || func->outgoingSize)) {
                region->early[region->earlyCount] = t;
                region->earlyCount++;
                break;
            }
        } else if (region->frameOffset) {
            displacement += region->frameOffset * 16;
        }
        UWGetFuncLoc(t)->flags |= 0x10;
        int scale = 8;
        if (displacement < 0x80000)
            makeOpShort(region, offset, UWOP_SAVE_NONVOL, (unsigned char)t->dst->reg->index,
                                displacement / scale);
        else
            makeOpLong(region, offset, UWOP_SAVE_NONVOL_FAR, (unsigned char)t->dst->reg->index,
                               displacement);
        if (!(func->flags & 0x80000))
            UWAddSaveItem(region->codes, MscGetCorrespondingXMMRegister(t->dst->reg, 0)->number);
        return 1;
    }
    }
    return 0;
}
