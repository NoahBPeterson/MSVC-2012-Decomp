// build: ltcg
// Saves the callee-saved registers that a function uses (mdmisc.obj).
class Tuple;
struct tagSYM;
struct tagFUNC {
    unsigned char field_0[0x58];
    unsigned long frameReg;         // 0x58
    unsigned char field_5c[0x70 - 0x5c];
    int field_70;                   // 0x70: the size of the frame below the return address, it seems
    tagSYM *frameSym;               // 0x74
    unsigned char field_78[4];
    tagSYM *stackSym;               // 0x7c
    unsigned char field_80[0x98 - 0x80];
    int field_98;                   // 0x98: slots in front of the saved registers
    unsigned char field_9c;
    unsigned char homeCount;        // 0x9d: how many registers are saved in the parameters' home slots
    unsigned char homes[0xac - 0x9e]; // 0x9e: which slots these are
    unsigned long savedEarly;       // 0xac: registers the code saves with moves of its own
    unsigned char field_b0[0xe8 - 0xb0];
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
struct ThreadState {
    char field_40[0x113f4 - 0x40];
    tagSYM *registers;              // 0x113f4
};
extern __declspec(thread) ThreadState tls_40;
extern const unsigned long RegAttrib[];

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int size);
int MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg);
Tuple *MdmSaveIntReg(tagFUNC *func, unsigned long reg, Tuple *where, Tuple **pointer, int offset);
Tuple *MdmSaveFloatReg(tagFUNC *func, unsigned long reg, Tuple *where, int offset);

enum { FIRST_XMM = 0x140, LAST_XMM = 0x14f };

// A register's bit in savedEarly: those numbered above 16 have the upper half.
static __forceinline unsigned long RegisterBit(unsigned long reg)
{
    int high = reg > 16 ? 16 : 0;
    __assume(high >= 0);
    return 1 << (tls_40.registers[reg].encoding + high);
}

// @ 0x1006c270 forced 0,13,14,24,25,26,30,31,32,33,15,16,17,23,18,19,20,21,22,1,2,3,4,5,10,11,12,6,7,8,27,29,9,28; copyprop L43#1 off; copyprop L44#2 off; copyprop L45#1 off
Tuple *SaveCallees(tagFUNC *func, Tuple *where, unsigned long *size, int homes)
{
    int offset = func->field_70;
    Tuple *pointer = 0;
    if (func->savedEarly) {
        for (unsigned long reg = 1; reg <= 16; ++reg) {
            if ((RegAttrib[reg] & 3) != 1 || !(tls_40.registers[reg].used & 0x10))
                continue;
            if (!(func->savedEarly & RegisterBit(reg)))
                continue;
            if (MdmIsOneOfFrameRegs(func, reg))
                continue;
            if (homes) {
                where = MdmSaveIntReg(func, reg, where, &pointer,
                                      offset + (func->field_98 + 1 + func->homes[func->homeCount - homes]) * 8);
                --homes;
            } else {
                offset -= 8;
                where = MdmSaveIntReg(func, reg, where, 0, offset);
            }
        }
    }
    if (homes) {
        for (unsigned long reg = 1; reg <= 16; ++reg) {
            if ((RegAttrib[reg] & 3) != 1 || !(tls_40.registers[reg].used & 0x10))
                continue;
            if (func->savedEarly & RegisterBit(reg))
                continue;
            if (MdmIsOneOfFrameRegs(func, reg))
                continue;
            if (homes) {
                int slot = func->homes[func->homeCount - homes];
                where = MdmSaveIntReg(func, reg, where, &pointer, offset + (slot + 1 + func->field_98) * 8);
                --homes;
            }
        }
    }
    for (unsigned long reg = FIRST_XMM; reg <= LAST_XMM; ++reg) {
        if ((RegAttrib[reg] & 3) != 1)
            continue;
        tagSYM *registers = tls_40.registers;
        if (registers[MscGetCorrespondingXMMRegister(&registers[reg], 1)->number].used & 0x10) {
            int slotSize = 16;
            if (offset % slotSize)
                offset -= offset % slotSize;
            offset -= slotSize;
            where = MdmSaveFloatReg(func, reg, where, offset);
        }
    }
    *size = offset;
    return where;
}

// The matching copy stands in frame.cpp. It is here because the link takes the registers that it leaves alone into
// account when it compiles the caller.
__declspec(noinline) int MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg)
{
    return reg == func->frameReg || reg == func->frameSym->number || reg == func->stackSym->number ||
           ((func->field_e8 & 0x4000000) && reg == 6);
}
