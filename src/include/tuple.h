// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagPROBEINFO;
struct tagREGION;
struct tagBV;
enum tagMEMPOOL;

// Tuple::kind
enum {
    KIND_REG = 1,          // a register operand
    KIND_PAS = 0x0b,       // the set of memory locations a call or store may touch
    KIND_BLOCK = 0x19,     // start of a basic block
    KIND_LABEL = 0x1a,
};

// Tuple::flags
enum { TUPLE_IS_INSTR = 1 };

// c2 does not put a plain constructor in line in code that the profile saw rarely. A file whose original has the copy in
// line there too defines this as __forceinline before it includes the header.
// The original has these small functions as real functions in some object files and inlined in others, and some files
// let the compiler know that Init touches nothing else. A file that needs another form defines the name first.
#ifndef TUPLETYPE_INIT
#define TUPLETYPE_INIT
#endif
// c2's own FindUse and FindUseSym are known to change nothing in some files only.
#ifndef TUPLE_FINDUSE
#define TUPLE_FINDUSE
#endif
#ifndef TUPLETYPE_MAKE
#define TUPLETYPE_MAKE __forceinline
#endif
#ifndef TUPLETYPE_SIZE
#define TUPLETYPE_SIZE __forceinline
#endif
#ifndef TUPLETYPE_COPY
#define TUPLETYPE_COPY
#endif

enum TyBaseType;     // the files give these two their enumerators: they do not agree on the names yet
enum TyFEAlign;
struct tagCALLSIGNATURE;
struct tagCALLSIGNATURETYPE;
class TupleType {
public:
    union {
        unsigned bits;                              // bits 12..16: the base type
        struct { unsigned sizeBits : 12; unsigned baseBits : 5; unsigned alignBits : 15; };
        struct { unsigned sizeAndBase : 17; unsigned rest : 15; };
    };
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() {}                                  // sets nothing
    __forceinline explicit TupleType(unsigned value) : bits(value) {}
    __forceinline operator const unsigned long() const { return bits; }  // ??BTupleType@@QBE?BKXZ
    TUPLETYPE_COPY TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;    // ?IsCompatibleWith@TupleType@@QBEHV1@@Z

    // Members that files declared for themselves before they used this header, in the form most of them had.
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
    TUPLETYPE_SIZE unsigned short Size() const { return (unsigned short)bits & 0xfff; }
private:
    TUPLETYPE_INIT void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    TUPLETYPE_MAKE TupleType(TyBaseType base, unsigned short size) { Init(base, size, (TyFEAlign)0); }
    TUPLETYPE_MAKE TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    int CanEnreg() const;
    int GetIndex() const;
    __int64 MaxInt() const;
    __forceinline unsigned base() const { return (bits >> 12) & 0x1f; }
    __forceinline bool IsMultiByte() const { return BaseType() == 6 || BaseType() == 7; }
    __forceinline unsigned short ShortSize() const { return (unsigned short)bits & 0xfff; }
    __forceinline bool IsBase(unsigned base) const { return (bits & 0x1f000) == base << 12; }
    __int64 MinInt() const;
    __forceinline bool Is(TyBaseType base) const { return (bits & 0x1f000) == (unsigned)base << 12; }
    __forceinline bool IsBlock() const { return BaseType() == 6 || BaseType() == 7; }
    __forceinline bool isBlock() const { unsigned base = (bits >> 12) & 31; return base == 6 || base == 7; }
    __forceinline bool IsInteger() const { return (1 << Base() & 0x1e) != 0; }
    __forceinline bool IsAggregate() const { unsigned base = BaseType(); return base == 6 || base == 7; }
    __forceinline unsigned Bytes() const { return bits & 0xfff; }
    __forceinline int Bits() const { return (bits & 0xfff) * 8; }
    int IsLessPreciseThan(TupleType other) const;
    static __forceinline bool IsSame(const TupleType &a, const TupleType &b);
};

struct tagBLOCKINFO;
struct tagCALLDESCR;
struct tagCALLSITEINFO;
struct tagDOLOOP;
struct tagEHINFO;
struct tagEXCEPTINFO;
struct tagGLOBLIST;
struct tagGRAPHNODE;
struct tagLOCBLK;
struct tagPROBELABELINFO;
struct tagREF;
struct tagRICHTYPE;
struct tagSEGINFO;
struct tagSEHINFO;
struct tagSWITCHINFO;
struct tagSYMLIST;
struct tagTUPLELIST;
class Tuple {
public:
    typedef void (*Insert)(Tuple *, Tuple *);         // InsertBefore, InsertAfter ...: where a new tuple goes
    __forceinline Tuple() {}
    __forceinline Tuple(unsigned char k) { kind = k; }
    union {
        struct {
            void *vtable;
            Tuple *next;
            int opcode;
            unsigned char kind;
            unsigned char flags;
            unsigned char field_e;
            unsigned char condition;
        };
        // The same bytes under the other names and types that files used before they shared this definition.
        struct { Tuple *leaf; };
        struct { char field_0_0[0xc]; };
        struct { char field_0_0_0[0x10]; };
        struct { char fill_0[0xc]; };
        struct { char pad0[4]; };
        struct { char pad_00[0x0c]; };
        struct { char pad_00_0[0x04]; };
        struct { char pad_0[4]; };
        struct { char pad_0_0[8]; };
        struct { int field_0_i32; };
        struct { void *field_0; };
        struct { char _at4_field_4[4]; int field_4; };
        struct { char _at4_pad_04[4]; int pad_04; };
        struct { char _at8_field_8[8]; char field_8[4]; };
        struct { char _at8_opcodeBytes[8]; unsigned char opcodeBytes[4]; };
        struct { char _at8_opcode_u32[8]; unsigned opcode_u32; };
        struct { char _at8_pad_08[8]; char pad_08[0x04]; };
        struct { char _at8_pad_8[8]; char pad_8[4]; };
        struct { char _atc_field_c[12]; int field_c; };
        struct { char _atc_field_c_c[12]; char field_c_c[4]; };
        struct { char _atc_kindAndFlags[12]; int kindAndFlags; };
        struct { char _atc_pad_c[12]; char pad_c[4]; };
        struct { char _atd_emits[13]; unsigned char emits : 1; };
        struct { char _atd_field_d[13]; char field_d[3]; };
        struct { char _atd_field_d_d[13]; unsigned char field_d_d[3]; };
        struct { char _atd_field_d_d_d[13]; char field_d_d_d[2]; };
        struct { char _atd_flags_0[13]; unsigned char flags_0 : 7; };
        struct { char _atd_flags_d[13]; unsigned char flags_d; };
        struct { char _atd_iflags[13]; unsigned char iflags; };
        struct { char _atd_instr[13]; unsigned char instr : 1; };
        struct { char _atd_isInstr[13]; unsigned char isInstr : 1; };
        struct { char _atd_listed[13]; unsigned char listed : 1; };
        struct { char _atd_marks[13]; unsigned char marks; };
        struct { char _atd_pad[13]; char pad[3]; };
        struct { char _atd_pad_0d[13]; char pad_0d[0x03]; };
        struct { char _atd_pad_d[13]; char pad_d[3]; };
        struct { char _atd_bits_d[13]; unsigned char : 1; unsigned char bits_d : 2; };
        struct { char _atd_field_d_1[13]; unsigned char : 1; unsigned char field_d_1 : 7; };
        struct { char _atd_flag1[13]; unsigned char : 1; unsigned char flag1 : 1; };
        struct { char _atd_lockStep[13]; unsigned char : 2; unsigned char lockStep : 1; };
        struct { char _atd_pinned[13]; unsigned char : 3; unsigned char pinned : 1; };
        struct { char _atd_isGcPtrRef[13]; unsigned char : 7; unsigned char isGcPtrRef : 1; };
        struct { char _atd_isSigned[13]; unsigned char : 7; unsigned char isSigned : 1; };
        struct { char _ate_allocationFlags[14]; unsigned char allocationFlags; };
        struct { char _ate_field_e_0[14]; unsigned char field_e_0 : 1; };
        struct { char _ate_field_e_e[14]; char field_e_e[2]; };
        struct { char _ate_field_e_e_e[14]; unsigned char field_e_e_e[2]; };
        struct { char _ate_field_e_u16[14]; unsigned short field_e_u16; };
        struct { char _ate_flags_e[14]; unsigned char flags_e; };
        struct { char _ate_heap[14]; unsigned char heap : 1; };
        struct { char _ate_pad_0e[14]; char pad_0e[2]; };
        struct { char _ate_pad_e[14]; char pad_e[2]; };
        struct { char _ate_isRefPtr[14]; unsigned char : 1; unsigned char isRefPtr : 1; };
        struct { char _ate_field_e_2[14]; unsigned char : 2; unsigned char field_e_2 : 6; };
        struct { char _atf_branchFlags[15]; unsigned char branchFlags; };
        struct { char _atf_cc[15]; unsigned char cc : 5; };
        struct { char _atf_field_f[15]; unsigned char field_f; };
        struct { char _atf_typeSig[15]; unsigned char typeSig : 5; };
        struct { char _atf_type_f[15]; unsigned char type_f; };
        struct { char _atf_ccUnsigned[15]; unsigned char : 5; unsigned char ccUnsigned : 1; };
        struct { char _atf_conditionFlags[15]; unsigned char : 5; unsigned char conditionFlags : 3; };
        struct { char _atf_field_f_20[15]; unsigned char : 5; unsigned char field_f_20 : 1; };
        struct { char _atf_field_f_5[15]; unsigned char : 5; unsigned char field_f_5 : 3; };
        struct { char _atf_inverted[15]; unsigned char : 5; unsigned char inverted : 1; };
        struct { char _atf_sense[15]; unsigned char : 5; unsigned char sense : 1; };
        struct { char _atf_field_f_40[15]; unsigned char : 6; unsigned char field_f_40 : 2; };
        struct { char _atf_field_f_6[15]; unsigned char : 6; unsigned char field_f_6 : 2; };
    };
    TupleType type;
    union {
        struct {
            int field_14;
        };
        // The same bytes under the other names and types that files used before they shared this definition.
        struct { Tuple *instruction; };
        struct { Tuple *lastRef; };
        struct { Tuple *tail; };
        struct { char field_14_14[4]; };
        struct { char pad_14[4]; };
        struct { int caseHigh; };
        struct { unsigned char valueFlags; };
        struct { unsigned defFlags : 2; };
        struct { unsigned defKind : 2; };
        struct { unsigned field_14_u32; };
        struct { unsigned linkKind : 2; };
        struct { unsigned ssaBits; };
        struct { unsigned ssaKind : 2; };
        struct { unsigned ssaState : 2; };
        struct { unsigned tag : 2; };
        struct { unsigned : 2; unsigned defNo : 30; };
        struct { unsigned : 2; unsigned defNumber : 30; };
        struct { unsigned : 2; unsigned ssa : 30; };
        struct { unsigned : 2; unsigned ssaNumber : 30; };
        struct { unsigned : 2; unsigned valueNumber : 30; };
    };
    union {
        struct {
            union { Tuple *prev; Tuple *ud_link, *prev_18; };
            union { tagBLOCK *block; unsigned operandFlags; tagREGION *region; };
            unsigned short line;
            union { unsigned short field_22; unsigned short symbolTag; };
            union { int field_24; tagSYM *sym; unsigned short rangeNumber; struct { union { unsigned char field_24b, reached; }; union { unsigned char field_25; unsigned char cseState; }; }; };
            union { int field_28; tagSYM *reg; };
            union { int field_2c, ehState; tagSYM *indirectSym, *conditionSym; Tuple *parameters, *formals; };
            union { Tuple *src, *label_30; };
            Tuple *dst;
            // 0x38..0x57: what the code of several objects reads there (globopt, vect, pogoopt). Where two pull requests
            // disagreed, the type here is the one every user compiles with.
            int field_38;
            union { int field_3c; Tuple *condSetterList, *condition_3c; Tuple *inlineList; };  // also a vectoriser record or label number
            int field_40;
            int field_44;
            union { unsigned short field_48; unsigned short intrinNum; };
            unsigned short field_4a;
            int field_4c;
            int field_50;
            int field_54;
        };
        // The same bytes under the other names and types that files used before they shared this definition.
        struct { Tuple *caseLabel; };
        struct { Tuple *caseTarget; };
        struct { Tuple *def; };
        struct { Tuple *iv; };
        struct { Tuple *link; };
        struct { Tuple *previous; };
        struct { Tuple *source; };
        struct { Tuple *udLink; };
        struct { char field_18_18[0x10]; };
        struct { int field_18; };
        struct { int pad_18; };
        struct { unsigned candidate; };
        struct { unsigned definition; };
        struct { unsigned hash; };
        struct { unsigned position; };
        struct { unsigned token; };
        struct { unsigned weight; };
        struct { void *field_18_ptr; };
        struct { char _at1a_cost[2]; unsigned char cost; };
        struct { char _at1c_bits[4]; int bits; };
        struct { char _at1c_block_ptr[4]; void *block_ptr; };
        struct { char _at1c_compareFlags[4]; unsigned compareFlags; };
        struct { char _at1c_exponent[4]; unsigned exponent : 4; };
        struct { char _at1c_field_1c[4]; int field_1c; };
        struct { char _at1c_field_1c_0[4]; unsigned field_1c_0 : 14; };
        struct { char _at1c_field_1c_1c[4]; char field_1c_1c[8]; };
        struct { char _at1c_field_1c_1c_1c[4]; char field_1c_1c_1c[0xc]; };
        struct { char _at1c_field_1c_byte[4]; unsigned char field_1c_byte; };
        struct { char _at1c_field_1c_lo[4]; unsigned field_1c_lo : 4; };
        struct { char _at1c_flag_1c[4]; unsigned char flag_1c; };
        struct { char _at1c_flags2[4]; unsigned flags2; };
        struct { char _at1c_flags_1c[4]; unsigned flags_1c; };
        struct { char _at1c_leafFlags[4]; unsigned leafFlags; };
        struct { char _at1c_memFlags[4]; unsigned memFlags; };
        struct { char _at1c_operandFlagsLow[4]; unsigned char operandFlagsLow; };
        struct { char _at1c_operandFlags_0[4]; unsigned operandFlags_0 : 8; };
        struct { char _at1c_isUnordered[4]; unsigned char isUnordered : 1; };
        struct { char _at1c_segmentPrefix[4]; unsigned : 4; unsigned field_1c_4_2 : 2; unsigned : 4; unsigned segmentPrefix : 3; };
        struct { char _at1c_operandFlags_u8[4]; unsigned char operandFlags_u8; };
        struct { char _at1c_pad2[4]; char pad2[0xc]; };
        struct { char _at1c_pad_1c[4]; char pad_1c[8]; };
        struct { char _at1c_props[4]; int props; };
        struct { char _at1c_scale[4]; unsigned scale : 4; };
        struct { char _at1c_useFlags[4]; unsigned char useFlags; };
        struct { char _at1c_field_1c_4[4]; unsigned : 4; unsigned field_1c_4 : 28; };
        struct { char _at1c_field_1c_hi[4]; unsigned : 4; unsigned field_1c_hi : 28; };
        struct { char _at1c_isAddress[4]; unsigned : 6; unsigned isAddress : 1; };
        struct { char _at1c_mustCopy[4]; unsigned : 6; unsigned mustCopy : 1; };
        struct { char _at1c_field_1c_7[4]; unsigned : 7; unsigned field_1c_7 : 25; };
        struct { char _at1c_isMemRefReg[4]; unsigned : 7; unsigned isMemRefReg : 1; };
        struct { char _at1c_isSingleUse[4]; unsigned : 7; unsigned isSingleUse : 1; };
        struct { char _at1c_singleUse[4]; unsigned : 7; unsigned singleUse : 1; };
        struct { char _at1c_flag_8[4]; unsigned : 8; unsigned flag_8 : 1; };
        struct { char _at1c_isVolatile[4]; unsigned : 8; unsigned isVolatile : 1; };
        struct { char _at1c_scaled[4]; unsigned : 8; unsigned scaled : 1; };
        struct { char _at1c_field_1c_9[4]; unsigned : 9; unsigned field_1c_9 : 23; };
        struct { char _at1c_operandFlags_9[4]; unsigned : 9; unsigned operandFlags_9 : 4; };
        struct { char _at1c_aligned[4]; unsigned : 13; unsigned aligned : 1; };
        struct { char _at1c_flag_13[4]; unsigned : 13; unsigned flag_13 : 1; };
        struct { char _at1c_field_1c_14[4]; unsigned : 14; unsigned field_1c_14 : 4; };
        struct { char _at1c_isRegionConst[4]; unsigned : 17; unsigned isRegionConst : 1; };
        struct { char _at1c_field_1c_18[4]; unsigned : 18; unsigned field_1c_18 : 14; };
        struct { char _at1d_field_1d[5]; char field_1d[7]; };
        struct { char _at1d_pad_1d[5]; char pad_1d[7]; };
        struct { char _at1e_field_1e[6]; unsigned char field_1e; };
        struct { char _at20_field_20[8]; int field_20; };
        struct { char _at20_field_20_20[8]; char field_20_20[4]; };
        struct { char _at20_field_20_20_20[8]; char field_20_20_20[8]; };
        struct { char _at20_field_20_u32[8]; unsigned field_20_u32; };
        struct { char _at20_lineAndTag[8]; unsigned lineAndTag; };
        struct { char _at20_lineOffset[8]; unsigned short lineOffset; };
        struct { char _at20_line_i32[8]; int line_i32; };
        struct { char _at20_pad_20[8]; char pad_20[4]; };
        struct { char _at20_richType[8]; tagRICHTYPE *richType; };
        struct { char _at22_field_22_22[10]; char field_22_22[2]; };
        struct { char _at22_field_22_22_22[10]; char field_22_22_22[6]; };
        struct { char _at22_field_22_i16[10]; short field_22_i16; };
        struct { char _at22_pad_22[10]; char pad_22[2]; };
        struct { char _at24_address[12]; unsigned address; };
        struct { char _at24_barrierFlag[12]; unsigned char barrierFlag; };
        struct { char _at24_bv[12]; tagBV *bv; };
        struct { char _at24_clobbers[12]; tagBV *clobbers; };
        struct { char _at24_counted[12]; bool counted; };
        struct { char _at24_dead[12]; unsigned char dead; };
        struct { char _at24_depth[12]; short depth; };
        struct { char _at24_done[12]; unsigned char done; };
        struct { char _at24_epilogueKind[12]; unsigned char epilogueKind; };
        struct { char _at24_feSym[12]; tagSYMBOL *feSym; };
        struct { char _at24_symbol_24[12]; tagSYMBOL *symbol_24; };
        struct { char _at24_field_24_24[12]; char field_24_24[4]; };
        struct { char _at24_field_24_bool[12]; bool field_24_bool; };
        struct { char _at24_field_24_byte[12]; unsigned char field_24_byte; };
        struct { char _at24_field_24_i8[12]; char field_24_i8; };
        struct { char _at24_field_24_ptr[12]; void *field_24_ptr; };
        struct { char _at24_field_24_tuple[12]; Tuple *field_24_tuple; };
        struct { char _at24_first[12]; Tuple *first; };
        struct { char _at24_function[12]; tagSYMBOL *function; };
        struct { char _at24_global[12]; tagSYMBOL *global; };
        struct { char _at24_group[12]; unsigned short group; };
        struct { char _at24_inlineOp[12]; tagSYM *inlineOp; };
        struct { char _at24_isInlined[12]; unsigned short isInlined; };
        struct { char _at24_killed[12]; tagBV *killed; };
        struct { char _at24_length[12]; unsigned char length; };
        struct { char _at24_locations[12]; int locations; };
        struct { char _at24_mark[12]; unsigned char mark; };
        struct { char _at24_mode[12]; unsigned char mode; };
        struct { char _at24_noKills[12]; unsigned char noKills; };
        struct { char _at24_order[12]; int order; };
        struct { char _at24_pad_24[12]; char pad_24; };
        struct { char _at24_padding[12]; unsigned char padding; };
        struct { char _at24_pasIndex[12]; unsigned pasIndex; };
        struct { char _at24_pasNumber[12]; unsigned pasNumber; };
        struct { char _at24_pas_u32[12]; unsigned pas_u32; };
        struct { char _at24_pendingFolds[12]; unsigned char pendingFolds; };
        struct { char _at24_phiLive[12]; unsigned char phiLive; };
        struct { char _at24_pragmaStart[12]; unsigned char pragmaStart; };
        struct { char _at24_rangeBytes[12]; unsigned char rangeBytes[2]; };
        struct { char _at24_real[12]; int real[1]; };
        struct { char _at24_ref[12]; tagREF *ref; };
        struct { char _at24_regSet[12]; tagBV *regSet; };
        struct { char _at24_registers[12]; tagBV *registers; };
        struct { char _at24_regs[12]; tagBV *regs; };
        struct { char _at24_section[12]; unsigned char section; };
        struct { char _at24_setIndex[12]; unsigned setIndex; };
        struct { char _at24_set[12]; tagBV *set; };
        struct { char _at24_sideEffects[12]; unsigned char sideEffects[4]; };
        struct { char _at24_size[12]; unsigned char size; };
        struct { char _at24_splitFlags[12]; unsigned char splitFlags; };
        struct { char _at24_split[12]; unsigned char split; };
        struct { char _at24_stackDepth[12]; unsigned short stackDepth; };
        struct { char _at24_sym24[12]; tagSYM *sym24; };
        struct { char _at24_symByte[12]; unsigned char symByte; };
        struct { char _at24_symSet[12]; unsigned symSet; };
        struct { char _at24_symTuple[12]; Tuple *symTuple; };
        struct { char _at24_symbol[12]; tagSYMBOL *symbol; };
        struct { char _at24_tableIndex[12]; unsigned short tableIndex; };
        struct { char _at24_tree[12]; unsigned char tree; };
        struct { char _at24_untyped[12]; unsigned short untyped; };
        struct { char _at24_useless[12]; unsigned char useless; };
        struct { char _at24_usesUndefined[12]; unsigned char usesUndefined; };
        struct { char _at24_uses[12]; unsigned char uses; };
        struct { char _at24_visited[12]; unsigned char visited; };
        struct { char _at25_assignKind[13]; unsigned char assignKind; };
        struct { char _at25_assigns[13]; unsigned char assigns; };
        struct { char _at25_defState[13]; unsigned char defState; };
        struct { char _at25_field_25_25[13]; char field_25_25[3]; };
        struct { char _at25_isArtificial[13]; unsigned char isArtificial; };
        struct { char _at25_noRefs[13]; unsigned char noRefs; };
        struct { char _at25_operation[13]; unsigned char operation; };
        struct { char _at25_secondary_opcode[13]; unsigned char secondary_opcode; };
        struct { char _at25_sets[13]; unsigned char sets; };
        struct { char _at25_state[13]; unsigned char state; };
        struct { char _at25_useKind[13]; unsigned char useKind; };
        struct { char _at25_visitedAgain[13]; unsigned char visitedAgain; };
        struct { char _at26_field_26[14]; unsigned char field_26; };
        struct { char _at26_instrFlags[14]; unsigned char instrFlags; };
        struct { char _at27_field_27[15]; unsigned char field_27; };
        struct { char _at28_access[16]; int access; };
        struct { char _at28_aliasSet[16]; int aliasSet; };
        struct { char _at28_bb[16]; tagBLOCK *bb; };
        struct { char _at28_blockInfo[16]; tagBLOCKINFO *blockInfo; };
        struct { char _at28_blockOf[16]; tagBLOCK *blockOf; };
        struct { char _at28_branches[16]; Tuple *branches; };
        struct { char _at28_byteValue[16]; char byteValue; };
        struct { char _at28_call[16]; tagCALLSITEINFO *call; };
        struct { char _at28_callee[16]; tagSYMBOL *callee; };
        struct { char _at28_caseCount[16]; int caseCount; };
        struct { char _at28_constValue[16]; __int64 constValue; };
        struct { char _at28_constant[16]; __int64 constant; };
        struct { char _at28_effects[16]; tagSYMLIST *effects; };
        struct { char _at28_entry[16]; tagSYM *entry; };
        struct { char _at28_evaluated[16]; Tuple *evaluated; };
        struct { char _at28_field_28_28[16]; char field_28_28[8]; };
        struct { char _at28_field_28_28_28[16]; int field_28_28_28[2]; };
        struct { char _at28_funclet[16]; Tuple *funclet; };
        struct { char _at28_icon_value[16]; __int64 icon_value; };
        struct { char _at28_iconst[16]; __int64 iconst; };
        struct { char _at28_imm[16]; __int64 imm; };
        struct { char _at28_immediate[16]; __int64 immediate; };
        struct { char _at28_indirPas[16]; unsigned indirPas; };
        struct { char _at28_indirectPas[16]; unsigned indirectPas; };
        struct { char _at28_info[16]; tagSWITCHINFO *info; };
        struct { char _at28_inlineDepth[16]; int inlineDepth; };
        struct { char _at28_inlinee[16]; tagSYMBOL *inlinee; };
        struct { char _at28_intValue[16]; int intValue; };
        struct { char _at28_integer[16]; __int64 integer; };
        struct { char _at28_ivalLo[16]; unsigned ivalLo; };
        struct { char _at28_ival[16]; __int64 ival; };
        struct { char _at28_labelBlock[16]; tagBLOCK *labelBlock; };
        struct { char _at28_locals[16]; tagSYM *locals; };
        struct { char _at28_longValue[16]; __int64 longValue; };
        struct { char _at28_lowValue[16]; int lowValue; };
        struct { char _at28_low[16]; int low; };
        struct { char _at28_memoryPas[16]; unsigned memoryPas; };
        struct { char _at28_node[16]; tagGRAPHNODE *node; };
        struct { char _at28_number[16]; __int64 number; };
        struct { char _at28_owner[16]; tagBLOCK *owner; };
        struct { char _at28_pad_28[16]; char pad_28[8]; };
        struct { char _at28_pas[16]; unsigned pas; };
        struct { char _at28_pragmaData[16]; void *pragmaData; };
        struct { char _at28_probeInfo[16]; tagPROBEINFO *probeInfo; };
        struct { char _at28_probe[16]; tagPROBEINFO *probe; };
        struct { char _at28_profile[16]; Tuple *profile; };
        struct { char _at28_reg_ptr[16]; void *reg_ptr; };
        struct { char _at28_scopeSymbols[16]; tagSYMLIST *scopeSymbols; };
        struct { char _at28_segment[16]; tagSYMBOL *segment; };
        struct { char _at28_shortValue[16]; short shortValue; };
        struct { char _at28_splitSet[16]; tagBV *splitSet; };
        struct { char _at28_start[16]; tagBLOCK *start; };
        struct { char _at28_sym28[16]; tagSYM *sym28; };
        struct { char _at28_symbols[16]; tagSYMLIST *symbols; };
        struct { char _at28_val64[16]; unsigned __int64 val64; };
        struct { char _at28_value16[16]; unsigned short value16; };
        struct { char _at28_value32[16]; int value32; };
        struct { char _at28_value64[16]; __int64 value64; };
        struct { char _at28_valueLo[16]; int valueLo; };
        struct { char _at28_valueLow[16]; int valueLow; };
        struct { char _at28_value[16]; __int64 value; };
        struct { char _at28_value_u64[16]; unsigned __int64 value_u64; };
        struct { char _at2c_addressSym[20]; tagSYM *addressSym; };
        struct { char _at2c_args[20]; Tuple *args; };
        struct { char _at2c_assigned[20]; tagSYM *assigned; };
        struct { char _at2c_baseSym[20]; tagSYM *baseSym; };
        struct { char _at2c_blk[20]; tagBLOCK *blk; };
        struct { char _at2c_dataSym[20]; Tuple *dataSym; };
        struct { char _at2c_enclosingTry[20]; Tuple *enclosingTry; };
        struct { char _at2c_exit[20]; Tuple *exit; };
        struct { char _at2c_field_2c_2c[20]; char field_2c_2c[4]; };
        struct { char _at2c_field_2c_2c_2c[20]; unsigned char field_2c_2c_2c[4]; };
        struct { char _at2c_field_2c_u32[20]; unsigned field_2c_u32; };
        struct { char _at2c_high[20]; int high; };
        struct { char _at2c_home[20]; Tuple *home; };
        struct { char _at2c_indirectLeaf[20]; Tuple *indirectLeaf; };
        struct { char _at2c_indirectSym_ptr[20]; void *indirectSym_ptr; };
        struct { char _at2c_indirect[20]; tagSYM *indirect; };
        struct { char _at2c_labelDst[20]; Tuple *labelDst; };
        struct { char _at2c_labelSym[20]; tagSYMBOL *labelSym; };
        struct { char _at2c_labelSymbol[20]; tagSYMBOL *labelSymbol; };
        struct { char _at2c_label[20]; tagSYMBOL *label; };
        struct { char _at2c_lexicalBlock[20]; tagLOCBLK *lexicalBlock; };
        struct { char _at2c_loadedSym[20]; tagSYM *loadedSym; };
        struct { char _at2c_pad3[20]; char pad3[4]; };
        struct { char _at2c_pad_2c[20]; char pad_2c[4]; };
        struct { char _at2c_params[20]; Tuple *params; };
        struct { char _at2c_parent[20]; void *parent; };
        struct { char _at2c_phiBlock[20]; tagBLOCK *phiBlock; };
        struct { char _at2c_references[20]; Tuple *references; };
        struct { char _at2c_regionLabel[20]; Tuple *regionLabel; };
        struct { char _at2c_seg[20]; tagSEGINFO *seg; };
        struct { char _at2c_splits[20]; tagGLOBLIST *splits; };
        struct { char _at2c_statement[20]; tagBLOCK *statement; };
        struct { char _at2c_valueHi[20]; int valueHi; };
        struct { char _at2c_valueHigh[20]; int valueHigh; };
        struct { char _at2c_valueSym[20]; tagSYM *valueSym; };
        struct { char _at2c_widenBlock[20]; tagBLOCK *widenBlock; };
        struct { char _at30_baseReg[24]; Tuple *baseReg; };
        struct { char _at30_base[24]; Tuple *base; };
        struct { char _at30_field_30[24]; char field_30[0xc]; };
        struct { char _at30_field_30_30[24]; char field_30_30[4]; };
        struct { char _at30_field_30_30_30[24]; char field_30_30_30[0x13]; };
        struct { char _at30_pad_30[24]; char pad_30[0x10]; };
        struct { char _at30_refs[24]; Tuple *refs; };
        struct { char _at30_results[24]; Tuple *results; };
        struct { char _at30_splitMask[24]; unsigned splitMask; };
        struct { char _at30_srcs[24]; Tuple *srcs; };
        struct { char _at34_aliases[28]; Tuple *aliases; };
        struct { char _at34_field_34[28]; char field_34[8]; };
        struct { char _at34_field_34_i32[28]; int field_34_i32; };
        struct { char _at34_indexReg[28]; Tuple *indexReg; };
        struct { char _at34_index[28]; Tuple *index; };
        struct { char _at34_labels[28]; Tuple *labels; };
        struct { char _at34_pad34[28]; char pad34[8]; };
        struct { char _at34_pad_34[28]; char pad_34[8]; };
        struct { char _at38_displacement[32]; int displacement; };
        struct { char _at38_expressionFlags[32]; unsigned char expressionFlags; };
        struct { char _at38_field_38_38[32]; char field_38_38[0x10]; };
        struct { char _at38_field_38_38_38[32]; char field_38_38_38[4]; };
        struct { char _at38_flags_38[32]; unsigned char flags_38; };
        struct { char _at38_labelInfo[32]; tagPROBELABELINFO *labelInfo; };
        struct { char _at38_offset[32]; int offset; };
        struct { char _at38_pad_38[32]; char pad_38[4]; };
        struct { char _at38_pad_38b[32]; char pad_38b[4]; };
        struct { char _at39_field_39[33]; char field_39[7]; };
        struct { char _at3c_align[36]; unsigned char align; };
        struct { char _at3c_alignment[36]; unsigned char alignment; };
        struct { char _at3c_asmCode[36]; Tuple *asmCode; };
        struct { char _at3c_asmOperands[36]; Tuple *asmOperands; };
        struct { char _at3c_callDescr[36]; tagCALLDESCR *callDescr; };
        struct { char _at3c_callSite[36]; tagSYMBOL *callSite; };
        struct { char _at3c_condSetter[36]; Tuple *condSetter; };
        struct { char _at3c_condSetters[36]; Tuple *condSetters; };
        struct { char _at3c_conditionCode[36]; unsigned char conditionCode; };
        struct { char _at3c_copy[36]; Tuple *copy; };
        struct { char _at3c_defaultLabel[36]; Tuple *defaultLabel; };
        struct { char _at3c_dst_3c[36]; Tuple *dst_3c; };
        struct { char _at3c_eh[36]; tagEHINFO *eh; };
        struct { char _at3c_exceptFlags[36]; unsigned char exceptFlags; };
        struct { char _at3c_exceptInfo[36]; tagEXCEPTINFO *exceptInfo; };
        struct { char _at3c_except[36]; tagEXCEPTINFO *except; };
        struct { char _at3c_exitLabel[36]; Tuple *exitLabel; };
        struct { char _at3c_fallback[36]; Tuple *fallback; };
        struct { char _at3c_field_3b[36]; unsigned field_3b; };
        struct { char _at3c_field_3cB[36]; unsigned char field_3cB; };
        struct { char _at3c_field_3c_ptr[36]; void *field_3c_ptr; };
        struct { char _at3c_field_3c_u8[36]; unsigned char field_3c_u8; };
        struct { char _at3c_flags3[36]; unsigned flags3; };
        struct { char _at3c_helper[36]; tagSYMBOL *helper; };
        struct { char _at3c_intrinCondition[36]; unsigned char intrinCondition; };
        struct { char _at3c_last[36]; Tuple *last; };
        struct { char _at3c_level[36]; int level; };
        struct { char _at3c_list[36]; Tuple *list; };
        struct { char _at3c_loop[36]; Tuple *loop; };
        struct { char _at3c_marked[36]; tagTUPLELIST *marked; };
        struct { char _at3c_members[36]; Tuple *members; };
        struct { char _at3c_moveCondition[36]; unsigned char moveCondition; };
        struct { char _at3c_operandCondition[36]; unsigned char operandCondition; };
        struct { char _at3c_pad_3c[36]; char pad_3c[6]; };
        struct { char _at3c_parts[36]; tagDOLOOP *parts; };
        struct { char _at3c_relation[36]; unsigned char relation; };
        struct { char _at3c_scopeEntryKill[36]; unsigned char scopeEntryKill : 1; };
        struct { char _at3c_scope[36]; void *scope; };
        struct { char _at3c_sehInfo[36]; tagSEHINFO *sehInfo; };
        struct { char _at3c_seh[36]; tagSEHINFO *seh; };
        struct { char _at3c_setCondition[36]; unsigned char setCondition; };
        struct { char _at3c_target[36]; Tuple *target; };
        struct { char _at3c_where[36]; Tuple *where; };
        struct { char _at3c_securitySideEffect[36]; unsigned char : 1; unsigned char securitySideEffect : 1; };
        struct { char _at3d_field_3d[37]; char field_3d[3]; };
        struct { char _at3d_field_3d_3d[37]; char field_3d_3d[0xb]; };
        struct { char _at3d_unordered[37]; bool unordered; };
        struct { char _at3e_field_3e[38]; unsigned char field_3e; };
        struct { char _at3f_field_3f[39]; unsigned char field_3f; };
        struct { char _at40_cases[40]; Tuple *cases; };
        struct { char _at40_convention[40]; unsigned char convention; };
        struct { char _at40_elem[40]; unsigned short elem; };
        struct { char _at40_elementSize[40]; unsigned short elementSize; };
        struct { char _at40_field_40_40[40]; char field_40_40[8]; };
        struct { char _at40_field_40_40_40[40]; int field_40_40_40[2]; };
        struct { char _at40_field_40_u8[40]; unsigned char field_40_u8; };
        struct { char _at40_pad_40[40]; char pad_40[0x08]; };
        struct { char _at40_targets[40]; Tuple *targets; };
        struct { char _at40_width[40]; unsigned short width; };
        struct { char _at41_callFlags_u8[41]; unsigned char callFlags_u8; };
        struct { char _at41_field_41[41]; unsigned char field_41; };
        struct { char _at41_flags41[41]; unsigned char flags41; };
        struct { char _at41_flags_41[41]; unsigned char flags_41; };
        struct { char _at41_flag_41_2[41]; unsigned char : 2; unsigned char flag_41_2 : 1; };
        struct { char _at41_flag_41_3[41]; unsigned char : 3; unsigned char flag_41_3 : 1; };
        struct { char _at42_field_42[42]; char field_42[6]; };
        struct { char _at43_callFlags[43]; unsigned char callFlags; };
        struct { char _at43_field_43[43]; char field_43[5]; };
        struct { char _at43_isEncoded[43]; unsigned char isEncoded : 1; };
        struct { char _at43_lineFlags[43]; unsigned char lineFlags; };
        struct { char _at44_field_44_44[44]; char field_44_44[8]; };
        struct { char _at44_indexTable[44]; Tuple *indexTable; };
        struct { char _at47_labelFlags[47]; unsigned char labelFlags; };
        struct { char _at48_argumentBytes[48]; unsigned argumentBytes; };
        struct { char _at48_callFlags48[48]; unsigned char callFlags48; };
        struct { char _at48_id[48]; unsigned short id; };
        struct { char _at48_intrinsic[48]; unsigned short intrinsic; };
        struct { char _at48_jumpTable[48]; Tuple *jumpTable; };
        struct { char _at48_labelTable[48]; Tuple *labelTable; };
        struct { char _at48_op[48]; unsigned short op; };
        struct { char _at48_stackArgSize[48]; int stackArgSize; };
        struct { char _at4a_field_4a_u8[50]; unsigned char field_4a_u8; };
        struct { char _at4b_field_4b[51]; unsigned char field_4b; };
        struct { char _at4c_site[52]; unsigned short site; };
        struct { char _at50_field_50_0[56]; unsigned char field_50_0 : 1; };
        struct { char _at50_isSparse[56]; unsigned char isSparse : 1; };
        struct { char _at50_isSubSwitch[56]; unsigned isSubSwitch : 1; };
        struct { char _at50_switchFlags[56]; unsigned char switchFlags; };
        struct { char _at50_noDefault[56]; unsigned char : 1; unsigned char noDefault : 1; };
    };

    Tuple *get_src();
    Tuple *get_dst();
    Tuple *get_ud_link();
    Tuple *get_condSetterList();
    tagSYM *get_sym();
    tagSYM *get_reg();
    unsigned long get_opcode();
    unsigned char get_kind();
    unsigned short get_intrinNum();
    TupleType &get_tupleType();
    unsigned short get_tupleTypeSize();
    void set_ssa_DefNo(unsigned value);

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindNextLoweredInstr(Tuple *);
    static Tuple *FindPrevLoweredInstr(Tuple *);
    static Tuple *FindNextOpcode(Tuple *, unsigned long, unsigned long);
    static tagSYM *GetParameter(Tuple *, int);
    static int NumberTuplesInRange(Tuple *, Tuple *);
    static void UnlinkList(Tuple *, Tuple *);
    static void InsertListBefore(Tuple *, Tuple *, Tuple *);
    static void Replace(Tuple *, Tuple *);
    static Tuple *InlineTupList(Tuple *);
    static void TransferDsts(Tuple *, Tuple *);
    static void SetKind(Tuple *, unsigned char);
    static void ChangeToExtract(Tuple *);
    static void ChangeToAddress(Tuple *);
    static Tuple *ChangeToReg(Tuple *, tagSYM *);
    static void SetSymbolTag(Tuple *, tagSYM *);
    static tagSYM *GetSymbolTag(Tuple *);
    static tagSYM *GetSymRef(Tuple *);
    static void AppendSdsuDst(Tuple *, Tuple *);
    static unsigned char QueryDefsLeaf(Tuple *, Tuple *);
    static int HasVolatile(Tuple *);
    static int HasVolatileSrc(Tuple *);
    static int HasVolatileDst(Tuple *);
    static int HasVolatilePASSrc(Tuple *);
    static int HasVolatilePASDst(Tuple *);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *InsertAfterLeaf(Tuple *instr, Tuple *after, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);
    static void SetLinenumbers(Tuple *first, Tuple *end);
    static unsigned char IsOpcodeCommutative(unsigned long op);
    static unsigned char IsShiftOp(Tuple *t);
    static Tuple *HoistLeaf(Tuple *t, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static Tuple *FindNextInstrBB(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeSwitch(unsigned long opcode, TupleType type, Tuple *src, Tuple *target,
                             Tuple *extra, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static tagBLOCK *FindBlock(Tuple *t);
    static void SetInstrBlock(tagFUNC *func);
    static void SetInstrBlockInRange(Tuple *first, Tuple *last);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static tagSYMBOL *GetCallFeSym(Tuple *t);
    static int CallReferenceTooBigPasIndex(Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeUnaryNoDst(unsigned long opcode, TupleType type, Tuple *t,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall MakeRegSet(tagBV *bv);
    static Tuple *__fastcall AppendDst(Tuple *a, Tuple *b);
    static void __fastcall RemoveDst(Tuple *a, Tuple *b);
    void set_isGcPtrRef(unsigned char v);
    void set_wasZeroTripTested(unsigned char v);
    static Tuple *InsertSrc1(Tuple *instr, Tuple *leaf);
    static int IsBeforeTup(Tuple *a, Tuple *b);
    static Tuple *FindAnAdjacentLabel(Tuple *t);
    static Tuple *FindPrevBB(Tuple *t, unsigned char kind);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *FindPrevOpcode(Tuple *t, unsigned long opcode);
    static Tuple *FindNextOp(Tuple *t);
    static Tuple *FindPrevInstrEBB(Tuple *t);
    static Tuple *FindNextLabelOrInstrBB(Tuple *t);
    static Tuple *PrevLabelOrBranch(Tuple *t);
    static int IsInBranchList(Tuple *t, Tuple *label);
    static Tuple *FindReg(Tuple *list, tagSYM *reg);
    static int ListUsesRegInternal(Tuple *list, tagSYM *reg);
    static Tuple *FindNextOpcodeBB(Tuple *t, unsigned long opcode);
    static Tuple *FindPrevOpcodeBB(Tuple *t, unsigned long opcode);
    static Tuple *GetListHead(Tuple *t);
    static Tuple *GetListTail(Tuple *t);
    static Tuple *ReverseList(Tuple *list);
    static void Unlink(Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void SwapSrcs(Tuple *t);
    static int IsCmov(Tuple *t);
    static unsigned char IsOpcodeAssertion(unsigned long opcode);
    static unsigned char QuerySideEffect(Tuple *t);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char);
    static Tuple *FindDef(Tuple *t, Tuple *leaf, Tuple **out);
    // noalias: the call does not keep the address, so the slot of what `out` points to is free again after its last use.
    __declspec(noalias) static Tuple *FindDefSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static int GetParameterNumber(Tuple *t, Tuple *param);
    static int GetParameterNumberFromSym(Tuple *t, tagSYM *sym);
    static Tuple *FindPrevPragmaEBB(Tuple *t);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *info);
    static unsigned char SkipPas(Tuple **p);

    // More of Tuple's own helpers, used by pogoopt.obj. Declarations only; no change to the layout above.
    static Tuple *FindPrevInstrBB(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindNextOpcodeBB(Tuple *t, unsigned long, unsigned long);
    static Tuple *FindNextInstr(Tuple *t);
    static void Remove(Tuple *t, int how);
    static Tuple *FindPrevInstr(Tuple *t);
    static void MoveAfter(Tuple *where, Tuple *t);
    static void MoveBefore(Tuple *where, Tuple *t);
    static void InvertCBranch(Tuple *t);
    static void InvertCBranchCondCode(Tuple *t);
    static void RemoveFromCondSetterList(Tuple *branch, Tuple *setter);
    static void RemoveBranch(Tuple *branch);
    static void RemoveEx(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int);
    static int HasBranchLabel(Tuple *t);
    static int HasFallThrough(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static int ListUsesReg(Tuple *t, struct tagSYM *);

    // The makers of register and symbol operands, and the setter of a tuple's region: what ncolormd.obj calls to
    // put a physical register into the instruction stream. Declarations only, as above; the public names give the
    // signatures.
    static Tuple *MakeReg(unsigned long reg, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    void set_region(tagREGION *region);

    // What interf.obj calls to give a tuple the symbol sets of a PAS. Declarations only, as above.
    static Tuple *AppendSrcSymSet(Tuple *t, unsigned pas);
    static Tuple *AppendDstSymSet(Tuple *t, unsigned pas);

    // The address of a symbol's data as an operand (interf.obj's CreateRestrictUserVarDef). Declaration only.
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);

    // Fleet wave 4a: what the functions of that wave call. Declarations only; no change to the layout above.
    static Tuple *MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *MakePragma(unsigned long code);   // ?MakePragma@Tuple@@SIPAV1@K@Z
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned int n, unsigned char cc);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *MakeBlock();
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b);
    static void ChangeSDSUtoSDMU(Tuple *t);
    static void FreeList(Tuple *t);
    static Tuple *MakeFloatConst(TupleType type, struct s_realt *r);
    static Tuple *CopyUniqueList(Tuple *t, Tuple **p);
    static Tuple *MakeInstr(unsigned long op, TupleType type,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *t);
    static Tuple *AppendSrc(Tuple *a, Tuple *b);
    TUPLE_FINDUSE static Tuple *FindUse(Tuple *t, Tuple **out);
    static void RemoveFromBranchList(Tuple *list, Tuple *t);
    static Tuple *AddToBranchList(Tuple *a, Tuple *b);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpVar(TupleType type);
    // Fleet wave 4b: what the functions of that wave call, in the form their public names give. Declarations only;
    // no change to the layout above.
    static int CmpInstrs(Tuple *a, Tuple *b);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
    static Tuple *MakeHshSym(unsigned long op, TupleType type, Tuple *a, Tuple *b);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    TUPLE_FINDUSE static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *PrependSrc(Tuple *t, Tuple *a);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakePhysRegTmpReg(unsigned long reg, TupleType type);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *FindMemRef(Tuple *user, Tuple *use, Tuple **ref);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *MakeSymSet(unsigned pas);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e,
                                unsigned short n, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static int QueryCallSideEffect(Tuple *call);
    static int QueryCallSsrSideEffect(tagSYMBOL *callee);
    static void SetManagedInfoFromTuple(Tuple *to, Tuple *from);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *t);
    static void RemoveRange(Tuple *first, Tuple *last);
    static void MoveRangeBefore(Tuple *where, Tuple *first, Tuple *last);
    static void RemoveLabel(Tuple *t);
    static void RemoveNBRefLabel(Tuple *label);
    static Tuple *GetCopiedLabel(Tuple *label, Tuple *first, Tuple *copy);
    static tagREGION *GetRegion(Tuple *t);
    static unsigned char LeafListsAreEquivalent(Tuple *a, Tuple *b);
    static unsigned char AreSameFinalLeaf(Tuple *a, Tuple *b);
    static Tuple *GetListTailBeforeAuxiliaries(Tuple *list);
    static void UnlinkMemRefRegs(Tuple *t, Tuple *src);
    static Tuple *FindDefSymBBLimited(Tuple *t, tagSYM *sym, Tuple **out, int limit);
    static Tuple *MakeLabelRef(Tuple *label, int);
    static void ReplaceSwitchCaseTarget(Tuple *branch, Tuple *target, int index);

    // Members that files declared for themselves before they used this header, in the form most of them had.
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *ChangeToSym(Tuple *);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static void RemoveSwitch(Tuple *t);
    static Tuple *ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    __forceinline unsigned char Kind() const { unsigned char k = kind; __assume(this != 0); return k; }
    static Tuple *MakeTmpQuestion(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *ChangeToCall(Tuple *, unsigned long opcode, Tuple *address, unsigned char);
    static void CopyDebugTags(Tuple *to, Tuple *from);
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *t);
    static Tuple *PrependDst(Tuple *, Tuple *);
    __forceinline bool isSymbol() const { unsigned char k = kind; __assume(this != 0); unsigned symbolic = (1u << k) & 6; __assume(this != 0); return symbolic != 0; }
    static Tuple *InsertBeforeSrc(Tuple *, Tuple *, Tuple *);
    static unsigned char QuerySideEffectDst(Tuple *t);
    static void TransferSrcs(Tuple *to, Tuple *from);
    static Tuple *MakeEntry(tagFUNC *);
    static Tuple *MakeExit(tagFUNC *);
    static Tuple *GetListTailBeforeVolatilePas(Tuple *t);
    static int __fastcall CmpIval(Tuple *, __int64);
    static void __fastcall ReverseCBranch(Tuple *);
    static Tuple *MakeCaseListNext(Tuple *, Tuple *, long, long, Tuple *);
    static __int64 MinValForType(TupleType type);
    __forceinline int HasSymbol() const { if ((1 << kind) & 6) return (1 << kind) & 6; return 0; }
    static Tuple *MakePhi(TupleType type);
    static Tuple *FindProperDefSymBBLimited(Tuple *, tagSYM *, Tuple **, int);
    static Tuple *MakeTernary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static int IsSttniCmp(Tuple *t);
    __forceinline Tuple *Dst() const { return dst; }
    static __declspec(noinline) unsigned char IsOpcodeSignSensitive(unsigned long opcode);
    static tagSYMBOL *GetFeSym(Tuple *);
    __forceinline int IsKind(unsigned mask) const { unsigned char k = kind; __assume(this != 0); int bit = (1 << k) & mask; return bit; }
private:
    static void *operator new(unsigned size, tagMEMPOOL pool);
public:
    static Tuple *Allocate(unsigned size, tagMEMPOOL pool) { return (Tuple *)operator new(size, pool); }
    static void __fastcall ChangeMbOpToOp(Tuple *t, unsigned long op);
    static Tuple *CopyList(Tuple *);
    static int __fastcall ReadsVolatile(Tuple *t);
    static Tuple *MakeTmpCall(unsigned long, TupleType, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static unsigned char IsOpcodeBinary(unsigned long op);
    static void MarkAsManagedPtrType(Tuple *);
    static Tuple *MakeTupList(unsigned long, TupleType);
    unsigned char get_isRefPtr();
    static Tuple *ReplaceDstVolatile(Tuple *, Tuple *, int, Tuple *, int);
    static int __fastcall IsAnnotation(Tuple *);
    static void ReplaceJumpTableTarget(Tuple *, Tuple *, Tuple *);
    static Tuple *SetSymbolTagAcrossAssignsInBlock(Tuple *t, tagSYM *sym);
    static unsigned long CallSideEffectCardinality(Tuple *);
    static void __fastcall AttachInstrMemRefRegs(Tuple *t);
    static void ReplaceMemRefReg(Tuple *t, Tuple *old, Tuple *nw);
    static void RemoveMemRefRegs(Tuple *t, Tuple *mem);
    static void __fastcall RemoveVolatilePASes(Tuple *, int);
    static Tuple *MakePhysRegInline(unsigned long number, TupleType type);
    static Tuple *FindRegDefExtendedBB(Tuple *t, tagSYM *reg, Tuple **leaf);
    __forceinline Tuple *Next() { Tuple *&link = next; return link; }
    __forceinline Tuple *Src() { return src; }
    __forceinline tagSYM *Sym() { return sym; }
    const s_realt *Real() const { return (const s_realt *)&sym; }
    static unsigned char IsOpcodeUnary(unsigned long op);
    static Tuple *__fastcall AppendMemRefReg(Tuple *t, Tuple *reg);
    __forceinline bool IsDouble() const { return type.bits == 0x5008; }
    static void ClearRenameTmpSyms(Tuple *t);
    static Tuple *CopyOneUnique(Tuple *t, Tuple *where);
    static Tuple *MakeTextConst(char *);
    static __int64 __fastcall MaxValForType(TupleType type);
    static Tuple *ReplaceRefInstrLeaf(Tuple *, Tuple *, Tuple *);
    static Tuple *ExtractLeaf(Tuple *, TupleType, unsigned, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall ReplaceSrcVolatile(Tuple *t, Tuple *oldSrc, int n, Tuple *newSrc, int extra);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *dst, void (*)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpInstrNoSrc(unsigned long, TupleType, void (*)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeQuestion(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeHshUnary(unsigned long opcode, TupleType type, Tuple *a, void (*)(Tuple *, Tuple *), Tuple *where);

    // The other functions of this class that the DLL names.
    static void AddVolatilePAS(Tuple *, int, Tuple *(*)(Tuple *, unsigned));
protected:
    static Tuple *Alloc(unsigned char, tagMEMPOOL);
public:
    static void AppendTmpregDst(Tuple *, Tuple *);
    static int CallHasIEEE(Tuple *);
    static int CmpInstrsRename(Tuple *, Tuple *);
    static int CmpMemRefFields(Tuple *, Tuple *);
    static void CompleteInstr(Tuple *, Tuple *, void (*)(Tuple *, Tuple *));
    static Tuple *CopyCondSetterList(Tuple *);
    static Tuple *CopyUniqueTupleList(Tuple *, Tuple **);
    static tagCALLSIGNATURE *EnterCallSignature(unsigned char, int, tagCALLSIGNATURETYPE, tagCALLSIGNATURETYPE *);
    static Tuple *FindNextUseBB(Tuple *, tagSYM *);
    static unsigned long FindPrevLineOffset(Tuple *);
    static Tuple *FindRegUseBB(Tuple *, tagSYM *, Tuple **);
    static tagCALLSIGNATURE *GetCallSignature(Tuple *);
    static tagSYM *GetRenameTmpSym(tagSYM *);
    static unsigned char IsStatementRoot(Tuple *);
    static tagCALLSIGNATURE *LookUpCallSignature(unsigned char, int, tagCALLSIGNATURETYPE, tagCALLSIGNATURETYPE *, unsigned);
    static Tuple *MakeCondSetterList(Tuple *, Tuple *);
    static Tuple *MakeDoLoop(unsigned long, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsicNoDst(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakePhysRegTmpVar(unsigned long, TupleType);
    static Tuple *MakeRho(TupleType);
    static Tuple *MakeSplit(tagBV *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static unsigned char QuerySideEffectForDeadStore(Tuple *);
    static Tuple *ReassociateSymbolTagSearchBackward(Tuple *, tagSYM *, tagSYM *);
    static void RemoveCaseList(Tuple *);
    static int SameArgsInCallSignature(int, tagCALLSIGNATURETYPE *, tagCALLSIGNATURETYPE *);
    static tagSYM *SetRenameTmpSym(tagSYM *);
    static int TransferAnnotationsInRange(Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    unsigned char get_scopeEntryKill();
    unsigned char get_securitySideEffect();
    TyBaseType get_tupleTypeBaseType();
    void set_isRefPtr(unsigned char);
};
