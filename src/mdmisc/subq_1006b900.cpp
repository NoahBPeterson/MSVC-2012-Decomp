// build: ltcg
// The size of a function's frame, before its prologue is written (mdmisc.obj).
struct tagSYM;
struct tagFUNC {
    unsigned char field_0[0x4c];
    long field_4c;                  // 0x4c
    unsigned char field_50[0x58 - 0x50];
    unsigned long frameReg;         // 0x58
    unsigned char field_5c;         // 0x5c: bit 0: the frame is addressed from a register of its own
    unsigned char field_5d[0x74 - 0x5d];
    tagSYM *frameSym;               // 0x74
    unsigned char field_78[4];
    tagSYM *stackSym;               // 0x7c
    unsigned char field_80[0xa4 - 0x80];
    long argumentSize;              // 0xa4: the largest argument area of its calls
    unsigned char field_a8[0xac - 0xa8];
    unsigned long savedEarly;       // 0xac: registers the code saves with moves of its own
    unsigned char field_b0[0xe4 - 0xb0];
    unsigned long field_e4;         // 0xe4
    unsigned long field_e8;         // 0xe8
};

// An entry of the table of physical registers.
struct tagSYM {
    unsigned char field_0[9];
    unsigned char used;             // 0x09: bit 4: the function writes it
    unsigned char field_a[0x20 - 0xa];
    unsigned long number;           // 0x20
    unsigned char field_24[8];
    int encoding;                   // 0x2c: the number the instruction set gives it
    unsigned char field_30[0x64 - 0x30];
};
struct ModuleInfo {
    unsigned char field_0[0x394];
    unsigned long flags;            // 0x394
};
struct ThreadState {
    char field_10[0x850 - 0x10];
    ModuleInfo *module;             // 0x850
    char field_854[0xdd14 - 0x854];
    unsigned long field_dd14;       // 0xdd14: bytes below the locals, it seems
    char field_dd18[0x113f4 - 0xdd18];
    tagSYM *registers;              // 0x113f4
    char field_113f8[0x11698 - 0x113f8];
    unsigned long stackAlign;       // 0x11698
};
extern __declspec(thread) ThreadState tls_10;
extern const unsigned long RegAttrib[];

int MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg);

// The table is read again for each use, through a volatile pointer.
static __forceinline tagSYM *Registers() { return *(tagSYM *volatile *)&tls_10.registers; }

static __forceinline unsigned long StackAlign() { return *(volatile unsigned long *)&tls_10.stackAlign; }

// A register's bit in savedEarly: those numbered above 16 have the upper half.
static __forceinline unsigned long RegisterBit(unsigned long reg)
{
    int high = reg > 16 ? 16 : 0;
    __assume(high >= 0);
    return 1 << (Registers()[reg].encoding + high);
}

// @ 0x1006b900 open 83% regalloc: whole body. Forced (speed off; counts with loop 1 rare, about L5=10/1 L6=1/16 L37=1000/1 L40=1000/1 L48=10/1 L56=1/10 L63=1/10; homes and size in esi, arguments in edi, the thread pointer t616 in ecx) some 9 instructions differ, all in or after loop 1: the original keeps homes in memory there and the thread array in esi, and clears saved again from a zero in esi at its end, where this reloads it from the stack. Not the cause: saved = 0 a second time after loop 1, in both arms, or only between the loops (all worse), recalcload of saved (never reached)
unsigned long MdmEstimateFrameInfo(tagFUNC *func, int homes, unsigned long locals, int *savedSize, int *usesHomes,
                                   long *argumentSize, long *frameOffset)
{
    unsigned long savedEarly = *(volatile unsigned long *)&func->savedEarly;
    int saved = 0;
    int inHomes = 0;
    if (savedEarly) {
        for (unsigned long reg = 1; reg <= 16; ++reg) {
            if ((RegAttrib[reg] & 3) != 1 || !(Registers()[reg].used & 0x10))
                continue;
            if (!(savedEarly & RegisterBit(reg)))
                continue;
            if (MdmIsOneOfFrameRegs(func, reg))
                continue;
            if (homes) {
                --homes;
                inHomes = 1;
            } else {
                locals += 8;
            }
        }
    }
    for (unsigned long reg = 1; reg <= 16; ++reg) {
        if ((RegAttrib[reg] & 3) != 1 || !(Registers()[reg].used & 0x10))
            continue;
        if (savedEarly & RegisterBit(reg))
            continue;
        if (MdmIsOneOfFrameRegs(func, reg))
            continue;
        if (homes) {
            --homes;
            inHomes = 1;
        } else {
            saved += 8;
        }
    }
    unsigned long flags = *(volatile unsigned long *)&func->field_e8;
    unsigned long size = 0;
    if (flags & 0x80)
        saved += 8;
    long arguments = func->argumentSize;
    if (tls_10.module->flags & 0x4000000) {
        if (arguments < 16)
            arguments = 16;
    }
    unsigned long align = tls_10.stackAlign;
    arguments = (arguments - 1 + align) & ~(align - 1);
    unsigned long flags2 = func->field_e4;
    long offset;
    if ((flags2 & 0x1000) || (flags & 0x100)) {
        offset = 0xf0;
        if (arguments < offset)
            offset = arguments;
    } else {
        offset = arguments;
    }
    unsigned long noFrame = flags2 >> 19 & 1;
    if (!noFrame) {
        unsigned long below = tls_10.field_dd14;
        size = StackAlign() - 1 + below;
        size &= ~(StackAlign() - 1);
    }
    size += locals + arguments;
    if (size + saved == 0 && savedEarly)
        size += 8;
    if (size && (size + 8 + saved) % tls_10.stackAlign)
        size += 8;
    if (!noFrame && (func->field_5c & 1))
        size += func->field_4c;
    if (savedSize)
        *savedSize = saved;
    if (usesHomes)
        *usesHomes = inHomes;
    if (argumentSize)
        *argumentSize = arguments;
    if (frameOffset)
        *frameOffset = offset;
    return size;
}

// The matching copy stands in frame.cpp. It is here because the link takes the registers that it leaves alone into
// account when it compiles the caller.
__declspec(noinline) int MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg)
{
    return reg == func->frameReg || reg == func->frameSym->number || reg == func->stackSym->number ||
           ((func->field_e8 & 0x4000000) && reg == 6);
}
