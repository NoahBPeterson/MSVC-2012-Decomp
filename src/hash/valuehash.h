// The value hash table of hash.obj.
#pragma once

struct tagSYM;
struct tagHASHENTRY;
class Tuple;

class TupleType {
public:
    union {
        unsigned bits;                             // bits 0..11: the size, 12..16: the base type
        unsigned short size : 12;
    };
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return size; }
    static bool EquivType(const TupleType &a, const TupleType &b);
    int IsCompatibleWith(TupleType other) const;
    int CanEnreg() const;
    int GetIndex() const;
};
enum tagMEMPOOL { MEMPOOL_0 = 0 };

#pragma pack(push, 4)
class Tuple {
public:
    __forceinline Tuple(unsigned char k) : kind(k) {}
    virtual int virtual_function_to_aid_debuggability();

    Tuple *next;                                   // 0x4
    unsigned long opcode;                          // 0x8
    unsigned char kind;                            // 0xc
    unsigned char flags;                           // 0xd: bit 0 an instruction
    unsigned char allocationFlags;                 // 0xe
    unsigned char field_f;
    TupleType type;                                // 0x10
    int field_14;
    Tuple *prev;                                   // 0x18
    unsigned operandFlags;                         // 0x1c: bit 6 in use, bit 7 part of a memory operand
    unsigned short line;                           // 0x20
    unsigned short field_22;
    tagSYM *sym;                                   // 0x24
    union {
        __int64 value;                             // 0x28
        struct {
            int offset;
            union {
                int field_2c;
                tagSYM *valueSym;                  // 0x2c: of an instruction: the hash symbol of its value
            };
        };
    };
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    int field_38;
    unsigned char field_3c;
    unsigned char field_3d[0xb];
    unsigned short intrinNum;                      // 0x48

    __forceinline bool IsInstr() const { return (flags & 1) != 0; }

    void set_isGcPtrRef(unsigned char value);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char flag);
    static unsigned char QuerySideEffectDst(Tuple *t);
    static Tuple *FindUse(Tuple *t, Tuple **use);
    static Tuple *FindMemRef(Tuple *instr, Tuple *leaf, Tuple **out);
    static void ChangeSDSUtoSDMU(Tuple *t);
    static Tuple *MakeHshSym(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *ReplaceDst(Tuple *t, Tuple *oldDst, Tuple *newDst);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
    static void UnlinkMemRefRegs(Tuple *instr, Tuple *leaf);
    static void AppendSrcMemRefRegs(Tuple *instr, Tuple *leaf);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static void ReplaceMemRefReg(Tuple *t, Tuple *from, Tuple *to);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static unsigned char IsOpcodeCommutative(unsigned long opcode);
    static __int64 FixIval(__int64 value, TupleType type);
};
#pragma pack(pop)
class SymTuple : public Tuple {
public:
    virtual int virtual_function_to_aid_debuggability();
    __forceinline SymTuple() : Tuple(2) {}
};

// Writing `owner` makes the value of the hash entry whose symbol is `sym` stale.
struct KillNode {
    KillNode *next;                                // in the list of the symbol written
    KillNode *nextKiller;                          // 0x4: in the list of the entry's symbol
    tagSYM *sym;                                   // 0x8
    tagSYM *owner;                                 // 0xc
};
struct AssignNode {
    AssignNode *next;
    tagSYM *sym;                                   // 0x4
};
struct tagBV;

struct tagSYM {
    TupleType type;                                // 0x0
    int field_4;
    unsigned char kind;                            // 0x8: 3 a hash symbol
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                  // 0xc: the symbol this one is a piece of
    char field_10[8];
    Tuple *definition;                             // 0x18: of a temporary with one use
    tagHASHENTRY *entry;                           // 0x1c
    unsigned id;                                   // 0x20
    int size;                                      // 0x24
    int offset;                                    // 0x28
    int field_2c;
    unsigned char sizeBits;                        // 0x30
    char field_31[3];
    tagSYM *nextAddress;                           // 0x34
    char field_38[2];
    unsigned short flags;                          // 0x3a
    KillNode *kills;                               // 0x3c: the entries that writing this symbol kills
    KillNode *killedBy;                            // 0x40
    AssignNode *assigns;                           // 0x44
    tagBV *killVector;                             // 0x48
    tagBV *dependents;                             // 0x4c: the entries that read this symbol
};

struct tagHASHENTRY {
    tagHASHENTRY *next;
    unsigned long opcode;                          // 0x4
    TupleType type;                                // 0x8
    Tuple *src;                                    // 0xc
    tagSYM *sym;                                   // 0x10
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;                         // 0x4
    tagSBV *next;                                  // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    int pool : 8;                                  // 0x4
    unsigned bitCount : 24;
};
// The free nodes and vectors of each memory pool.
struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
struct IndirMap {
    void AddIndir(Tuple *t);
};

// The compiler's per-thread state, as far as it is read here.
struct HashState {
    char field_0[0x448];
    VectorPools pools;                             // 0x448
    char field_67c[0x7a4 - 0x67c];
    Tuple *freeSymTuples;                          // 0x7a4
    char field_7a8[0xdca8 - 0x7a8];
    int line;                                      // 0xdca8: in the file
    char field_dcac[8];
    int tupleLine;                                 // 0xdcb4: in the function
    char field_dcb8[0xe0e8 - 0xdcb8];
    tagHASHENTRY *buckets[101];                    // 0xe0e8
    int entries;                                   // 0xe27c
    int addresses;                                 // 0xe280: how many are on the next list
    tagSYM *firstAddress;                          // 0xe284: the hash symbols of addresses
    char field_e288[8];
    tagBV **killVectors;                           // 0xe290: the kill vector of each symbol, by number
    char field_e294[8];
    tagBV *indirKills;                             // 0xe29c: everything a store through a pointer kills
    tagBV *assignments;                            // 0xe2a0: the symbols of all assignments
    tagBV *hashCopies;                             // 0xe2a4: those that copy a hash symbol
    tagBV *hashSymbols;                            // 0xe2a8
    Tuple *sources[0x200];                         // 0xe2ac: the source operands of the key being made
    char field_eaac[4];
    int field_eab0;                                // 0xeab0: when set, indirKills is not kept up to date
    tagBV *usedTwice;                              // 0xeab4
    tagBV *converted;                              // 0xeab8: symbols that were a temporary with one use
    IndirMap *indirMap;                            // 0xeabc
    char field_eac0[0xebf4 - 0xeac0];
    tagBV *indirSymbols[2];                        // 0xebf4: the symbols that make up indirKills
    char field_ebfc[0x123ec - 0xebfc];
    int strictTypes;                               // 0x123ec: integers and pointers of one size keep apart
};
// The thread's block, which the state starts 8 bytes into.
__declspec(thread) struct {
    char field_0[8];
    HashState state;
} tls_0;
static __forceinline HashState *State()
{
    HashState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

struct tagBLOCKHEAD {
    char field_0[0x1c];
    Tuple *first;                                  // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCKHEAD *entry;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                           // 0x8
    char field_c[0x3c];
    int firstLine;                                 // 0x48
};

struct tagINTR_INFO {
    unsigned __int64 flags;
    char field_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const unsigned __int64 BIT_masks[];
extern const unsigned short g_100168a0[];
extern TupleType g_103e79d0;                 // the type of the made-up integer constants
extern TupleType g_103e79d4;                 // no type

extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
void __declspec(noreturn) assert(const unsigned short *text, int line);
char *getmem(unsigned pool, unsigned size);
tagSBV *SbvAlloc(tagBV *bv);
tagSBV *SbvAddNode(tagBV *bv, tagSBV *prev);
void SbvFreeNode(tagBV *bv, tagSBV *node);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestAndSetBit(tagBV *bv, unsigned long bit);
Tuple *HshOperand(Tuple *t);
unsigned HshGetLeafVal(Tuple *t);
unsigned HshGetKey(unsigned long opcode, TupleType type);
void __cdecl HshMakeSrcList(unsigned count, ...);
Tuple *HshUseSrcList();
tagHASHENTRY *HshFindEntry(unsigned slot, unsigned long opcode, TupleType type);
tagHASHENTRY *HshInsertEntry(unsigned slot, unsigned long opcode, TupleType type);
tagSYM *HshEnterLocal(unsigned long opcode, TupleType type);
tagSYM *HshEnterAssertion(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
tagSYM *__cdecl HshEnterSrcList(unsigned long opcode, TupleType type, unsigned count, ...);
tagSYM *HshEnterArgList(Tuple *t);
tagSYM *HshEnterAssign(Tuple *t, unsigned char recordCopy);
void HshFixDst(tagFUNC *func, Tuple *leaf, Tuple *t);
void HshCompareAssertion(Tuple *t);
void HshMarkAsConvertedFromSDSU(Tuple *t);
void HshBuildKillLists();
tagSYM *SymAlloc(unsigned char kind);
void HshUpdateKillVectors(tagSYM *sym);
tagSYM *SymMakeHashVar(TupleType type);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void SymFree(tagSYM *sym);
void GCSetPtrRefTuple(Tuple *t);
unsigned long MapOpcode(unsigned long opcode);
int MscWantToCSEIntrin(Tuple *t);
int MscCanCSEIntrin(unsigned short intrin, Tuple *t);

// The bit of a leaf's kind in a set of them, as a mask that is tested.
static __forceinline unsigned KindMask(Tuple *leaf, unsigned kinds)
{
    unsigned mask = (1u << leaf->kind) & kinds;
    __assume(mask <= kinds);
    return mask;
}
