// build: ltcg /O2
#include "accessors.h"

CHECKED_READ(definition)
CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(sym)
CHECKED_READ(line)
CHECKED_READ(intrinNum)

class Tuple;
struct tagCALLGRAPHNODE;
struct tagSYM;

class TupleType {
public:
    union {
        unsigned bits;
        struct {
            unsigned size : 12;
            unsigned base : 5;
            unsigned flags : 15;
        };
        struct {
            unsigned sizeAndBase : 17;
            unsigned flags17 : 15;
        };
    };
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    __forceinline void SetBase(const TupleType &other) { unsigned newBase = other.base; base = newBase; }
    __forceinline void SetSizeAndBase(const TupleType &other) { sizeAndBase = other.sizeAndBase; }
    int IsCompatibleWith(TupleType other) const;
    __declspec(noinline) static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d: 1 an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    tagSYM *sym;                                    // 0x24
    union {
        __int64 value;                              // 0x28 of an integer constant
        tagSYM *reg;                                // 0x28 of a symbol operand: its register
        Tuple *blockInfo;                           // 0x28 of a copy
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[0x10];
    unsigned short intrinNum;                       // 0x48
    unsigned char field_4a;
    unsigned char field_4b;

    unsigned char get_kind();
    static void __fastcall SetKind(Tuple *t, unsigned char kind);
    static unsigned char __fastcall IsShiftOp(Tuple *t);
    static __int64 __fastcall FixIval(__int64 value, TupleType type);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static int __fastcall HasVolatile(Tuple *t);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char how);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall ChangeSDSUtoSDMU(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall MakeTmpReg(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *src, Tuple *dst,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagSYM {
    TupleType type;                                 // 0x00
    void *symbol;                                   // 0x04
    unsigned char storage;                          // 0x08
    unsigned char field_9;
    unsigned char flagsA;                           // 0x0a
    unsigned char flagsB;                           // 0x0b: 4 used in more than one place
    char field_c[0xc];
    Tuple *definition;                              // 0x18
    int field_1c;
    char field_20[4];
    int size;                                       // 0x24
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
};
struct tagFG {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFG *graph;                                   // 0x08
    char field_c[0x3c];
    unsigned firstLine;                             // 0x48
    char field_4c[0x98];
    unsigned flags;                                 // 0xe4: 0x1000 the function has intrinsic 0xd8
};

struct ThreadState {
    char field_0[0xdcb0];
    unsigned absoluteLine;                          // 0xdcb0
    char field_dcb4[8];
    unsigned line;                                  // 0xdcbc
    char field_dcc0[0xdcd8 - 0xdcc0];
    int putShorteningConverts;                      // 0xdcd8
    char field_dcdc[0xdd00 - 0xdcdc];
    int field_dd00;                                 // 0xdd00
    char field_dd04[0xde6c - 0xdd04];
    int field_de6c;                                 // 0xde6c
    char field_de70[0x1073c - 0xde70];
    int pogoMode;                                   // 0x1073c
    char field_10740[0x123f4 - 0x10740];
    int wvmMode;                                    // 0x123f4
};
__declspec(thread) ThreadState tls_0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

unsigned long __fastcall MapOpcode(unsigned long opcode);
void __fastcall GoptRemove(Tuple *t);
void __fastcall PogoTupRemoveBranch(Tuple *t);
int __fastcall InDPStubProcessing();
TupleType __fastcall LoptRemoveBlockMoveInitType(Tuple *t, unsigned char *failed);
void __fastcall MscHandleBlockIntrinsic(Tuple *t, TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

// Bodies of a few small callees: the caller then knows which registers they leave alone and that they write no memory
// that it still needs.
__declspec(noinline) int __fastcall MdmPutShorteningConverts()
{
    if (tls_0.wvmMode != 0)
        return 1;
    return tls_0.putShorteningConverts;
}

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

__declspec(noinline) void __fastcall Tuple::SetKind(Tuple *t, unsigned char kind)
{
    t->kind = kind;
}

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
}

bool __fastcall TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

__declspec(noinline) unsigned char __fastcall Tuple::IsShiftOp(Tuple *t)
{
    switch (t->opcode) {
    case 0x530: case 0x537:
        return 1;
    case 0x553:
        switch (t->intrinNum) {
        case 0xe9: case 0xea: case 0xeb:
            return 1;
        }
    }
    return 0;
}

// The operand kinds that name a symbol (1, 2).
static __forceinline int IsSymRef(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The operand kinds that name memory through an address (5, 6).
static __forceinline int IsMemRef(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool HasDefinition(const Tuple *t)
{
    return IsSymRef(t) && Read_definition(t->sym);
}

static __forceinline bool IsFixedRegister(const Tuple *t)
{
    return t->kind == 1 && Read_reg(t) && Read_reg(t)->storage == 1;
}

// A register operand whose symbol is a temporary (storage 3) with a known definition.
static __forceinline bool HasOneDefinition(const Tuple *t)
{
    return Read_kind(t) == 1 && Read_reg(t) && t->sym->storage == 3 && Read_definition(t->sym);
}

// The second operand of a shift: it keeps a type of its own.
static __forceinline bool IsShiftCount(Tuple *t, Tuple *src)
{
    return Tuple::IsShiftOp(t) && src == t->src->next;
}

// The value now has a second user: its definition no longer has a single use.
static __forceinline void MarkSharedDefinition(Tuple *leaf)
{
    if (HasDefinition(leaf))
        Tuple::ChangeSDSUtoSDMU(leaf->sym->definition);
    else
        leaf->sym->flagsB |= 4;
}

// Puts the instructions of a function into the form the passes after global optimisation expect: copies onto themselves
// go, operands get the type of their instruction, a symbol operand gets a symbol of its type, and a quotient and a
// remainder of the same operands become one instruction.
//
// The kinds and symbols are read through CHECKED_READ where the original reads the field again; the type copies are
// methods because the original forgets what it has read from the operand after them.
// @ 0x100a3260 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,84,13,14,15,49,50,51,52,53,54,55,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,88,42,43,44,45,86,46,47,48,57,58,59,60,61,62,63,85,65,66,67,108,83~,68,69,70,95,96,138,92,93,94,81,82,111,112,113,114,117,118,119,120,121,123,124,125,127,75,76,77,78,90,56,97,73,74,104,105,99,100,109,110,71,72,128,79,80,87~,135,126,89,122,116/139,140,101,102,103,106,98,129,64,107,130,131,132,133,136,134,137,91,115; reg _t$1#1 ebx; reg t1643 eax; reg t1682 eax; counts entry=10000000 fill @7=20000 @8=9980000 L10#1=75830008/193681671 L12#1=40968914/228542765 L12#2=228058503/484262 L27#1=101871032/167640647 @115=1150361 @116=166490286 L36#1=47499747/131902908 L36#2=44904258/86998650 L36#3=1445129/85553521 L36#4=171107/85382414 L47#1=179043850/358805 @113=166490286 @114=147981160 @307=38398308 @308=129242339 L64#1=102165800/31268369 @305=129242339 @306=4191830 L74#1=268972655/539024 L91#1=539023/268972656 L91#2=537945/268434711 L91#3=267571098/863613 L95#1=268972655/539024 L106#1=268656087/855592 L135#1=539023/268972656 L135#2=537945/268434711 L135#3=267897842/536869 L135#5=267896770/536868 @5=9980000 @6=259531679 L156#1=19960/9960040 L49#1=79554802/55513989 L58#1=465121/30627153 L58#2=470863/30156290 L51#1=3135259/52378730 L51#2=104757/52273973 L43#3=78049342/208871 L43#4=208453/418 L13#1=41453176/0 L17#1=95704/41357472 L17#2=41274757/82715 L23#1=41192208/82549 L23#2=41275/41274 L23#3=20637/20637 L66#1=21215635/10052734 L68#1=10032629/20105 L91#4=852174/11439 L74#2=462020/77004 L74#3=76849/155 L97#1=1078/537946 L102#1=49344/99 L135#4=1073/535796 L135#7=1074/1073 L135#8=537/536 L135#9=268/268 L138#1=134/134 L135#6=535794/1074 L19#1=178062/357 L120#1=85961/172 L111#1=259531679/9980000 L76#1=19/20 L80#1=10/10 L13#2=0/0 v@1=1:82000,2:86305,4:197543,5:83000,6:0,7:408512; order 53 10 < 11; lines docs/forced/100a3260.txt
void __fastcall GoptCleanUp(tagFUNC *func)
{
    unsigned char hasIntrinsic = 0;
    unsigned char failed;
    Tuple *next;
    State()->field_de6c = 0;
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        State()->line = t->line;
        if (Read_line(t))
            State()->absoluteLine = t->line + func->firstLine;
        if (t->opcode == 0x510 || t->opcode == 0x511) {
            if (Tuple::CmpLeafs(t->dst, t->src) == 0 && !Tuple::QuerySideEffectHelper(t, 1)) {
                GoptRemove(t);
                continue;
            }
            if (t->type.Base() == 6 || t->type.Base() == 7) {
                Tuple::SetKind(t, 0xd);
                if (Tuple::HasVolatile(t))
                    t->opcode = MapOpcode(0x527);
                else
                    t->opcode = MapOpcode(0x525);
            } else if (State()->pogoMode && t->blockInfo && t->blockInfo->next == (Tuple *)0x13) {
                PogoTupRemoveBranch(t);
            }
        }
        if (t->flags & 1) {
            Tuple *nextSrc;
            for (Tuple *src = t->src; src; src = nextSrc) {
                nextSrc = src->next;
                src->operandFlags &= ~0x20000;
                if (IsSymRef(src)) {
                    tagSYM *sym = src->sym;
                    TupleType type;
                    if (t->get_kind() == 0xc && !(src->operandFlags & 0x80) && t->opcode != 0x514 && t->opcode != 0x51d &&
                        !IsShiftCount(t, src)) {
                        type = t->type;
                        src->type.SetSizeAndBase(type);
                    } else {
                        type = src->type;
                    }
                    if (HasOneDefinition(src) && !IsFixedRegister(src) &&
                        src->type.Size() < src->reg->size && MdmPutShorteningConverts()) {
                        Tuple *convert = Tuple::MakeTmpUnary(0x514, src->type, Read_definition(src->sym)->dst, Tuple::InsertBefore, t);
                        Tuple::ReplaceSrc(t, src, convert->dst);
                    }
                    if (!sym->type.IsCompatibleWith(type))
                        src->sym = SymMakeEquiv(sym, type, type.Size(), 0);
                } else if (src->kind == 7) {
                    TupleType type;
                    if (t->get_kind() == 0xc && t->opcode != 0x514 && !IsShiftCount(t, src))
                        type = t->type;
                    else
                        type = src->type;
                    src->value = Tuple::FixIval(src->value, type);
                    src->type.SetSizeAndBase(type);
                } else if (IsMemRef(src)) {
                    if (t->get_kind() == 0xc && t->opcode != 0x514 && !IsShiftCount(t, src))
                        src->type.SetBase(t->type);
                }
            }
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                dst->operandFlags &= ~0x20000;
                if (dst->kind == 2) {
                    tagSYM *sym = dst->sym;
                    if (sym->field_1c) {
                        TupleType type = dst->type;
                        if (!sym->type.IsCompatibleWith(type))
                            dst->sym = SymMakeEquiv(sym, type, type.Size(), 0);
                    }
                }
            }
        }
        if (t->opcode == 0x577 && t->type.Base() == 5 && t->src && HasDefinition(t->src)) {
            Tuple *def = t->src->sym->definition;
            if (def->opcode == 0x510) {
                Tuple *value = def->src;
                TupleType type = value->type;
                type.base = 2;
                if (value->kind == 2) {
                    tagSYM *sym = value->sym;
                    value->sym = SymMakeEquiv(sym, type, type.Size(), 0);
                }
                value->type = type;
                Tuple *copy = Tuple::MakeTmpUnary(0x510, type, value, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, t->src, copy->dst);
                t->type = type;
                GoptRemove(def);
            }
        }
        if (CGnodes.value && !State()->field_dd00 && t->kind == 0x12 && Read_intrinNum(t) == 0xba4) {
            Tuple::SetKind(t, 0xe);
            t->opcode = MapOpcode(0x545);
        }
        if (t->kind == 0x10) {
            Tuple *dst = t->dst;
            if (dst && !HasDefinition(dst)) {
                Tuple *reg = Tuple::MakeTmpReg(dst->type);
                next = Tuple::MakeUnary(0x510, dst->type, dst, reg, Tuple::InsertAfter, t);
                Tuple::ReplaceDst(t, dst, reg);
                reg->sym->definition = t;
                if (t->flags & 0x80)
                    reg->sym->flagsA |= 0x40;
            }
        }
        if (t->kind == 0x12) {
            switch (t->intrinNum) {
            case 0xac: {
                TupleType type;
                type = LoptRemoveBlockMoveInitType(t, &failed);
                if (!failed) {
                    t->intrinNum = 0x96;
                    MscHandleBlockIntrinsic(t, type);
                }
                break;
            }
            case 0xad: {
                TupleType type;
                type = LoptRemoveBlockMoveInitType(t, &failed);
                if (!failed) {
                    t->intrinNum = 0x97;
                    t->field_4b = 1;
                    MscHandleBlockIntrinsic(t, type);
                }
                break;
            }
            case 0xd8:
                hasIntrinsic = 1;
                break;
            }
        }
        if (!State()->wvmMode && !InDPStubProcessing() &&
            ((t->opcode == 0x535 && t->next->opcode == 0x534) || (t->opcode == 0x534 && t->next->opcode == 0x535)) &&
            TupleType::EquivType(t->type, t->next->type) && Tuple::CmpLeafs(t->src, t->next->src) == 0 &&
            Tuple::CmpLeafs(t->src->next, t->next->src->next) == 0) {
            Tuple *quotient;
            Tuple *remainder;
            if (t->opcode == 0x535) {
                remainder = t->dst;
                quotient = t->next->dst;
            } else {
                quotient = t->dst;
                remainder = t->next->dst;
            }
            MarkSharedDefinition(quotient);
            MarkSharedDefinition(remainder);
            t->opcode = MapOpcode(0x536);
            t->dst = quotient;
            quotient->next = remainder;
            remainder->next = 0;
            next = t->next->next;
            t->next->dst = 0;
            Tuple::Remove(t->next, 1);
        }
    }
    if (!hasIntrinsic)
        func->flags &= ~0x1000;
}
