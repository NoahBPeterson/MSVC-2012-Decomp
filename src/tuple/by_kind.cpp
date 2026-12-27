// Tables by the kind of a tuple and by the kind of a symbol.
extern const int TupKindSize[32];
extern const unsigned long SymExtractOpcode[17], SymAddressOpcode[17];

// The bytes that a tuple of each kind takes.
// @ 0x100027a0 data
const int TupKindSize[32] = {
    16, 44, 44, 44, 44, 64, 64, 48, 48, 40, 40, 40, 64, 64, 80, 64, 64, 72, 80, 84, 64, 68, 48, 52, 44, 52, 64, 52,
    28, 36, 20, 64,
};

// The opcode of the operand that stands for a symbol of each kind: its value, and its address. 0x4fb is a register (Tuple::MakeReg),
// 0x4fc to 0x507 are the symbols in memory (Tuple::MakeSym), 0x4f6 is none.
// @ 0x100025b8 data
const unsigned long SymExtractOpcode[17] = {
    0x4f6, 0x4fb, 0x4fc, 0x4fc, 0x4fc, 0x4fc, 0x4fc, 0x4fd, 0x4fd, 0x4fd, 0x4fd, 0x4f6, 0x4f6, 0x4fb, 0x4f6, 0x4f6,
    0x4f6,
};

// @ 0x10002610 data
const unsigned long SymAddressOpcode[17] = {
    0x4f6, 0x4f6, 0x4fc, 0x4fc, 0x4fc, 0x4fc, 0x4fc, 0x4fd, 0x4fd, 0x4fd, 0x507, 0x507, 0x4f6, 0x4f6, 0x4f6, 0x4f6,
    0x4f6,
};
