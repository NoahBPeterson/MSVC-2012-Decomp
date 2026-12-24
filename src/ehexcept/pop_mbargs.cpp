// build: ltcg
// pop_mbargs (ehexcept.obj): pop the exception states a multi-block pop tuple names,
// collecting the ones that stay live, and update the tuple's own state.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;              // 0x0e
    unsigned char condition;            // 0x0f
    TupleType type;                     // 0x10
    char field_14[0x1c];
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38;                       // 0x38
    int field_3c;                       // 0x3c

    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static void Remove(Tuple *t, int how);
};

struct _eh_info;
struct _eh_list;

// An exception state, as this function sees it.
struct _eh_info {
    char field_0[0x10];
    union {
        unsigned char kind;             // 0x10
        unsigned flags;                 // 0x10
    };
    int state;                          // 0x14
    int previousState;                  // 0x18
    char field_1c[0x10];
    unsigned references;                // 0x2c
};

// One entry of the list of states kept alive by ehlist_add.
struct _eh_list {
    _eh_list *next;                     // 0x00
    _eh_list *prev;                     // 0x04
    _eh_list *tail;                     // 0x08
    _eh_info *info;                     // 0x0c
};

// The EH bookkeeping a tuple points at from Tuple::field_3c.
struct ExceptData {
    int count;                          // 0x00
    union {
        _eh_list *list;                 // 0x04
        _eh_info *info;                 // 0x04
    };
    int state;                          // 0x08
};

// The same bookkeeping on a state-update tuple.
struct StateUpdate {
    int field_0;                        // 0x00
    _eh_info *info;                     // 0x04
    int state;                          // 0x08
    int previous;                       // 0x0c
};

// The state a push tuple carries.
struct OPPUSHSTATE {
    int field_0;                        // 0x00
    _eh_info *info;                     // 0x04
    char field_8[0x14];
};

struct EhFunc {
    char field_0[0xe4];
    unsigned field_e4;                  // 0xe4
};

struct ThreadState {
    char field_f0[0xdb40 - 0xf0];
    _eh_info *currentState;             // 0xdb40
    char field_db44[0xdccc - 0xdb44];
    EhFunc *func;                       // 0xdccc
    char field_dcd0[0xdcf4 - 0xdcd0];
    int field_dcf4;                     // 0xdcf4
};
extern __declspec(thread) ThreadState tls_f0;
extern TupleType g_103fa54c;
extern TupleType g_103fa550;

char *getmem(unsigned, unsigned);
_eh_info *ehstate_pop();
void ehstate_push(_eh_info *);
_eh_list *ehlist_add(_eh_list *, _eh_info *);
_eh_info *new_copy_ehinfo(_eh_info *);
void EhSyncCleanDtor(Tuple *, _eh_info *, _eh_list *);
Tuple *EhgUpdateEhState(int, int, _eh_info *, Tuple *);

static __forceinline ExceptData *exceptData(Tuple *t)
{
    return (ExceptData *)t->field_3c;
}

// The callee leaves edx alone, which pop_mbargs relies on.
__declspec(noinline) int EhSyncCheckDead(Tuple *t, _eh_info *info)
{
    if (t->opcode == 0x57a && info->references < 2 && (info->flags & 0x800))
        info->flags &= ~0x400;
    return (info->flags >> 10) & 1;
}

// @ 0x10192db0 forced 0,1,3,7,9,11,13,14,28,32,4,5,12,15,19,20,26,27,8,10,2,29,30,31,16,17,18,21,22,23,24,25/6; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg count esi; reg t463 edx; reg t444 edx; order 0 21 < 17
int pop_mbargs(Tuple *t, int a2, int a3)
{
    int dead = 0;
    int live = 0;
    int count = exceptData(t)->count;
    int savedState = tls_f0.currentState->state;
    _eh_list *list = 0;
    _eh_info *info;

    for (;;) {
        info = ehstate_pop();
        if (info->kind == 3) {
            list = ehlist_add(list, info);
            continue;
        }
        if (a2) {
            if (tls_f0.field_dcf4 && !(tls_f0.func->field_e4 & 0x20)) {
                Tuple *x = Tuple::MakeExcept(0x57a, g_103fa54c);
                Tuple::InsertBefore(t, x);
                OPPUSHSTATE *push = (OPPUSHSTATE *)getmem(0, 0x1c);
                x->field_3c = (int)push;
                push->info = info;
            }
        } else if (a3) {
            EhSyncCleanDtor(t, info, exceptData(t)->list);
        } else if (EhSyncCheckDead(t, info)) {
            live |= 1;
        } else {
            dead |= 1;
        }
        if (--count <= 0)
            break;
    }
    if (a2) {
        int state;
        if (list) {
            _eh_list *p = list->tail;
            _eh_info *copy;
            Tuple *at = t;
            do {
                copy = new_copy_ehinfo(p->info);
                Tuple *x = Tuple::MakeExcept(0x579, g_103fa54c);
                OPPUSHSTATE *push = (OPPUSHSTATE *)getmem(0, 0x1c);
                x->field_3c = (int)push;
                push->info = copy;
                Tuple::InsertBefore(at, x);
                at = x;
                ehstate_push(copy);
                p = p->prev;
            } while (p);
            state = copy->state;
        } else {
            state = info->previousState;
        }
        Tuple *u = EhgUpdateEhState(state, savedState, info, t);
        if (t->dst) {
            exceptData(t)->info = ((StateUpdate *)u->field_3c)->info;
            exceptData(t)->state = ((StateUpdate *)u->field_3c)->state;
            if (u->type.bits != g_103fa550.bits) {
                Tuple::ChangeLeafType(t->dst, u->type);
                t->type = u->type;
            }
            Tuple *src = u->src;
            if (src) {
                Tuple::UnlinkSrc(u, src);
                Tuple::AppendSrc(t, src);
            }
            Tuple::Remove(u, 0);
        } else {
            Tuple::Remove(t, 0);
        }
    } else if (list) {
        for (_eh_list *p = list->tail; p; p = p->prev)
            ehstate_push(p->info);
    }
    return (dead << 1) | live;
}
