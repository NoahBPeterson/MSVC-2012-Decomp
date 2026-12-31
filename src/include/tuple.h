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
#ifndef TUPLETYPE_COPY
#define TUPLETYPE_COPY
#endif

enum TyBaseType;     // the files give these two their enumerators: they do not agree on the names yet
enum TyFEAlign;
class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() : bits(0) {}
    TUPLETYPE_COPY TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;    // ?IsCompatibleWith@TupleType@@QBEHV1@@Z

    // Members that files declared for themselves before they used this header, in the form most of them had.
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, (TyFEAlign)0); }
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    int CanEnreg() const;
    int GetIndex() const;
    __int64 MaxInt() const;
    __forceinline unsigned base() const { return (bits >> 12) & 0x1f; }
    __forceinline bool IsMultiByte() const { return BaseType() == 6 || BaseType() == 7; }
    __forceinline unsigned short ShortSize() const { return (unsigned short)bits & 0xfff; }
    __forceinline bool IsBase(unsigned base) const { return (bits & 0x1f000) == base << 12; }
    __int64 MinInt() const;
    __forceinline bool isBlock() const { unsigned base = (bits >> 12) & 31; return base == 6 || base == 7; }
    __forceinline bool IsInteger() const { return (1 << Base() & 0x1e) != 0; }
    __forceinline bool IsAggregate() const { unsigned base = BaseType(); return base == 6 || base == 7; }
    __forceinline unsigned Bytes() const { return bits & 0xfff; }
    __forceinline int Bits() const { return (bits & 0xfff) * 8; }
    int IsLessPreciseThan(TupleType other) const;
    static __forceinline bool IsSame(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };
    union { tagBLOCK *block; unsigned operandFlags; tagREGION *region; };
    unsigned short line;
    union { unsigned short field_22; unsigned short symbolTag; };
    union { int field_24; tagSYM *sym; unsigned short rangeNumber; struct { unsigned char field_24b; union { unsigned char field_25; unsigned char cseState; }; }; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };
    Tuple *src;
    Tuple *dst;
    // 0x38..0x57: what the code of several objects reads there (globopt, vect, pogoopt). Where two pull requests
    // disagreed, the type here is the one every user compiles with.
    int field_38;
    union { int field_3c; Tuple *condSetterList; Tuple *inlineList; };  // also a vectoriser record or label number
    int field_40;
    int field_44;
    union { unsigned short field_48; unsigned short intrinNum; };
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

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
    static Tuple *AppendSrc(Tuple *t, Tuple *a, Tuple *b);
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
    static Tuple *MakeIntrinsic(unsigned short op, TupleType type, Tuple *a,
                                void (__fastcall *insert)(Tuple *, Tuple *, Tuple *), Tuple *t);
    static Tuple *AppendSrc(Tuple *a, Tuple *b);
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static void RemoveFromBranchList(Tuple *list, Tuple *t);
    static Tuple *AddToBranchList(Tuple *a, Tuple *b);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                Tuple *c, Tuple *d, Tuple *e, Tuple *f, unsigned short n);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeTmpCompare(TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);

    // Fleet wave 4b: what the functions of that wave call, in the form their public names give. Declarations only;
    // no change to the layout above.
    static int CmpInstrs(Tuple *a, Tuple *b);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
    static Tuple *MakeHshSym(unsigned long op, TupleType type, Tuple *a, Tuple *b);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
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
    static void *operator new(unsigned size, tagMEMPOOL pool);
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
};
