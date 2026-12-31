// tagFUNC: one function while the compiler works on it: its symbol, its blocks, and what is known of its frame.
// tagFLOWGRAPH: the list of a function's blocks, and the pools that blocks and arcs come from.
//
// Both sizes are those the compiler allocates. The same bytes of tagFUNC can have several names, for what they mean to a phase or
// a target. Members of one type at one place stand on one line. field_ and the offset is one whose meaning is not known.
#pragma once

class Tuple;
struct tagARC;
struct tagBLOCK;
struct tagCOOKIE;
struct tagEHFUNCLET;
struct tagEHLIST;
struct tagFRAME;
struct tagFUNCLETLIST;
struct tagGOPTLIST;
struct tagLOCBLK;
struct tagLOOP;
struct tagNATURALLOOP;
struct tagREGION;
struct tagREGIONLIST;
struct tagSEHINFO;
struct tagSEPBLOCK;
struct tagSLOT;
struct tagSYM;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagWPAPARAMINFO;
struct tagWRAPLST;
struct warning_struct;

struct tagFLOWGRAPH {
    union { tagBLOCK *first, *blocks, *head, *entry, *firstBlock; int first_int; };  // 0x0
    union { tagBLOCK *last, *lastBlock, *tail, *exit; int last_int; };  // 0x4
    union { tagBLOCK *firstDFO, *post_first; };  // 0x8
    tagBLOCK *dfoHead;                                         // 0xc
    union { int pool_int; unsigned pool; };  // 0x10
    union { int blockSize; unsigned blockSize_u; };  // 0x14
    union { int arcSize_int, size; unsigned arcSize; };  // 0x18
    tagBLOCK *freeBlocks;                                      // 0x1c
    union { tagARC *freeArc, *freeArcs; };  // 0x20
    int field_24;                                              // 0x24
    int field_28;                                              // 0x28
    int field_2c;                                              // 0x2c
    int field_30;                                              // 0x30
};

struct tagFUNC {
    union {  // 0x0
        tagSYMBOL *symbol, *sym, *entry, *func_symbol, *section, *ssr;
        int x;
        tagSYM *sym_sym, *symbol_sym;
        Tuple *entry_tuple;
    };
    union {  // 0x4
        int hiddenParam_int;
        tagSYMBOL *result, *returnSymbol, *hidden, *hiddenParam, *returnParameter, *thisSymbol, *returnAddress, *returnSlot, *returnSym, *symbol_4;
        tagBLOCK *entry_4;
        Tuple *retSym;
    };
    union {  // 0x8
        tagFLOWGRAPH *graph, *blocks, *fg, *flowGraph, *flow, *reach;
        tagBLOCK **blocks_block, **graph_block;
        tagBLOCK *blocks_8_block, *entry_8, *firstBlock;
        Tuple **head;
        tagREGIONLIST **body;
    };
    union { tagLOOP *loops, *loop; int loops_int; Tuple *first; };  // 0xc
    union { Tuple *loops_10; int opcode; };  // 0x10
    tagNATURALLOOP *loops_14;                                  // 0x14
    union { tagSYMTAB *symtab, *symbols, *symbolTable; };  // 0x18
    union { tagSEHINFO *tries; tagGOPTLIST *first_1c; Tuple *first_1c_tuple; };  // 0x1c
    union { unsigned flags_20, flags_20_u, bits, fpmodel, pragmaState, pragstat; int pragstat_int; Tuple *last; };  // 0x20
    warning_struct *warnings;                                  // 0x24
    union { tagLOCBLK *blocks_28, *scopes, *locals_28, *locBlks; };  // 0x28
    union { tagREGION *region, *root, *regions_2c; tagFRAME *frame; tagEHFUNCLET *funclet; };  // 0x2c
    union { tagREGIONLIST *regions; tagFUNCLETLIST *funclets; tagEHLIST *states; };  // 0x30
    int field_34;                                              // 0x34
    int field_38;                                              // 0x38
    int field_3c;                                              // 0x3c
    tagWPAPARAMINFO *params;                                   // 0x40
    int field_44;                                              // 0x44
    union {  // 0x48
        int firstLine, lineBase, baseLine, startLine, line, line_base, first_line;
        unsigned firstLine_u, lineBase_u, baseLine_u, line_u;
    };
    union { int alignment, stackAlignment, stackAlign, dynamicSize, maxAlignment; };  // 0x4c
    union { int frameOffset; unsigned frameRegOffset; };  // 0x50
    int field_54;                                              // 0x54
    union { unsigned frameReg, number, frameRegister_58, reserved; };  // 0x58
    union { unsigned char flags_5c, flags_5c_u8, frameFlags, flags5c; unsigned flags_5c_u; };  // 0x5c
    int field_60;                                              // 0x60
    union { int uses, pushCount; unsigned refs; };  // 0x64
    union { tagSYMBOL *cookie, *arrayPadSym; tagCOOKIE *cookie_cookie; };  // 0x68
    union { int length_int; unsigned codeSize, length, size; };  // 0x6c
    union {  // 0x70
        int frameSize_int, frame_70, savedBytes, localSize;
        unsigned frameSize, stackSize;
        tagSYM *frameRegister_70;
    };
    union {  // 0x74
        tagSYM *frameRegister, *frameSym, *frameReg_74, *frame_74, *localBase, *reg74;
        tagSLOT *frame_74_slot;
    };
    union { tagSYM *paramBase, *reg78; tagSLOT *parameters; };  // 0x78
    union { tagSYM *stackSym, *frame_7c, *baseRegister, *cookieBase, *reg7c, *frameReg_7c, *reservedReg; };  // 0x7c
    tagSYM *base;                                              // 0x80
    union { tagSYM *secondBase; int size_84; };  // 0x84
    int field_88;                                              // 0x88
    union { int parameterSlots, paramCount, homeCount_8c; };  // 0x8c
    int dummyParams;                                           // 0x90
    int field_94;                                              // 0x94
    int pushedRegs;                                            // 0x98
    union { unsigned char shadowFree; struct { char _at9c_homeCount[1]; unsigned char homeCount; }; };  // 0x9c
    int field_a0;                                              // 0xa0
    union {  // 0xa4
        int localsOffset, argumentBytes, argSize, alignment_a4, outArgs, argumentSize, outArgBytes;
        unsigned argumentArea;
    };
    union { int frameBytes, outgoingSize; };  // 0xa8
    union { int savedRegs; unsigned savedEarly, savedRegs_u; Tuple *shrinkWrap; };  // 0xac
    unsigned savedAtEntry;                                     // 0xb0
    int notWrapped;                                            // 0xb4
    union { int frameBias, frameOffset_b8; };  // 0xb8
    union { tagWRAPLST *regions_bc; tagREGIONLIST *regions_bc_regionlist; };  // 0xbc
    int field_c0;                                              // 0xc0
    int field_c4;                                              // 0xc4
    union { unsigned maxStack; int maxStack_int; };  // 0xc8
    int field_cc;                                              // 0xcc
    union { unsigned nlocals; int localCount; };  // 0xd0
    tagSYMBOL **locals;                                        // 0xd4
    union { tagSYMBOL **args, **arguments; };  // 0xd8
    unsigned char field_dc;                                    // 0xdc
    union { unsigned token, tokenSymbol; };  // 0xe0
    union {  // 0xe4
        unsigned flags, flags_e4, attr, ehFlags, flagsE4, flags2_e4;
        int flags_int, flagsE4_int, flags_e4_int;
        unsigned char low, flags_e4_u8, flags_u8, byte_e4, flags_e4_b, flagsE4_u8;
        unsigned short flags_e4_u16;
        struct { char _ate4_flags_e6[2]; union { unsigned char flags_e6, flags_e6_u8; }; };
        struct { char _ate4_flags_e7[3]; unsigned char flags_e7; };
    };
    union {  // 0xe8
        unsigned flags_e8, flags2, flags_e8_u, attr2, moreFlags, flags3, flagsE8;
        int flags2_int, flagsE8_int, flags_e8_int, moreFlags_int;
        unsigned char flags_e8_u8;
    };
    tagSYMBOL *coldSymbol;                                     // 0xec
    unsigned coldStart;                                        // 0xf0
    unsigned coldLength;                                       // 0xf4
    tagSEPBLOCK *sepBlocks;                                    // 0xf8
    union { tagBLOCK *separated; int flags_fc; };  // 0xfc
    int field_100;                                             // 0x100
    int field_104;                                             // 0x104
    int field_108;                                             // 0x108
};
