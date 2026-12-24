// cap.obj: insert probe calls into a function.
#include "accessors.h"

enum tagMEMPOOL;
class Tuple;

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct FunctionInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;                       // 0x50
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    Tuple *definition;                                  // 0x18  the one tuple that sets it
    char field_1c[4];
    unsigned char flags;                                // 0x20
    char field_21[0x13];
    unsigned char storage;                              // 0x34
    char field_35[6];
    unsigned field_3b_0 : 15;                           // 0x3b
    unsigned hasInfo : 1;
    unsigned field_3b_16 : 16;
    char field_3f[0x19];
    FunctionInfo *info;                                 // 0x58
};
#pragma pack(pop)

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
enum { TUPLE_IS_INSTR = 1 };    // in Tuple::flags
class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x4
    int opcode;                                         // 0x8
    unsigned char kind;                                 // 0xc
    unsigned char flags;
    char field_e[0xa];
    Tuple *prev;                                        // 0x18
    char field_1c[8];
    tagSYMBOL *sym;                                     // 0x24
    char field_28[8];
    Tuple *src;                                         // 0x30
    Tuple *dst;

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *sym);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c, Tuple *d,
                                unsigned short number, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
};
struct Graph { tagBLOCK *head; };
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    Graph *graph;                                       // 0x8
    char field_c[0xda];
    unsigned char flags;                                // 0xe6
};
struct Module {
    char field_0[0x398];
    unsigned flags;                                     // 0x398
};
struct ThreadState {
    char field_0[0x848];
    Module *module;
};
extern __declspec(thread) ThreadState tls_8;
extern TupleType g_103fa348;                            // the type of a pointer
extern TupleType g_103fa34c;                            // the type of the probe intrinsics

Tuple *CapChangeSDSUtoSDMU(Tuple *t);

CHECKED_READ(definition)
CHECKED_READ(dst)
CHECKED_READ(info)
CHECKED_READ(src)
CHECKED_READ(sym)

// Whether a leaf names a symbol; the mask stays in a local, as c2 keeps the `and`.
static __forceinline int NamesSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Whether a leaf is a symbol with one definition.
static __forceinline int HasDefinition(Tuple *t)
{
    return NamesSymbol(t) && Read_definition(Read_sym(t));
}

static __forceinline int HasInfo(tagSYMBOL *sym)
{
    int bit = sym->hasInfo;
    return bit;
}

// True for a call of a function that is known never to return.
static __forceinline int NeverReturns(Tuple *call)
{
    Tuple *callee = Read_src(call);
    if (callee->kind == 4 && Read_sym(callee)) {
        tagSYMBOL *sym = Read_sym(callee);
        if (sym->flags & 0x80)
            return 1;
        if (sym->storage == 4 && HasInfo(sym) && Read_info(Read_sym(callee))->bottomUp.get_ipIsNoReturn())
            return 1;
    }
    return 0;
}

static __forceinline int EndsRun(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;                // kinds 0x11 and 0x13
    return mask || t->kind == 0x1a || t->kind == 0x15 && t->opcode == 0x555 || t->kind == 0x18;
}

// Puts the call-attributed-profiling intrinsics around the calls of a function: 0xba2 with the function and the callee
// before a call, 0xba3 with the function after one that returns.
// @ 0x10223120 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; cse L23#2 off; cse L29#10 off; cse L29#5 off; reg s849 ecx
void CapInsertProbes(tagFUNC *func)
{
    TupleType pointer = g_103fa348;
    if (func->flags & 1)
        return;
    Tuple *start = 0;                                   // before the first instruction of the run; nothing reads it
    for (Tuple *t = func->graph->head->first; t; t = t->next) {
        if (EndsRun(t)) {
            start = 0;
            continue;
        }
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (!start)
            start = t->prev;
        ThreadState *state = &tls_8;
        if (!(state->module->flags & 0x1000) || t->kind != 0xe)
            continue;
        Tuple *callee = t->src;
        if (HasDefinition(callee))
            CapChangeSDSUtoSDMU(Read_definition(Read_sym(callee)));
        else if (callee->kind == 6 && (!Read_src(callee) || HasDefinition(Read_src(callee))) &&
                 (!Read_dst(callee) || HasDefinition(Read_dst(callee))))
            CapChangeSDSUtoSDMU(Read_definition(Read_sym(Read_src(callee))));
        Tuple *self = Tuple::MakeCodeAddr(0x505, func->sym);
        Tuple *address = Tuple::Copy(t->src, (tagMEMPOOL)0);
        Tuple *target = Tuple::MakeTmpUnary(0x50d, pointer, address, Tuple::InsertBefore, t);
        Tuple *caller = Tuple::MakeTmpUnary(0x50d, pointer, self, Tuple::InsertBefore, t);
        Tuple::MakeIntrinsic(0x553, g_103fa34c, 0, caller->dst, target->dst, 0, 0, 0xba2, Tuple::InsertBefore, t);
        if (NeverReturns(t))
            continue;
        self = Tuple::MakeCodeAddr(0x505, func->sym);
        Tuple *next = t->next;
        caller = Tuple::MakeTmpUnary(0x50d, pointer, self, Tuple::InsertBefore, next);
        Tuple::MakeIntrinsic(0x553, g_103fa34c, 0, caller->dst, 0, 0, 0, 0xba3, Tuple::InsertBefore, next);
    }
}
