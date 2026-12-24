// finlower.obj: a call followed only by the return becomes a jump to the callee.
// build: ltcg

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;

enum {
    KIND_REG = 1,                   // a register operand
    KIND_LABEL = 0x1a,
};

enum { TUPLE_IS_INSTR = 1 };        // Tuple::flags

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *field_c;                // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20: of a register
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // 0x08
    char field_c[0x3c];
    int firstLine;                  // 0x48
    char field_4c[0x98];
    unsigned field_e4 : 19;         // 0xe4
    unsigned field_e4_19 : 1;       // a function that must not touch register 3 at its end
    unsigned field_e4_20 : 12;
};

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x3f];
    int references;                 // 0x3f
};
#pragma pack(pop)

struct Options {
    char field_0[0x394];
    unsigned field_394;             // 0x394
};

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

// tuple.h has no declarations of TransferSrcs and Volatilize, and 0x48 is an int here.
class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    union {
        tagSYM *indirectSym;        // 0x2c: of a memory operand
        struct LabelInfo *label;    //       of a label
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned char field_38;         // 0x38
    char field_39[7];
    int field_40;                   // 0x40
    int field_44;                   // 0x44
    int stackArgSize;               // 0x48: of a call

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static tagSYM *GetParameter(Tuple *t, int n);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *target, Tuple *b, Tuple *c,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *dst);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static void TransferSrcs(Tuple *to, Tuple *from);
    static int HasVolatile(Tuple *t);
    static Tuple *Volatilize(Tuple *t, int on);
    static void Remove(Tuple *t, int how);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};

extern const unsigned long RegAttrib[];
extern const unsigned long SymExtractOpcode[];
extern AccessControlled<int, ValidateNoWorkerWrite> DebugCallSiteInfo;

// The thread's state starts at offset 8 of the thread's block.
struct ThreadState {
    char field_0[0x848];
    Options *options;               // 0x848
    char field_84c[0xd45c];
    unsigned fileLine;              // 0xdca8: the line being compiled, in its file
    char field_dcac[8];
    unsigned functionLine;          // 0xdcb4: and in its function
    char field_dcb8[0x48];
    int speed;                      // 0xdd00
    char field_dd04[0x46e8];
    int field_123ec;                // 0x123ec
};

struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;       // defined here so that the file's own link gives it offset 0

int LoCheckCallRetToJmp(Tuple *ret, tagFUNC *func, Tuple *call, Tuple **last, Tuple ***args);
int csize(tagFUNC *func, Tuple *t);
bool StackHasOnlyArgumentArea(tagFUNC *func);
void MscCollectRegsKilledByTailcall(Tuple *t, tagFUNC *func);
Tuple *ArgumentIsSameSlotParameter(tagFUNC *func, Tuple *arg);

// By value, with the pointer assumed: the original loads the kind again at each of these tests.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// volatile: the original loads the kind into a register for each of these tests.
static __forceinline unsigned char KindOf(tagSYM *sym)
{
    return *(volatile unsigned char *)&sym->kind;
}

static __forceinline bool IsVariable(tagSYM *sym)
{
    return KindOf(sym) == 4 || KindOf(sym) == 3 || KindOf(sym) == 5 || KindOf(sym) == 6;
}

static __forceinline bool IsAddressable(tagSYM *sym)
{
    return KindOf(sym) == 3 || KindOf(sym) == 4 || KindOf(sym) == 5 || KindOf(sym) == 6;
}

static __forceinline unsigned char LoadKind(Tuple *t)
{
    return *(volatile unsigned char *)&t->kind;
}

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

__declspec(noinline) void Tuple::TransferSrcs(Tuple *to, Tuple *from)
{
    Tuple *last = 0;
    for (Tuple *t = to->src; t; t = t->next)
        last = t;
    if (!last)
        to->src = from->src;
    else
        last->next = from->src;
    unsigned char flags = from->field_38;
    from->src = 0;
    to->field_38 |= flags & 1;
}

// @ 0x1016cba0 forced 0,1,2,3,12,6,7,8,9,10,34,13,14,5,15,68,69,70,95,96,67,35,36,37,11,16,17,18,19,43,44,81,82,45,109,71,75,76,73,47,83,80,20,21,22,23,28,30,57,58,59,94,31,33,29,4~,72~,38,39,40,41,60,42,61,62,63,64,65,66,92,100,103,101,102,104,93,24,51,52,53,86,87,88,105,106,107,25,50,26,55,48,27,49,46,89,90,91,108~,84,54,85,56,74/77,78,79,97,98,99,110,111,32; conv ?csize@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; counts entry=100000 bi@1.0=0:0:0 bi@53.0=0:0:0 bi@85.0=0:0:0 bi@141.0=0:0:0 bi@217.0=0:0:0 bi@253.0=0:0:0 bi@261.0=0:0:0 fill; speed off; spill k0; prio _same$1 first; reg _slot$1#1 ecx; reg _line$1 ecx; reg __tls_index$1#1 ebx; reg __tls_array$1 ecx; reg _last$2 edx; corder _last$ < _func$1; reg _last$1 eax; frame align pad; reg t905 edx
bool __fastcall LoFinalTryCallRetToJmp(Tuple *t, tagFUNC *func)
{
    Tuple *p = t->prev;
    bool labels = false;
    while (p != 0) {
        if ((p->opcode == 0x7e || p->opcode == 0x141) && KindOf(p->dst) == KIND_REG) {
            p = p->prev;
            continue;
        }
        if (KindOf(p) != KIND_LABEL)
            break;
        if (p->label->references)
            labels = true;
        p = p->prev;
    }
    if (KindOf(p) != 0xe)
        return false;

    Tuple *last = 0;
    Tuple **args;
    if (!LoCheckCallRetToJmp(t, func, p, &last, &args))
        return false;
    int keeps3 = func->field_e4_19;
    if (keeps3) {
        for (Tuple *tail = func->graph->last->last; tail; tail = tail->prev) {
            if (!(tail->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *dst = tail->dst;
            if (dst && KindOf(dst) == KIND_REG && dst->reg->field_c->number == 3)
                return false;
        }
    }

    Tuple *end;
    if (labels) {
        if (keeps3)
            return false;
        int size = 0;
        end = last;
        for (Tuple *counted = p->next; counted != last->next; counted = counted->next) {
            if (counted->flags & TUPLE_IS_INSTR)
                size += csize(func, counted);
        }
        if (StackHasOnlyArgumentArea(func))
            size -= 4;
        if (!State()->speed && size > 0)
            return false;
        if (size > 7)
            return false;
        Tuple *where = p->next;
        for (Tuple *original = where; original; original = original->next) {
            if (original->kind == KIND_LABEL)
                continue;
            Tuple *copy = Tuple::Copy(original, MEMPOOL_ZERO);
            Tuple::InsertBefore(where, copy);
            if (original->kind == 0xf) {
                end = copy;
                break;
            }
        }
    } else {
        end = last;
    }

    Tuple *target = p->src;
    for (Tuple *s = target; s; s = s->next) {
        unsigned char kind = s->kind;
        if ((kind == KIND_REG && s->reg && s->reg->kind == s->kind && (RegAttrib[s->reg->number] & s->kind))
            || (s->kind == 2 && IsVariable(s->sym))
            || ((kind == 6 || kind == 5) && s->indirectSym && IsAddressable(s->indirectSym))) {
            Tuple *phys = Tuple::MakePhysReg(1, target->type);
            Tuple::MakeUnary(0x13b, p->src->type, phys, p->src, Tuple::InsertBefore, p);
            Tuple::ReplaceSrc(p, p->src, phys);
            break;
        }
    }

    Tuple *start = Tuple::FindNext(func->graph->first->first, 0x17);
    for (int offset = 0x20; offset < p->stackArgSize; offset += 8) {
        int slot = offset / 8;
        Tuple *arg = args[slot];
        args[slot] = 0;
        last = arg;
        if (arg) {
            Tuple *same = ArgumentIsSameSlotParameter(func, arg);
            if (same) {
                args[slot] = same;
                Tuple::Remove(last, 0);
            } else {
                tagSYM *sym = Tuple::GetParameter(start, slot + 1);
                Tuple::ReplaceDst(last, last->dst,
                                  Tuple::MakeSym(SymExtractOpcode[sym->kind], last->type, sym));
            }
        }
    }
    for (int i = 0x20; i < p->stackArgSize; i += 8) {
        Tuple *passed = args[i / 8];
        if (passed) {
            tagSYM *local = passed->dst->reg;
            for (Tuple *user = passed->next; user; user = user->next) {
                if (!(user->flags & TUPLE_IS_INSTR))
                    continue;
                if (Tuple::FindSrcRegInterf(user, local))
                    break;
                if ((1 << user->kind) & 0xa0000)
                    break;
                if (user->kind == 0xf || Tuple::FindDstRegInterf(user, local)) {
                    Tuple::Remove(passed, 0);
                    break;
                }
            }
        }
    }

    unsigned long opcode = LoadKind(p->src) == 4 ? 0x103 : 0x104;
    tls_0.state.functionLine = p->line;
    _ReadWriteBarrier();            // the original loads the line again
    unsigned short line = p->line;
    if (line)
        tls_0.state.fileLine = line + func->firstLine;
    Tuple *jump = Tuple::MakeBranch(opcode, 0, Tuple::UnlinkSrc(p, p->src), 0, 0, Tuple::InsertBefore, end);
    if (DebugCallSiteInfo && !tls_0.state.field_123ec && (tls_0.state.options->field_394 & 0x1000))
        jump->field_40 = p->field_44;
    MscCollectRegsKilledByTailcall(p, func);
    Tuple::TransferSrcs(jump, p);
    if (Tuple::HasVolatile(jump))
        Tuple::Volatilize(jump, 1);
    Tuple::Remove(p, 0);
    Tuple::Remove(end, 0);
    return true;
}
