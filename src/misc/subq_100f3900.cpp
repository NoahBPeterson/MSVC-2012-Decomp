// build: ltcg /Ob1
// MscGlobalCtorOpt (misc.obj): the function that runs a file's dynamic initializers. A store of a constant into a global
// becomes part of the global's static data; when no instruction is left, the function is not needed any more.
struct tagMOD;
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagBV;
struct tagCALLGRAPHNODE;
class rwlock {
public:
    void Release() throw();
    void AcquireExclusive() throw();
};
extern rwlock *global_symtab_lock;
// The constructor has its own body (0x100f5260), so that the link leaves out the two arguments nobody reads and sees that it
// keeps no address of the guard: the two guards below then share one stack slot, as in the original.
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    __declspec(noinline) AutoWriteLock(rwlock *lock, char *file, int line) throw() : lock(lock), held(true) { lock->AcquireExclusive(); }
    __forceinline ~AutoWriteLock() { if (held) lock->Release(); }
};

struct TupleType {
    unsigned bits;
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;                // 1: an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int line;
    tagSYM *sym;
    union {
        tagBLOCK *start;                // of the tuple that starts a block
        __int64 value;                  // of an integer constant
    };
    Tuple *src;
    Tuple *dst;
    int field_38[4];
    unsigned short intrinNum;

    static void __fastcall RemoveDst(Tuple *t, Tuple *dst) throw();
};
struct tagSYMLINK {
    int field_0;
    tagSYMBOL *global;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9[3];
    union { tagSYMLINK *owner; tagSYM *self; };
    int field_10;
    int field_14;
    Tuple *def;
    int field_1c[3];
    int offset;                         // 0x28
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4[6];
    Tuple *first;                       // 0x1c
    Tuple *last;                        // 0x20
    char field_24[0x9c - 0x24];
    tagBV *dominators;                  // 0x9c
    char field_a0[0xb8 - 0xa0];
    unsigned long number;               // 0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *entry;
    int field_4;
    tagFLOWGRAPH *graph;
};

enum INIT_TYPE { INIT_ADDRESS, INIT_DATA, INIT_SYMBOLIC, INIT_ZEROS = 8 };
#pragma pack(push, 1)
struct initil {
    INIT_TYPE type;
    initil *next;
    int kind;                           // of INIT_ZEROS: the number of bytes
    union {
        int offset;                     // 0x0c: in the symbol
        struct { unsigned short size; __int64 value; };
        struct { int field_c; union { unsigned long key; signed char width; }; };
    };
    int field_16;
    int count;                          // 0x1a
};
struct tagSYMDATA {
    char field_0[0x4c];
    unsigned char storage;              // 0x4c
    unsigned char hasInitializer : 1;   // 0x4d
    unsigned char : 7;
    char field_4e[4];
    unsigned char : 7;                  // 0x52
    unsigned char field_52_7 : 1;
    char field_53[0x5e - 0x53];
    tagSYMDATA *initialized;            // 0x5e
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                     // 0x08
    tagSYMDATA *data;                   // 0x0c
    char field_10[0x10];
    unsigned flags;                     // 0x20
    int field_24;
    unsigned long key;                  // 0x28
    char field_2c[8];
    unsigned char kind;                 // 0x34
    char field_35;
    unsigned char emitted : 1;          // 0x36
    unsigned char field_36_1 : 1;
    unsigned char : 3;
    unsigned char field_36_5 : 1;
    unsigned char : 2;
    initil *init;                       // 0x37
    unsigned : 5;                       // 0x3b
    unsigned storage : 4;
    unsigned : 11;
    unsigned field_3d_4 : 1;
    unsigned : 11;
    unsigned char : 1;                  // 0x3f
    unsigned char segment : 3;
    unsigned char : 4;
    char field_40[0x58 - 0x40];
    tagCALLGRAPHNODE *node;             // 0x58
    unsigned codeFlags;                 // 0x5c
    char field_60[0x8d - 0x60];
    unsigned char field_8d;             // 0x8d
    char field_8e[4];
    tagSYMBOL *partner;                 // 0x92
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};

struct ThreadState {
    char field_0[0x3b0];
    tagSYMLIST *freeSymLists;           // 0x3b0
    char field_3b4[0x848 - 0x3b4];
    tagMOD *module;                     // 0x848
    char field_84c[0xf5e8 - 0x84c];
    Tuple *firstCall;                   // 0xf5e8
    tagSYM *callSym;                    // 0xf5ec
    char field_f5f0[0x123ec - 0xf5f0];
    int field_123ec;                    // 0x123ec
};
// The thread's block, defined here so that this file's own link gives the state its real place, 8 bytes in.
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_0;

template<class T, class V> class AccessControlled {
    public: T value;
public:
    __forceinline operator T() const { return value; }
};
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e8164;          // the initializer functions seen
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// Nothing here throws: the original has no unwinding record.
template<class T> T *MscListNew(int pool, T **freeList) throw();
unsigned char FbvTestBit(tagBV *bv, unsigned long bit) throw();
int ItfMovableInRange(Tuple *first, Tuple *last, Tuple *t) throw();
Tuple *ItfUseOrDefInRange(Tuple *first, Tuple *last, Tuple *leaf) throw();
Tuple *SduRemoveNoEffect(Tuple *t, int flag) throw();
initil *new_init(INIT_TYPE type) throw();
initil **MscDoInitIl(initil **link, tagSYM *unused, Tuple *value, int size, int count) throw();
initil *put_init(initil *init, tagSYMBOL *sym) throw();
void free_init(initil *init) throw();
void SsrSegmap(tagSYMBOL *sym, int flag) throw();
int SsrFree(tagSYMBOL *sym) throw();
void SsrRemoveFromDynamicInit(tagSYMBOL *sym) throw();
int to_be_emitted(tagSYMBOL *sym, int flag) throw();
void consider_initializer(tagSYMBOL *sym, tagMOD *module) throw();
void CgRemoveFromOrderList(tagCALLGRAPHNODE *node) throw();
class SymbolEmission {
public:
    static tagSYMBOL *__fastcall FindInitializerSymbol(tagSYMBOL *sym, int remove) throw();
};

enum { KIND_SYM = 2, KIND_ADDR = 3, KIND_FUNC = 4, KIND_INT = 7, KIND_REAL = 8, KIND_CALL = 0x12, KIND_BLOCK = 0x19 };

// The mask in a local, returned by value, keeps the full-width `and eax, 0x18` of the original (docs/codegen.md). The kind in a
// local is read before the 1 is loaded.
static __forceinline int IsAddress(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    int mask = (1 << kind) & 0x18;
    return mask;
}
static __forceinline unsigned short IntrinNum(Tuple *t) { unsigned short number = t->intrinNum; __assume(t != 0); return number; }
// References that are never null: the original compares the first call and its symbol with a zero kept in a register.
static __forceinline Tuple *&Next(Tuple *t) { Tuple *&next = t->next; __assume(&next != 0); return next; }
static __forceinline Tuple *&FirstCall()
{
    Tuple *&call = tls_0.state.firstCall;
    __assume(&call != 0);
    return call;
}
static __forceinline tagSYM *&CallSym()
{
    tagSYM *&sym = tls_0.state.callSym;
    __assume(&sym != 0);
    return sym;
}
static __forceinline unsigned char Bit36_1(tagSYMBOL *sym) { unsigned char bit = sym->field_36_1; return bit; }
static __forceinline unsigned Bit3d_4(tagSYMBOL *sym) { unsigned bit = sym->field_3d_4; __assume(sym != 0); return bit; }
static __forceinline int Segment(tagSYMBOL *sym) { int segment = sym->segment; return segment; }
static __forceinline int Kind(tagSYMBOL *sym) { int kind = sym->kind; __assume(sym != 0); return kind; }
// Both ends of the range are passed in: the original reads the first call once and copies it.
static __forceinline int MovableOver(Tuple *first, Tuple *last, Tuple *t) { return ItfMovableInRange(first, last, t); }
static __forceinline Tuple *UsedBy(Tuple *first, Tuple *last, Tuple *leaf) { return ItfUseOrDefInRange(first, last, leaf); }

// The original reads the type again for each test.
static __forceinline int Type(initil *record) { int type = record->type; __assume(record != 0); return type; }

static __forceinline void Push(tagSYMLIST *entry, tagSYMBOL *sym, tagSYMLIST *&head)
{
    entry->sym = sym;
    entry->next = head;
    head = entry;
}

// Fills a gap with zero bytes and steps to the place behind them.
#define ADD_ZEROS(link, number) \
    { \
        *link = new_init(INIT_DATA); \
        (*link)->count = number; \
        (*link)->size = 1; \
        (*link)->kind = 2; \
        (*link)->value = 0; \
        link = &(*link)->next; \
    }

// @ 0x100f3900 forced 0,1,2,8,9,4,5,6,10,11,12,13,14,7,3,15,16,20,22,28,29,30,59,33,44,34,35,49,45,51,54,56,57,62,65,66,67,68,69,88,89,90,91,150,151,152,153,154,156,157,158,24,25,26,27,41,42,31,32,58~,43~,48~,92,94,96,99,100,101,102,103,105,76,77,78,80,81,82,83,84,85,86,87,74,75,52,23,55,106,107,108,109,114,115,116,117,125,126,127,129,149,63,64,73,110,113,97,98,104,128,118,119,124,130,134,135,136,137,140,142,143,148,21,36,37,38,53,120,111,112,131,132,133,70/39,40,46,47,60,61,50,79,71,72,121,122,123,138,139,141,144,145,146,147,93,95,155,17,18,19; frame align on; conv ?MscDoInitIl@@YIPAPAUinitil@@PAPAU1@PAUtagSYM@@PAVTuple@@HH@Z dead=1; speed off; counts entry=1000 fill; reg t1578 edx; reg t1575 edi; reg t1503 ecx; reg _sym$1#7 edx; reg t1485 ecx; prio _global$1 78; prio _record$1#2 84; prio _t$1 97; prio _unneeded$1 119; corder @7 < @5 < @6; corder @17 < @30 < @16
int MscGlobalCtorOpt(tagFUNC *func)
{
    tagSYMBOL *entry = func->entry;
    int left = 0;
    tagSYMLIST *seen = MscListNew<tagSYMLIST>(5, &tls_0.state.freeSymLists);
    Push(seen, entry, g_103e8164.value);
    int unneeded = 0;                   // behind the push: decides its register

    Tuple *block;
    Tuple *last = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != last; t = next) {
        next = t->next;
        if (t->kind == KIND_BLOCK) {
            block = t;
            continue;
        }
        if (!(t->flags & 1))
            continue;
        left++;
        if (!(t->opcode == 0x510 || t->opcode == 0x525 || (t->kind == KIND_CALL && IntrinNum(t) == 0xad)))
            continue;

        Tuple *dst, *value, *from;
        int size, count;
        if (t->kind == KIND_CALL && IntrinNum(t) == 0xad) {     // memset
            Tuple *arg = t->src;
            dst = arg->sym->def->src;
            if (dst->kind != KIND_ADDR)
                continue;
            value = Next(arg)->sym->def->src;
            Tuple *def = Next(Next(arg))->sym->def;
            Tuple *length = def->src;
            from = def->prev;
            if (length->kind != KIND_INT)
                continue;
            size = 1;
            __int64 bytes = length->value;
            count = (int)bytes;
        } else {
            dst = t->dst;
            value = t->src;
            size = dst->type.Size();
            count = 1;
            if (dst->kind != KIND_SYM)
                continue;
            if (tls_0.state.field_123ec && value->kind == KIND_FUNC)
                continue;
            from = t->prev;
        }
        if (value->kind != KIND_INT && value->kind != KIND_REAL && !IsAddress(value) && value->kind != KIND_SYM)
            continue;
        if (IsAddress(value) && size != 8)
            continue;
        tagSYM *sym = dst->sym;
        if (sym->kind != 8 && sym->kind != 7)
            continue;
        tagSYMBOL *global = sym->owner->global;
        if ((global->flags & 0x200) && (global->data->storage == 3 || global->data->field_52_7))
            continue;
        if (global->flags & 0x20000000)
            continue;
        if ((global->flags & 0x800) && !(global->flags & 0x480))
            continue;
        if (Bit36_1(global))
            continue;
        tagSYMBOL *source;
        if (value->kind == KIND_ADDR) {
            if (value->sym->kind != 7 && value->sym->kind != 8)
                continue;
        } else if (value->kind == KIND_SYM) {
            tagSYM *read = value->sym;
            source = read->owner->global;
            if (read->self != read)
                continue;
            if (read->kind != 7 && read->kind != 8)
                continue;
            if (source->storage == 2 || source->storage == 3)
                continue;
            if (Segment(source) != 4 && !(source->flags & 0x4000) && (source->flags & 0x2000))
                continue;
            if (Segment(source) != 4 && FirstCall() && UsedBy(FirstCall(), FirstCall(), value))
                continue;
        }
        tagBLOCK *start = block->start;
        tagFLOWGRAPH *graph = func->graph;
        if (!FbvTestBit(graph->last->dominators, start->number))
            continue;
        if (FirstCall() && (!CallSym() || sym->owner != CallSym()->owner) &&
            !MovableOver(FirstCall(), FirstCall(), t))
            continue;
        if (!ItfMovableInRange(graph->first->first, from, t))
            continue;

        {
            AutoWriteLock guard(global_symtab_lock, 0, 0);
            if (!(global->flags & 0x480)) {
                if (!(value->kind == KIND_INT && value->value == 0) &&
                    !(value->kind == KIND_SYM && !(source->flags & 0x480))) {
                    initil *init = new_init(INIT_ADDRESS);
                    init->key = global->key;
                    init->offset = sym->offset;
                    initil **link = &init->next;
                    global->flags |= 0x80;
                    MscDoInitIl(link, 0, value, size, count);
                    tls_0.state.module = global->module;
                    put_init(init, global);
                    tls_0.state.module = entry->module;
                    if (!(global->flags & 0x200) || global->data->field_52_7) {
                        if ((global->flags & 0x20) && Ltcg)
                            SsrFree((tagSYMBOL *)global->data);
                        global->data = 0;
                        global->segment = 2;
                        SsrSegmap(global, 0);
                    }
                    if (Kind(global) == 1 && (global->flags & 0x4000))
                        SsrRemoveFromDynamicInit(global);
                    to_be_emitted(global, global->field_36_5);
                    if (global->flags & 0x20) {
                        SymbolEmission::FindInitializerSymbol(entry, 0)->data->initialized = global->data;
                        global->data->hasInitializer = 1;
                    }
                }
            } else {
                initil *head = global->init;
                initil **before = 0;
                int start = head->offset;
                int end = start;
                initil **link = &head->next;
                for (initil *record = *link; record && end <= sym->offset; record = *link) {
                    int length;
                    switch (record->type) {
                    case INIT_DATA:
                        length = record->size * record->count;
                        break;
                    case INIT_SYMBOLIC:
                        length = record->width;
                        break;
                    case INIT_ZEROS:
                        length = record->kind;
                        break;
                    default:
                        length = record->width;
                        break;
                    }
                    end += length;
                    before = link;
                    link = &record->next;
                }
                if (link == &head->next) {                  // before all of the data
                    int gap = start - count * size - sym->offset;
                    if (gap < 0)
                        continue;
                    initil *rest = *link;           // read through `link`, passed as &head->next: the original uses both
                    initil **tail = MscDoInitIl(&head->next, 0, value, size, count);
                    if (gap)
                        ADD_ZEROS(tail, gap)
                    *tail = rest;
                    head->offset = sym->offset;
                } else if (end <= sym->offset) {            // behind it
                    int gap = sym->offset - end;
                    if (gap < 0)
                        continue;
                    initil *rest = *link;
                    if (gap > 0)
                        ADD_ZEROS(link, gap)
                    *MscDoInitIl(link, 0, value, size, count) = rest;
                } else {                                    // inside a record
                    initil *record = *before;
                    int length;
                    if (record->type != INIT_DATA && record->type != INIT_ZEROS) {
                        if (IsAddress(value))
                            continue;
                        continue;
                    }
                    if (Type(record) == INIT_DATA)
                        length = record->size * record->count;
                    else
                        length = record->kind;
                    int stored = count * size;
                    if (end < sym->offset + stored)
                        continue;
                    end -= length;
                    if (record->type == INIT_DATA && (int)record->value != 0 && length != value->type.Size())
                        continue;
                    int gap = sym->offset - end;
                    if (gap > 0)
                        ADD_ZEROS(before, gap)
                    initil **tail = MscDoInitIl(before, 0, value, size, count);
                    length -= stored;
                    int behind = length - sym->offset + end;
                    if (behind > 0) {
                        if (record->type == INIT_DATA) {
                            record->count = behind;
                            record->size = 1;
                        } else {
                            record->kind = behind;
                        }
                        *tail = record;
                    } else {
                        *tail = record->next;
                        record->next = 0;
                        free_init(record);
                    }
                }
                consider_initializer(global, global->module);
            }
        }
        left -= t->opcode == 0x510 ? 1 : t->opcode == 0x525 ? 1 : 4;
        if (t->dst)
            Tuple::RemoveDst(t, t->dst);
        SduRemoveNoEffect(t, 1);
    }
    if (left == 0) {
        AutoWriteLock guard(global_symtab_lock, 0, 0);
        SymbolEmission::FindInitializerSymbol(entry, 1);
        entry->field_8d &= ~8;
        if (entry->node)
            CgRemoveFromOrderList(entry->node);
        tagSYMBOL *partner = entry->partner;
        if (partner && !Bit3d_4(entry)) {
            partner->emitted = 0;
            partner->codeFlags &= ~0x20;
            if (partner->node)
                CgRemoveFromOrderList(partner->node);
        }
        unneeded = 1;
    }
    return unneeded;
}

// Stands in for the other callers, which pass other locks.
__declspec(noinline) void LockOther(rwlock *other)
{
    AutoWriteLock lock(other, 0, 0);
}
