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
        tagBLOCK *blocks_8_block, *limit, *entry_8, *firstBlock;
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
    union { int field_54; struct { char _at55_paramAdjustment[1]; signed char paramAdjustment; }; };  // 0x54
    union { unsigned frameReg, number, frameRegister_58, reserved; };  // 0x58
    union {  // 0x5c
        unsigned char flags_5c, flags_5c_u8, frameFlags, flags5c;
        unsigned flags_5c_u;
        struct { unsigned char ownAlignment : 1; };
        struct { unsigned char dynamic_5c : 1; };
    };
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
    union {  // 0x9c to 0xaf
        struct {
            union { unsigned char shadowFree; struct { char _at9c_homeCount[1]; unsigned char homeCount; }; };  // 0x9c
            int field_a0;                                              // 0xa0
            union {  // 0xa4
                int localsOffset, argumentBytes, argSize, alignment_a4, outArgs, argumentSize, outArgBytes;
                unsigned argumentArea;
            };
            union { int frameBytes, outgoingSize; };  // 0xa8
            union { int savedRegs; unsigned savedEarly, savedRegs_u; Tuple *shrinkWrap; };  // 0xac
        };
        struct { char _at9e_homes[2]; unsigned char homes[0x12]; };    // as many as the function has registers to save
        struct { char _ata2_field_a2[6]; unsigned char field_a2; };
    };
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
        // the same as single bits
        struct { unsigned e4_0 : 1; unsigned e4_1 : 1; unsigned e4_2 : 1; unsigned e4_3 : 1; unsigned e4_4 : 1;
            unsigned e4_5 : 1; unsigned e4_6 : 1; unsigned e4_7 : 1; unsigned e4_8 : 1; unsigned e4_9 : 5; unsigned e4_14 : 1;
            unsigned e4_15 : 17; };
        struct { unsigned flag0 : 1; unsigned flag1 : 1; unsigned : 1; unsigned field_e4_3 : 1; unsigned hasUnsafeUse : 1;
            unsigned hasEh : 1; unsigned isNaked : 1; unsigned hasNoFloat : 1; unsigned : 1; unsigned e4_9_e4 : 12;
            unsigned e4_21 : 1; unsigned e4_22 : 1; unsigned bit_23 : 1; unsigned bit_24 : 1; unsigned bit_25 : 1;
            unsigned e4_26 : 1; unsigned e4_27 : 1; unsigned e4_28 : 4; };
        struct { unsigned madeCopy : 1; unsigned needsCookie : 1; unsigned : 4; unsigned e4_6_e4 : 2; unsigned : 4;
            unsigned dynamic : 1; unsigned field_e4_13 : 1; unsigned : 2; unsigned isThunk : 1; unsigned field_e4_17 : 2;
            unsigned isPagePacked : 1; unsigned : 1; unsigned eh : 1; unsigned ehBefore : 1; unsigned e4_23 : 1;
            unsigned e4_24 : 1; unsigned e4_25 : 1; unsigned flag_4000000 : 1; unsigned : 2; unsigned preLowered : 1;
            unsigned codegenResult : 1; };
        struct { unsigned e4_0_e4 : 3; unsigned : 9; unsigned field_e4_12 : 1; unsigned : 3; unsigned endsInTailCall : 1;
            unsigned : 2; unsigned returns : 1; unsigned : 3; unsigned flag_e4_23 : 1; unsigned hasCxxEH : 1; unsigned : 1;
            unsigned bits_26 : 6; };
        struct { unsigned flags_lo : 7; unsigned : 12; unsigned field_e4_19 : 1; unsigned : 5; unsigned field_e4_25 : 4;
            unsigned skipCodegen : 1; unsigned field_e4_30 : 2; };
        struct { unsigned bits_0 : 21; unsigned : 8; unsigned field_e4_29 : 1; };
        struct { unsigned field_e4_0 : 5; unsigned : 2; unsigned field_e4_7 : 25; };
        struct { unsigned field_e4_0_12 : 12; unsigned : 1; unsigned field_e4_13_19 : 19; };
        struct { unsigned field_e4_0_13 : 13; unsigned : 7; unsigned field_e4_20 : 12; };
        struct { unsigned field_e4_0_16 : 16; };
        struct { unsigned field_e4_0_19 : 19; };
        struct { unsigned field_e4_0_24 : 24; };
        struct { unsigned field_e4_0_29 : 29; };
        struct { unsigned : 1; unsigned field_e4_1 : 31; };
        struct { unsigned char field_e4_0_5 : 5; unsigned char field_e4_5 : 1; unsigned char field_e4_6 : 2; };
    };
    union {  // 0xe8
        unsigned flags_e8, flags2, flags_e8_u, attr2, moreFlags, flags3, flagsE8;
        int flags2_int, flagsE8_int, flags_e8_int, moreFlags_int;
        unsigned char flags_e8_u8;
        // the same as single bits
        struct { unsigned e8_0 : 1; unsigned e8_1 : 1; unsigned e8_2 : 1; unsigned e8_3 : 1; unsigned usesXmm : 1;
            unsigned usesYmm : 1; unsigned : 8; unsigned e8_14 : 1; unsigned e8_15 : 10; unsigned e8_25 : 1; unsigned e8_26 : 5;
            unsigned e8_31 : 1; };
        struct { unsigned e8_0_e8 : 2; unsigned : 1; unsigned e8_3_e8 : 11; unsigned : 1; unsigned e8_15_e8 : 16; };
        struct { unsigned flags_0 : 4; unsigned e8_4 : 10; unsigned : 7; unsigned ignoresReturnUdt : 1; };
        struct { unsigned field_e8_0 : 21; };
        struct { unsigned : 23; unsigned hasOmp : 1; unsigned hasParallel : 1; };
        struct { unsigned : 16; unsigned bit16 : 1; };
    };
    tagSYMBOL *coldSymbol;                                     // 0xec
    unsigned coldStart;                                        // 0xf0
    unsigned coldLength;                                       // 0xf4
    tagSEPBLOCK *sepBlocks;                                    // 0xf8
    union { tagBLOCK *separated; int flags_fc; };  // 0xfc
    union { int field_100, checksum; };                        // 0x100
    union { int field_104; void *debugSections; };  // 0x104
    int field_108;                                             // 0x108
};
