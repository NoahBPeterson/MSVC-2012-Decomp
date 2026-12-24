// Devirtualizes a call: replaces the callee operand with the real code address (typeSysInterface.obj).
struct tagFUNC;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x40];
    unsigned long field_40;
};
#pragma pack(pop)

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
struct tagSYM { char field_0[0x18]; Tuple *def; };

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    unsigned opcode;              // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;               // 0x10
    unsigned field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    unsigned short line;          // 0x20
    unsigned short symbolTag;
    tagSYM *sym;                  // 0x24
    void *reg;                    // 0x28
    Tuple *parameters;            // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34

    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *__fastcall MakeTmpVar(TupleType);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeUserAddr(tagSYMBOL *);
    static Tuple *__fastcall MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, Insert, Tuple *);
    static void __fastcall Free(Tuple *);
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern TupleType g_103f34e4;
extern TupleType g_103f35ec;

Tuple *SduRemoveNoEffectDef(Tuple *);
tagSYMBOL *libentry(const char *name, int, unsigned long);

// A symbol operand whose definition is known: that definition may be useless now.
static __forceinline void RemoveDefOf(Tuple *t)
{
    if (t && ((1 << t->kind) & 6) && t->sym->def)
        SduRemoveNoEffectDef(t);
}

namespace TypeSystem {
extern AccessControlled<int, ValidateNoWorkerWrite> fEasyDebugHelper;

// @ 0x10184880 forced 0,2,3,4,5,6,7,11,12/1,8,9,10; frame align pad
void DevirtualizeCall(unsigned, tagFUNC *, Tuple *t, unsigned type, unsigned long offset, tagSYMBOL *target)
{
    Tuple *codeAddr = Tuple::MakeCodeAddr(0x505, target);
    Tuple *callee = t->src;
    if (fEasyDebugHelper.value) {
        // call the debug helper with the type, the offset, the target and both addresses first
        Tuple *old = Tuple::MakeTmpVar(callee->type);
        Tuple::MakeUnary(0x510, old->type, old, callee, Tuple::InsertBefore, t);
        unsigned long id = target->field_40;
        Tuple *typeConst = Tuple::MakeIntConst(g_103f34e4, type);
        Tuple *offsetConst = Tuple::MakeIntConst(g_103f34e4, offset);
        Tuple *idConst = Tuple::MakeIntConst(g_103f34e4, id);
        Tuple *zeroConst = Tuple::MakeIntConst(g_103f34e4, 0);
        Tuple *arg1 = Tuple::MakeTmpUnary(0x50d, typeConst->type, typeConst, Tuple::InsertBefore, t);
        Tuple *arg2 = Tuple::MakeTmpUnary(0x50d, offsetConst->type, offsetConst, Tuple::InsertBefore, t);
        Tuple *arg3 = Tuple::MakeTmpUnary(0x50d, idConst->type, idConst, Tuple::InsertBefore, t);
        Tuple *arg4 = Tuple::MakeTmpUnary(0x50d, zeroConst->type, zeroConst, Tuple::InsertBefore, t);
        Tuple *arg5 = Tuple::MakeTmpUnary(0x50d, codeAddr->type, codeAddr, Tuple::InsertBefore, t);
        Tuple *arg6 = Tuple::MakeTmpUnary(0x50d, old->type, old, Tuple::InsertBefore, t);
        Tuple *helper = Tuple::MakeUserAddr(libentry("run_time_easy_debug_helper", 0, 0));
        Tuple *call = Tuple::MakeCall(0x545, g_103f35ec, 0, helper, 0, Tuple::InsertBefore, t);
        Tuple::AppendSrc(call, arg1->dst);
        Tuple::AppendSrc(call, arg2->dst);
        Tuple::AppendSrc(call, arg3->dst);
        Tuple::AppendSrc(call, arg4->dst);
        Tuple::AppendSrc(call, arg5->dst);
        Tuple::AppendSrc(call, arg6->dst);
        Tuple::ReplaceAndUnlinkSrc(t, callee, old);
    } else {
        Tuple::ReplaceAndUnlinkSrc(t, callee, codeAddr);
        RemoveDefOf(callee->src);
        RemoveDefOf(callee->dst);
        Tuple::Free(callee);
    }
}

}
