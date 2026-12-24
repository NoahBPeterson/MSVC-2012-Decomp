// build: ltcg
// WvmEhStateChange: what the wvm code generator inserts where the EH state changes from one try region to another.
//
// The few tuple members it uses are declared here and not taken from tuple.h, because the copy constructor of TupleType
// has to be __forceinline: c2 inlines nothing else into a function that is compiled with profile counts.

enum { KIND_LABEL = 0x1a };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int how);
};

struct TryNest {
    TryNest *previous;          // 0x00
    Tuple *start;               // 0x04
};

// The thread's state, from the offset where this file's own link puts it.
struct EhThreadState {
    char field_c0[0x12994 - 0xc0];
    int *tryMade;               // 0x12994: for each EH state, whether its try block is made
    char field_12998[4];
    TryNest *tryNest;           // 0x1299c: the enclosing try nest
};
extern __declspec(thread) EhThreadState tls_c0;

// A function's EH info record.
struct _eh_info {
    char field_0[0x10];
    unsigned flags;             // 0x10
    int field_14;               // 0x14
    int field_18;               // 0x18
    char field_1c[0x18];
    void *func;                 // 0x34
};

int __fastcall WvmEhReachable(int state, int target);
int __fastcall WvmEhCloseState(int state, Tuple *t);
_eh_info *__fastcall get_ehinfo(int state);
Tuple *__fastcall WvmEhMakeTryForFault(Tuple *label);
void __fastcall WvmNewTryNest(Tuple *start);
Tuple *__fastcall WvmEhSetDtorFlag(_eh_info *info, int one, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
extern TupleType g_103fa154;

static __forceinline Tuple *TryNestStart()
{
    Tuple *start = 0;
    if (tls_c0.tryNest)
        start = tls_c0.tryNest->start;
    return start;
}

// @ 0x10182950 open 88% regalloc: with the loop test kept at the top (counts), Remove without its dead argument, where/t in ebx and the block order forced, the code has the original's block order and is 318 bytes long against 332; the original gives ebx to the thread array and reloads t from its slot before each use, ours keeps the thread array elsewhere; reg, prio, spill and recalc lines on t, the thread array and the shared zero did not give that, nor did one variable for where and t
Tuple *__fastcall WvmEhStateChange(Tuple *where, int target, int state)
{
    if (WvmEhReachable(state, target)) {
        if (state != target)
            do
                state = WvmEhCloseState(state, where);
            while (state != target);
    } else {
        while (!WvmEhReachable(target, state))
            state = WvmEhCloseState(state, where);
        if (target != state) {
            Tuple *t = where;
            if (where->kind == KIND_LABEL) {
                t = Tuple::FindNextInstr(where);
                if (!t) {
                    t = Tuple::MakeExcept(0x4f6, g_103fa154);
                    Tuple::InsertAfter(where, t);
                }
            }
            _eh_info *info = get_ehinfo(target);
            for (;;) {
                int region = info->field_14;
                if (region == state)
                    break;
                if (info->func && !tls_c0.tryMade[region] && !(info->flags & 0x400)) {
                    Tuple *tryTup = WvmEhMakeTryForFault(TryNestStart());
                    Tuple::InsertBefore(t, tryTup);
                    if (info->flags & 0x2000)
                        WvmEhSetDtorFlag(info, 0, Tuple::InsertBefore, tryTup);
                    tls_c0.tryMade[info->field_14] = 1;
                    WvmNewTryNest(tryTup);
                }
                int id = info->field_18;
                if (id == -1)
                    break;
                info = get_ehinfo(id);
            }
            if (t->opcode == 0x4f6)
                Tuple::Remove(t, 0);
        }
    }
    return TryNestStart();
}
