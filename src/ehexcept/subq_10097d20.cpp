// build: ltcg
// (ltcg: the original knows that reinit_ehinfo leaves edx alone, and keeps `throwing` there.)
// The numbering pass's walk over a function (ehexcept.obj): keeps the stack of exception states in step with the
// tuples, and finds out which states a call can throw in.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class Tuple;
struct tagBLOCK;

class BottomUpInformation {
    unsigned char field_0[0x3a];
    unsigned char field_3a_0 : 4;
    unsigned char ipIsNoThrow : 1;
    unsigned char field_3a_5 : 3;
public:
    bool get_ipIsNoThrow();
    static bool __fastcall IsReadDeterministic(struct tagSYMBOL *);
    __forceinline bool IsNoThrow();
};
struct tagCALLGRAPHNODE {
    int field_0;
    struct tagSYMBOL *sym;          // +4
    char field_8[0x48];
    BottomUpInformation info;       // +0x50
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // +0x20
    char field_24[0x10];
    unsigned char storage;          // +0x34
    char field_35[6];
    unsigned field_3b_0 : 10;       // +0x3b
    unsigned isFunction : 1;
    unsigned field_3b_11 : 4;
    unsigned hasInfo : 1;
    unsigned field_3b_16 : 16;
    char field_3f[0x19];
    tagCALLGRAPHNODE *info;         // +0x58

    // The original isolates these bits before it tests them; the __assume keeps the shift.
    __forceinline unsigned HasInfo() { unsigned bit = hasInfo; __assume(bit <= 1); return bit; }
    __forceinline unsigned IsFunction() { unsigned bit = isFunction; __assume(bit <= 1); return bit; }
};
#pragma pack(pop)
struct tagSYMBASE { int field_0; tagSYMBOL *symbol; };
struct tagSYM {
    char field_0[0xc];
    tagSYMBASE *base;               // +0xc
};

class TupleType {
public:
    unsigned bits;
};
struct tagFUNCLET {
    char field_0[0x64];
    int pushCount;                  // +0x64
};
struct _eh_info {
    int field_0;
    _eh_info *next_all;
    _eh_info *next;                 // +8: the state below it on the stack
    _eh_info *canonical;
    unsigned flags;                 // +0x10: the kind is the low byte; 0x400 dead, 0x800 live
    int outer;
    int state;
    Tuple *tuples;
    int field_20[3];
    int uses;
    int count;                      // +0x30
    tagFUNCLET *func;               // +0x34
};
struct EHAUX {                      // of a push: the state is at +4; of an end marker: field_0 is the tuple it ends
    Tuple *other;
    _eh_info *info;
    unsigned how : 3;
    unsigned field_8_3 : 29;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; tagSYMBOL *symbol; };
    tagSYMBOL *callee;              // +0x28: of the inline markers
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    EHAUX *aux;
    static void Remove(Tuple *, int);
    static Tuple *FindUse(Tuple *, Tuple **);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // +0x1c
    Tuple *last;                    // +0x20
};
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // +8
    char field_c[0xd8];
    unsigned flags;                 // +0xe4
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

struct ThreadState {
    char field_0[8];
    struct WorkerState {            // +8
        char field_0[0xdb2c - 8];
        int field_db2c;
        int field_db30;
        _eh_info *returned;         // +0xdb34: the state of the value being returned
        char field_db38[8];
        _eh_info *top;              // +0xdb40: the top of the stack of states
        char field_db44[0xc];
        _eh_info *byState[32];      // +0xdb50
        char field_dbd0[0xdd00 - 0xdbd0];
        int readOnly;               // +0xdd00: a worker thread that must not look at the summaries
    } worker;
};
__declspec(thread) ThreadState tls_0;

// The body from states.cpp: the walk relies on edx coming back from this call unchanged.
__declspec(noinline) void reinit_ehinfo()
{
    tls_0.worker.field_db2c = 0;
    tls_0.worker.top = 0;
    for (int i = 0; i < 32; ++i)
        tls_0.worker.byState[i] = 0;
}
void EhMarkLiveStates();
int NumOPPUSHSTATE(Tuple *, int, int);
int NumOPPOPSTATE(Tuple *, int, int);
int NumOPDTORACTION(Tuple *, int, int);
void SduRemoveTuple(Tuple *);

static __forceinline bool MayReadSummaries()
{
    ThreadState::WorkerState *state = &tls_0.worker;
    __assume(state != 0);
    return state->readOnly == 0;
}
__forceinline bool BottomUpInformation::IsNoThrow()
{
    tagCALLGRAPHNODE *node = (tagCALLGRAPHNODE *)((char *)this - 0x50);
    if (CGnodes.value == 0 || !MayReadSummaries() || !IsReadDeterministic(node->sym))
        return false;
    return ipIsNoThrow;
}

static __forceinline tagCALLGRAPHNODE *NodeOf(tagSYMBOL *symbol)
{
    __assume(symbol != 0);
    return symbol->info;
}
static __forceinline bool SummarySaysNoThrow(tagSYMBOL *symbol)
{
    return NodeOf(symbol)->info.get_ipIsNoThrow();
}
// Two bits come back in one number; the original masks before it shifts, and widens the number twice.
static __forceinline unsigned Masked(signed char narrow, unsigned mask)
{
    int value = narrow;
    __assume(value < 128);
    unsigned bits = value & mask;
    __assume(bits <= mask);
    return bits;
}

// EhMarkLiveStates, which c2 has expanded at the call and called at the other place.
static __forceinline void MarkLiveStates()
{
    for (_eh_info *info = tls_0.worker.top; info; info = info->next) {
        if (info->flags & 0x800)
            break;
        info->flags |= 0x800;
    }
    if (tls_0.worker.returned)
        (*(_eh_info *volatile *)&tls_0.worker.returned)->flags |= 0x800;    // read again in the original
}

static __forceinline tagSYMBOL *CalleeOf(Tuple *call)
{
    Tuple *target = call->src;
    if (target->kind == 4)
        return target->symbol;
    unsigned mask = (1u << target->kind) & 0x1e;
    __assume(mask <= 0x1e);
    if (mask) {
        tagSYMBOL *symbol = target->sym->base->symbol;
        if (symbol && symbol->IsFunction())
            return symbol;
    }
    return 0;
}

// @ 0x10097d20 forced 0,1,2,3,4,5,6,7,8,52,53,54,55,56,57,58,93,94,95,97,18,19,20,21,26,27,28,29,30,31,32,33,34,36,37,40,38,41,43,9,13,14,15,91,92,74,75,77,78,79,80,81,82,83,84,86,70,71,72,39,35,60,61,62,63,64,65,66,67,68,69,16,17,22,25,44,45,46,47,49,85,87,88,90,73,96,76,42,10,11,12,23,24,50,51,89,48,59; frame align pad; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?NumOPPUSHSTATE@@YIHPAVTuple@@HH@Z dead=2; cse L53#1 off; cse L108#2 off
int EhSyncWalk(tagFUNC *func, int renumber)
{
    int throwing = 0;
    int sawLive = 0;
    int depth = 0;
    int first = 1;
    int noThrow = 0;

    reinit_ehinfo();
    Tuple *end = func->graph->last->last;
    Tuple *t = func->graph->first->first->next;
    Tuple *next;
    for (; t != end; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x545:
            if (!renumber && !noThrow) {
                tagSYMBOL *callee = CalleeOf(t);
                if (!(func->flags & 0x20) || !callee
                    || (!(callee->flags & 0x800)
                        && !(callee->storage == 4 && callee->HasInfo() && callee->info->info.IsNoThrow())))
                    MarkLiveStates();
            }
            break;
        case 0x579: {
            _eh_info *info = t->aux->info;
            if (NumOPPUSHSTATE(t, 0, renumber)) {
                if (first) {
                    info->count = info->func->pushCount;
                    first = 0;
                }
                depth++;
            }
            if (!renumber)
                info->flags = (info->flags & ~0x800) | 0x400;
            else if (info->flags & 0x400)
                SduRemoveTuple(t);
            break;
        }
        case 0x57b:
            break;
        case 0x57c:
            t = t->aux->other;
        case 0x57a: {
            int result;
            if (t->aux->how == 2)
                result = NumOPPOPSTATE(t, 0, renumber);
            else
                result = NumOPDTORACTION(t, 0, renumber);
            if (result == -1)
                break;
            if (!renumber) {
                throwing |= Masked((signed char)result, 1);
                sawLive |= Masked((signed char)result, 2) >> 1;
            }
            if (!t->aux->other) {
                if (t->opcode == 0x57b) {
                    Tuple *mark = t->next;
                    while (mark->opcode != 0x57c || mark->aux->other != t)
                        mark = mark->next;
                    Tuple::Remove(mark, 0);
                }
                if (t->dst) {
                    Tuple *use;
                    Tuple *user = Tuple::FindUse(t, &use);
                    Tuple::RemoveSrc(user, use);
                    Tuple::RemoveDst(t, t->dst);
                }
                Tuple::Remove(t, 0);
            }
            break;
        }
        case 0x581:
            if (!renumber) {
                _eh_info *info = t->aux->info;
                if (info->flags & 0x800) {
                    info->flags &= ~0x400;
                    sawLive = 1;
                } else {
                    throwing = 1;
                }
            }
            break;
        case 0x5a4: {
            tagSYMBOL *callee = t->callee;
            if ((callee->flags & 0x800)
                || (callee->storage == 4 && callee->HasInfo() && SummarySaysNoThrow(callee)))
                noThrow--;
            break;
        }
        case 0x5a3: {
            tagSYMBOL *callee = t->callee;
            if ((callee->flags & 0x800)
                || (callee->storage == 4 && callee->HasInfo() && SummarySaysNoThrow(callee)))
                noThrow++;
            break;
        }
        case 0x528:
            if (depth) {
                depth--;
                _eh_info *value = tls_0.worker.returned;
                value->count--;
                _ReadWriteBarrier();    // the original compares the count in memory again
                if (value->count == 0) {
                    value = tls_0.worker.returned;
                    if (!renumber) {
                        if (value->flags & 0x800) {
                            sawLive |= 1;
                            value->flags &= ~0x400;
                        } else {
                            throwing |= 1;
                        }
                    } else if (value->flags & 0x400) {
                        tls_0.worker.returned = 0;
                    }
                }
            }
            break;
        default:
            if (!renumber && (t->flags & 1) && !(func->flags & 0x20))
                EhMarkLiveStates();
            break;
        }
    }
    if (!renumber && !sawLive)
        func->flags &= ~0x200000;
    return throwing;
}
