// build: ltcg /O1 /Ob1
// Removing the instructions of a deleted block.
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(src)
CHECKED_READ(sym)

struct SymType {
    char pad_0[0x10];
    int other;                   // 0x10
};
class Tuple;
struct tagSYM {
    char pad_0[0xc];
    SymType *info;               // 0xc
    char pad_10[8];
    Tuple *def;                  // 0x18
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                 // 0x4
    unsigned opcode;             // 0x8
    unsigned char kind;          // 0xc
    unsigned char listed : 1;    // 0xd
    char pad_e[0x16];
    tagSYM *sym;                 // 0x24
    char pad_28[8];
    Tuple *src;                  // 0x30

    static void Remove(Tuple *t, int flag);
    static void RemoveBranch(Tuple *t);
    static void RemoveSwitch(Tuple *t);
    static void RemoveLabel(Tuple *t);
    static Tuple *__fastcall ChangeToSym(Tuple *t);
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                // 0x1c
    Tuple *last;                 // 0x20
};
struct tagGOPTLIST;
struct GloboptTls {
    char pad_0[0xdd85];
    unsigned char inLoop;        // 0xdd85
    char pad_1[0xde64 - 0xdd86];
    unsigned char storeDied;     // 0xde64
    char pad_2;
    unsigned char loopStoreDied; // 0xde66
    char pad_3[0xde74 - 0xde67];
    tagGOPTLIST *candidates;     // 0xde74
};
__declspec(thread) GloboptTls tls_0;

// The callee is given with its body (its own unit is globdf/kill_t097.cpp): the caller keeps the end of the list in edx
// across the call because the compiler knows that the callee leaves edx alone.
__declspec(noinline) void GdfNoteDeadStore(Tuple *t)
{
    if (tls_0.inLoop)
        tls_0.loopStoreDied = 1;
    tls_0.storeDied = 1;
}

tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *item);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

// The state is asked for anew at each use, as an accessor would.
static __forceinline GloboptTls *State()
{
    GloboptTls *state = &tls_0;
    __assume(state != 0);
    return state;
}

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md);
// the expression in place lets the compiler narrow the test.
static __forceinline int SymKindMask(unsigned kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Delete the instructions of a block that can no longer be reached. The kinds 0x17 to 0x19 stay, a label (0x1a)
// goes when it has no source operand, and a 0x528 instruction stays but gives up the definition of its symbol.
// @ 0x10157000 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,20,21,22,23,29,24,25,27,28,17,26/18,19; speed off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?GdfNoteDeadStore@@YIXPAVTuple@@@Z dead=0; counts entry=10000000 fill @1=10000000 @2=52132834 @3=0 @4=10000000 L6#1=62132834/0 L8#1=62132834/0 L22#1=299345/3521983 L26#1=0/51407858 v@1=2:6903648,1:51407858,12:3821331; shrinkwrap off; frame align pad
void __fastcall GoptDeleteTuples(tagBLOCK *block, int noteStores)
{
    Tuple *last = block->last;
    Tuple *t = block->first->next;
    while (t != last) {
        Tuple *next = t->next;
        if (noteStores && t->listed)
            GdfNoteDeadStore(t);
        if (State()->candidates && t->listed)
            State()->candidates = GoptListRemove(State()->candidates, t);
        switch (t->kind) {
        case 0x11:
            Tuple::RemoveBranch(t);
            break;
        case 0x13:
            Tuple::RemoveSwitch(t);
            break;
        case 0x17:
        case 0x18:
        case 0x19:
            break;
        case 0x1a:
            if (!t->src)
                Tuple::RemoveLabel(t);
            break;
        default:
            if (t->opcode != 0x528) {
                Tuple::Remove(t, 0);
                break;
            }
            if (t->src && SymKindMask(t->src->kind) && Read_sym(t->src)->def) {
                if (Read_sym(t->src)->info->other)
                    SymSetSyDef(Read_sym(t->src), 0);
                else
                    Read_sym(t->src)->def = 0;
                Tuple::ChangeToSym(t->src);
            }
            break;
        }
        t = next;
    }
}
