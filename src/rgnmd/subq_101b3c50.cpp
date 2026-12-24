// build: ltcg
// RgnMdGenSehIntrin: the machine code of the SEH intrinsics that the front end leaves in the instruction stream.
class Tuple;
struct tagSYMBOL;
struct tagSYM;
enum REGIONKIND { REGION_2 = 2, REGION_EXCEPT = 3, REGION_FILTER = 4, REGION_FUNCTION = 5, REGION_6 = 6, REGION_7 = 7 };
enum tagMEMPOOL { functionPool = 0 };
enum { TUPLE_IS_INSTR = 1, KIND_BLOCK = 0x19 };

class TupleType {
public:
    union {
        unsigned bits;
        struct { unsigned short size : 12; unsigned short rest : 4; };
    };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagREGION {
    int field_0;
    int kind;                           // 0x4
    char field_8[8];
    tagREGION *parent;                  // 0x10
    char field_14[0x10];
    union {
        tagSYMBOL *funcletFrame;        // 0x24: the frame pointer kept for a funclet
        tagREGION *guarded;             // 0x24: of a __finally: the region it belongs to
    };
    char field_28[4];
    tagSYMBOL *functionFrame;           // 0x2c: the same for the function
    tagSYM *handlerInput;               // 0x30: what the handler is given
    tagSYM *exceptionCode;              // 0x34
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x10];
    int field_10;                       // 0x10
    char field_14[0x23];
    Tuple *label;                       // 0x37
    char field_3b[0xc];
    unsigned short labelFlags;          // 0x47
};
#pragma pack(pop)
struct tagSYM {
    char field_0[0xa];
    unsigned char flags;                // 0xa
    unsigned char field_b;
    tagSYMBOL *symbol;                  // 0xc
    char field_10[8];
    Tuple *def;                         // 0x18
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e, field_f;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    tagREGION *region;                  // 0x1c
    int field_20;
    union { tagSYM *sym; tagSYMBOL *symbol; };  // 0x24
    int field_28, field_2c;
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38[4];
    unsigned short intrinNum;           // 0x48

    static tagREGION *GetRegion(Tuple *);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeCodeAddr(unsigned long op, tagSYMBOL *symbol);
    static Tuple *MakeUserVar(tagSYMBOL *symbol);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindNextInstrBB(Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    void set_region(tagREGION *region);
    static Tuple *MakeCall(unsigned long op, TupleType type, Tuple *dst, Tuple *address, unsigned char,
                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};
struct tagFUNC {
    char field_0[0x2c];
    tagREGION *region;                  // 0x2c
    char field_30[0x74];
    int outArgBytes;                    // 0xa4: the stack kept for arguments
};
struct ThreadState {
    char field_0[0x1073c - 0];
    int field_1073c;                    // 0x1073c
    char field_10740[0x113f4 - 0x10740];
    char *registers;                    // 0x113f4: the symbols of the registers, 0x64 bytes each
    char field_113f8[0x123f4 - 0x113f8];
    int noRegions;                      // 0x123f4
};
struct ThreadBlock {
    union {
        ThreadState state;
        struct { char field_0[0xdccc]; tagFUNC *func; };    // 0xdccc
    };
};
__declspec(thread) ThreadBlock tls_0;

extern TupleType g_103fa848;            // a pointer
extern TupleType g_103fa840;            // no value
extern TupleType g_103fa850;            // the 8-bit type of a sub-register

tagREGION *RgnFindContainingKind(tagREGION *region, REGIONKIND kind);
void SymSetSyDef(tagSYM *sym, Tuple *def);
tagSYM *SymMakeTmpVar(TupleType type);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
void ItfAddPasForTmpVar(tagSYM *sym);
tagSYMBOL *newname(unsigned kind, long storage, unsigned short, tagMEMPOOL pool, int size, unsigned long);
tagSYMBOL *libentry(const char *name, int, unsigned long);
unsigned long MapOpcode(unsigned long opcode);

// These stand here because the original's callers know which registers they leave alone and what they do not read.
__declspec(noinline) void Tuple::set_region(tagREGION *newRegion)
{
    region = tls_0.state.noRegions ? 0 : newRegion;
}
__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}
__declspec(noinline) tagREGION *RgnFindParentKind(tagREGION *region, REGIONKIND)
{
    for (;;) {
        if (!region)
            break;
        if (region->kind == REGION_EXCEPT)
            break;
        region = region->parent;
    }
    return region;
}
__declspec(noinline) Tuple *LoMakeCall(unsigned long, TupleType type, Tuple *dst, Tuple *address, unsigned char,
                                       void (__fastcall *)(Tuple *, Tuple *), Tuple *where)
{
    return Tuple::MakeCall(0x18, type, dst, address, 0, Tuple::InsertBefore, where);
}

static __forceinline tagSYM *Sym(Tuple *leaf)
{
    __assume(leaf != 0);
    return leaf->sym;
}
static __forceinline int IsTemp(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
// Handlers of these kinds run in the frame of the region around them.
static __forceinline tagREGION *Outer(tagREGION *region)
{
    if (region->kind == REGION_EXCEPT || region->kind == REGION_2 || region->kind == REGION_7)
        return region->parent;
    return region->parent->parent;
}
// Copies a symbol to t's destination, in front of t.
static __forceinline Tuple *CopySymbol(Tuple *t, tagSYM *sym)
{
    TupleType type = t->dst->type;
    Tuple *value = Tuple::MakeSym(0x4fc, type, sym);
    return Tuple::MakeUnary(0x13b, type, t->dst, value, Tuple::InsertBefore, t);
}
#define REGISTER(n) ((tagSYM *)(state->registers + (n) * 0x64))

// Turns the intrinsic t into code in front of it and returns the last instruction made. *label is where the unwinding
// intrinsic goes on.
// @ 0x101b3c50 open 92% regalloc: the made instruction is kept in esi and its destination in edi (the original: edi and esi, and it also stores the instruction to result's stack slot); the calls of LoMakeCall and MakeCodeAddr need conv lines (dead=0,4,5 and align), the frame the padding
Tuple *RgnMdGenSehIntrin(Tuple *t, Tuple **label)
{
    Tuple *result = 0;
    tagSYM *sym;
    switch (t->intrinNum) {
    case 0xd7: {
        // The low part of what the function's region keeps.
        tagSYM *info = RgnFindContainingKind(Tuple::GetRegion(t), REGION_FUNCTION)->guarded->handlerInput;
        TupleType type = t->dst->type;
        if (type.size != 1) {
            tagSYM *low = SymMakeEquiv(info, g_103fa850, 1, 0);
            Tuple *widened = Tuple::MakeTmpUnary(0x514, type, Tuple::MakeSym(0x4fc, g_103fa850, low),
                                                 Tuple::InsertBefore, t);
            widened->set_region(t->region);
            result = widened->dst;
        }
        result = Tuple::MakeUnary(0x13b, type, t->dst, result, Tuple::InsertBefore, t);
        break;
    }
    case 0xd9: {
        tagREGION *region = Tuple::GetRegion(t);
        while (region->kind != REGION_FILTER && region->kind != REGION_6)
            region = region->parent;
        sym = region->parent->handlerInput;
        result = CopySymbol(t, sym);
        break;
    }
    case 0xda:
        sym = RgnFindParentKind(Tuple::GetRegion(t), REGION_EXCEPT)->exceptionCode;
        result = CopySymbol(t, sym);
        break;
    default: {
        ThreadState *state = &tls_0.state;
        Tuple *target = Tuple::MakeReg(0x4fb, g_103fa848, SymMakeTmpVar(g_103fa848), REGISTER(3));
        Tuple *move = Tuple::MakeUnary(0x13b, g_103fa848, target, Tuple::MakeCodeAddr(0x505, (*label)->symbol),
                                       Tuple::InsertBefore, t);
        move->set_region(t->region);
        (*label)->symbol->labelFlags |= 8;
        Tuple *next = Tuple::FindNextInstr((*label)->symbol->label);
        tagREGION *region = next ? Tuple::GetRegion(next) : tls_0.func->region;
        while (Outer(region) && region->kind != REGION_FUNCTION)
            region = Outer(region);
        tagSYMBOL **frame = region->kind == REGION_FUNCTION ? &region->functionFrame : &region->funcletFrame;
        if (!*frame) {
            *frame = newname(3, 8, 1, functionPool, 4, 0);
            tagSYM *var = SymMakeUserVar(*frame);
            var->flags |= 4;
            ItfAddPasForTmpVar(var);
        }
        Tuple *base = Tuple::MakeReg(0x4fb, g_103fa848, SymMakeTmpVar(g_103fa848), REGISTER(2));
        move = Tuple::MakeUnary(0x13b, g_103fa848, base, Tuple::MakeUserVar(*frame), Tuple::InsertBefore, t);
        move->set_region(t->region);
        tagSYMBOL *unwind = libentry("_local_unwind", 0, 0);
        Tuple *call = LoMakeCall(0x18, g_103fa840, 0, Tuple::MakeCodeAddr(0x505, unwind), 0,
                                 Tuple::InsertBefore, t);
        call->set_region(t->region);
        Tuple::AppendSrc(call, target);
        Tuple::AppendSrc(call, base);
        tagFUNC *func = tls_0.func;
        func->outArgBytes = func->outArgBytes < 0x20 ? 0x20 : func->outArgBytes;
        next = Tuple::FindNextInstrBB(t);
        if (state->field_1073c) {
            while (next && next->opcode == 0x58f)
                next = Tuple::FindNextInstrBB(next);
        }
        if (next && next->opcode == 0x103)
            next->opcode = MapOpcode(0x54e);
        return call;
    }
    }
    result->set_region(t->region);
    if (IsTemp(result->dst) && Sym(result->dst)->def) {
        if (Sym(result->dst)->symbol->field_10)
            SymSetSyDef(Sym(result->dst), result);
        else
            Sym(result->dst)->def = result;
    }
    return result;
}
