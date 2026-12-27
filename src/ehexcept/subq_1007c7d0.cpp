// CxxEH_canons (ehexcept.obj): brings the tuples of C++ exception handling into their canonical form. It keeps the stack
// of open tries while it walks the function, expands the state pushes and pops, and marks the jumps that leave a try.
// build: ltcg /Zc:wchar_t-
#include "accessors.h"
#include <intrin.h>

CHECKED_READ(line)

// The original loads this again for every use; reading it through volatile gives that.
template<class T> static __forceinline auto Read_symbol(T *p) -> decltype(p->symbol)
{
    return *(const volatile decltype(p->symbol) *)&p->symbol;
}

class Tuple;
struct tagFUNC;
struct tagCALLGRAPHNODE;
struct tagSYMBOL;

class BottomUpInformation {
    bool CanReadRealValue();
public:
    char field_0[0x3a];
    unsigned char field_3a_0 : 4;
    unsigned char noThrow : 1;
    unsigned char field_3a_5 : 3;
    bool get_ipIsNoThrow();
    __forceinline unsigned char IsNoThrow()
    {
        unsigned char value;
        if (CanReadRealValue()) {
            value = noThrow;
            __assume(value < 2);
        } else {
            value = 0;
        }
        __assume(this != 0);
        return value;
    }
};
struct FunctionInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;   // 50
};

enum { SYMBOL_NOTHROW = 0x800 };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;             // 20
    char field_24[0x34 - 0x24];
    unsigned char storage;      // 34
    char field_35[2];
    Tuple *label;               // 37
    union {
        int state;              // 3b: of a label
        struct {
            unsigned field_3b_0 : 15;
            unsigned hasInfo : 1;
            unsigned field_3b_16 : 16;
        };
    };
    char field_3f[0x58 - 0x3f];
    FunctionInfo *info;         // 58
};
#pragma pack(pop)

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
enum tagMEMPOOL { POOL_FUNCTION = 0 };

struct _eh_info;
struct _eh_try_info {
    int field_0;
    _eh_try_info *outer;        // 04
    int field_8;
    int number;                 // 0c
};
struct ExceptData {
    int field_0;
    _eh_info *info;             // 04
    unsigned flags;             // 08
    int field_c;
    _eh_try_info *tryInfo;      // 10
    int field_14, field_18;
};
enum {
    EXCEPT_KIND = 7,
    EXCEPT_DISCARD = 0x10,
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                // 04
    unsigned long opcode;       // 08
    unsigned char kind;         // 0c
    unsigned char flags;        // 0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // 10
    int field_14;
    Tuple *prev;                // 18
    unsigned operandFlags;      // 1c
    unsigned short line;        // 20
    unsigned short field_22;
    tagSYMBOL *symbol;          // 24
    int field_28;
    tagSYMBOL *label;           // 2c
    Tuple *src;                 // 30
    Tuple *dst;                 // 34
    int field_38;
    ExceptData *except;         // 3c

    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 1c
};
struct BlockList {
    tagBLOCK *first;
};
enum {
    FUNC_NOTHROW_CALLS = 0x20,  // e4
    FUNC_CXX_STATES = 0x200000, // e4: the function has states to number
    FUNC_CXX_EH = 0x800000,     // e4
};
struct tagFUNC {
    tagSYMBOL *symbol;          // 00
    int field_4;
    BlockList *blocks;          // 08
    char field_c[0x48 - 0xc];
    int firstLine;              // 48
    char field_4c[0xe4 - 0x4c];
    unsigned flags;             // e4
};
struct CompilandInfo {
    char field_0[0x388];
    unsigned char flags;        // 388
};

// The thread's state starts at offset 8 of its block. The link of this file alone shows offsets in the block, so the
// block is laid out here.
struct ThreadState {
    char field_8[0x850 - 8];
    CompilandInfo *compiland;   // 850
    char field_854[0xdb24 - 0x854];
    _eh_try_info *currentTry;   // db24
    char field_db28[0xdb40 - 0xdb28];
    _eh_info *current;          // db40
    char field_db44[0xdcb0 - 0xdb44];
    int sourceLine;             // dcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;                   // dcbc
    char field_dcc0[0xdccc - 0xdcc0];
    tagFUNC *func;              // dccc
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;
extern TupleType g_103fa54c;    // the type of an int

char *getmem(unsigned, unsigned);
tagSYMBOL *newlabel();
void __declspec(noreturn) assert(const unsigned short *, int);
_eh_try_info *ehtry_pop();
int canon_OPPUSHSTATE(tagFUNC *, Tuple *, int);
void canon_OPPOPSTATE(Tuple *);
Tuple *canon_OPDTORACTION(Tuple *);
void canon_OPEHTRYCATCH(Tuple *);

// These two stand here with their bodies (src/tuple/search.cpp), as the caller relies on edx over the calls.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & 1)
            return t;
    return 0;
}

static __forceinline bool InfoIsNoThrow(tagSYMBOL *function)
{
    FunctionInfo *owner = function->info;
    __assume(owner != 0);
    return owner->bottomUp.get_ipIsNoThrow();
}

// Hands out the address, so that c2 knows the state may change with every store through a pointer.
__declspec(noinline) ThreadState *StateOfThread()
{
    return &tls_0.state;
}

static __forceinline unsigned HasInfo(const tagSYMBOL *symbol)
{
    unsigned value = symbol->hasInfo;
    __assume(value < 2);
    return value;
}

static __forceinline bool IsNoThrow(tagSYMBOL *function)
{
    return (function->flags & SYMBOL_NOTHROW) ||
        (function->storage == 4 && HasInfo(function) && InfoIsNoThrow(function));
}

// The original loads these again for every use; reading them through volatile gives that.
static __forceinline tagFUNC *CurrentFunc()
{
    return *(tagFUNC *volatile *)&tls_0.state.func;
}

static __forceinline tagSYMBOL *CurrentSymbol()
{
    return *(tagSYMBOL *volatile *)&CurrentFunc()->symbol;
}

static __forceinline _eh_try_info *CurrentTry()
{
    return *(_eh_try_info *volatile *)&tls_0.state.currentTry;
}

static __forceinline tagSYMBOL *TargetOf(const Tuple *t)
{
    Tuple *target = t->src;
    __assume(target != 0);
    tagSYMBOL *symbol = target->symbol;
    __assume(symbol != 0);
    return symbol;
}

static __forceinline bool CurrentIsNoThrow()
{
    return (CurrentSymbol()->flags & SYMBOL_NOTHROW) ||
        (CurrentSymbol()->storage == 4 && HasInfo(CurrentSymbol()) &&
         InfoIsNoThrow(CurrentSymbol()));
}

static __forceinline void CloseTry(_eh_try_info *&current)
{
    ehtry_pop();
    current = tls_0.state.currentTry;
}

// @ 0x1007c7d0 forced 0,1,2,3,4,19,23,29,30,31,32,33,75,76,77,79,81,51,52,53,54,55,56,58,60,67,68,69,70,71,72,73,74,35,36,37,38,39,40,42,50,57,78,61,62,63,64,65~,59,66,43,44,45,46,47~,20,21,24,22,34,41,48,49,25,26,27,28/5,6,7,8,9,10,11,12,13,14,15,16,17,18,80; frame align pad; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; spill k0x57e; spill k0x57f; reg __tls_index#2 ecx; reg __tls_index#1 eax; reg __tls_array#2 edx; reg __tls_array#1 ecx; reg t1119 eax
void __fastcall CxxEH_canons(tagFUNC *func, int unshared)
{
    _eh_try_info *current = 0;
    int states = 0;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first; t; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        tls_0.state.line = t->line;
        if (Read_line(t))
            tls_0.state.sourceLine = Read_line(t) + func->firstLine;

        if ((tls_0.state.compiland->flags & 4) && t->kind == 0x11 && !(t->flags & 8)) {
            // A jump out of a try to a label of an outer one gets a label of its own there.
            int number = CurrentTry() ? CurrentTry()->number : -1;
            int state = TargetOf(t)->state;
            if (number > state) {
                Tuple *p = TargetOf(t)->label;
                do {
                    p = p->next;
                    if (p->opcode == 0x57d)
                        state = p->except->tryInfo->number;
                    else if ((p->flags & 1) && p->opcode != 0x586)
                        break;
                } while (number != state);
                if (number == state) {
                    tagSYMBOL *symbol = newlabel();
                    Tuple *label = Tuple::MakeLabel(symbol);
                    symbol->state = state;
                    Tuple::InsertAfter(p, label);
                    Tuple::ReplaceBranchTarget(t, label, 0);
                }
            }
        }

        // The original tests for 0x57e before it asks which half the opcode is in; a switch alone does it the other way round.
        unsigned long opcode = t->opcode;
        if (opcode == 0x57e) {
            if (current == t->except->tryInfo)
                CloseTry(current);
            canon_OPEHTRYCATCH(t);
        } else if (opcode > 0x57e) {
            switch (opcode) {
            case 0x586:
            case 0x58b:
                CloseTry(current);
            case 0x57f:
                canon_OPEHTRYCATCH(t);
                break;
            case 0x587:
                continue;               // with a break the case would be left out, and the original tests for it
            }
        } else {
            switch (opcode) {
            case 0x547: {
                _eh_try_info *open = tls_0.state.currentTry;
                current = open;
                if (!open)
                    break;
                Tuple *target = t->src;
                if (Read_symbol(target)->state == open->number)
                    break;
                Tuple *after = Tuple::FindNextInstr(Read_symbol(target)->label);
                Tuple *before = Tuple::FindPrevInstr(Read_symbol(target)->label);
                if (!after || after->opcode == 0x57f || (before && before->opcode == 0x57f))
                    break;
                Tuple *leave = Tuple::MakeExcept(0x582, g_103fa54c);
                leave->src = Tuple::Copy(t->src, POOL_FUNCTION);
                leave->src->operandFlags |= 0x40;
                leave->except = (ExceptData *)getmem(0, sizeof(ExceptData));
                leave->except->info = tls_0.state.current;
                Tuple::InsertBefore(t, leave);
                break;
            }

            case 0x579:
                if (func->flags & FUNC_NOTHROW_CALLS) {
                    tagSYMBOL *function = func->symbol;
                    if ((((function->flags & SYMBOL_NOTHROW) ||
                          (function->storage == 4 && HasInfo(function) && function->info->bottomUp.IsNoThrow())) &&
                         !(func->flags & FUNC_CXX_EH)) ||
                        (tls_0.state.func != func && CurrentIsNoThrow() && !(CurrentFunc()->flags & FUNC_CXX_EH)))
                        t->except->flags |= EXCEPT_DISCARD;
                }
                states |= canon_OPPUSHSTATE(func, t, unshared);
                break;

            case 0x57a:
                if ((func->flags & FUNC_NOTHROW_CALLS) &&
                    ((IsNoThrow(func->symbol) && !(func->flags & FUNC_CXX_EH)) ||
                     (tls_0.state.func != func && CurrentIsNoThrow() && !(CurrentFunc()->flags & FUNC_CXX_EH))) &&
                    (t->except->flags & EXCEPT_KIND) == 2) {
                    Tuple::Remove(t, 0);
                    break;
                }
                canon_OPPOPSTATE(t);
                break;

            case 0x57b:
                next = canon_OPDTORACTION(t);
                break;

            case 0x57d: {
                _eh_try_info *region = t->except->tryInfo;
                region->outer = tls_0.state.currentTry;
                current = region;
                tls_0.state.currentTry = region;
                canon_OPEHTRYCATCH(t);
                break;
            }
            }
        }
    }

    _ReadWriteBarrier();        // the original tests states again when the function is empty
    if (!states)
        func->flags &= ~FUNC_CXX_STATES;
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    if (state->current)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ehexcept.c", 0x3c5);
}
