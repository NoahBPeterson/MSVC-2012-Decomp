// NumOPDTORACTION (ehexcept.obj): gives the states a destructor action unwinds their numbers, or only counts
// their uses.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void Remove(Tuple *, int);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static void InsertAfter(Tuple *, Tuple *);
};
struct _eh_info {
    int field_0;
    _eh_info *next_all;
    _eh_info *next;
    _eh_info *canonical;
    unsigned kind : 8;
    unsigned field_10_8 : 1;
    unsigned cleaned : 1;
    unsigned dead : 1;
    unsigned field_10_11 : 21;
    int state;
    int outer;
    Tuple *tuples;
    int field_20[3];
    int uses;
    int field_30;
    struct tagFUNC *func;
};
struct _eh_list {
    _eh_list *next;
    _eh_list *prev;
    _eh_list *tail;
    _eh_info *info;
};
struct EHUSE {
    EHUSE *next;
    Tuple *tuple;
};
struct EHPOP {
    int count;
    _eh_list *list;
    unsigned how : 3;
    unsigned field_8_3 : 4;
    unsigned keep : 1;
    unsigned field_8_8 : 24;
    int field_c;
    union { EHUSE *uses; _eh_info *info; };
};
struct EHPUSH {
    struct tagBLOCK *block;
    _eh_info *info;
    char field_8[0x14];
};
static __forceinline EHPOP *Pop(Tuple *t) { return (EHPOP *)t->field_3c; }
static __forceinline EHPUSH *Push(Tuple *t) { return (EHPUSH *)t->field_3c; }
struct TLSSTATE {
    char field_0[0xdb38];
    _eh_info *current;
};
extern __declspec(thread) TLSSTATE tls_8;

extern __declspec(thread) _eh_info *tls_db40;   // TLSSTATE::current
extern TupleType g_103fa54c;
extern const unsigned short g_1003d878[];                 // the name of the source file

char *getmem(unsigned, unsigned);
__declspec(noreturn) void assert(const unsigned short *, int);
_eh_list *analyze_dtorlist(_eh_list *, int);
int EhSyncCheckDead(Tuple *, _eh_info *);
void EhSyncCleanDtor(Tuple *, _eh_info *, _eh_list *);
_eh_info *ehstate_pop();
void ehstate_push(_eh_info *);
_eh_list *ehlist_add(_eh_list *, _eh_info *);
_eh_info *new_copy_ehinfo(_eh_info *);
Tuple *EhgUpdateEhState(int, int, _eh_info *, Tuple *);
template <class T> T *MscRevList(T *);

static __forceinline _eh_info *CurrentState()
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    return state->current;
}

// What ehstate_pop does, at the one call that is inlined.
static __forceinline void PopState()
{
    tls_db40 = tls_db40->next;
}

// Takes the next tuple of the list out, and returns the one before it.
static __forceinline Tuple *RemoveUse(EHUSE *&uses)
{
    Tuple *before = uses->tuple->prev;
    Tuple::Remove(uses->tuple, 0);
    uses = uses->next;
    return before;
}

static __forceinline void PushCopy(EHUSE *uses, _eh_info *original)
{
    _eh_info *copy = new_copy_ehinfo(original);
    Tuple *push = Tuple::MakeExcept(0x579, g_103fa54c);
    push->field_3c = (int)getmem(0, 0x1c);
    Push(push)->info = copy;
    Tuple::InsertAfter(uses->tuple->prev, push);
    ehstate_push(copy);
}

// @ 0x100983e0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,23,24,25,41,37,38,39,40,22,43,44,45,56,53,55,54,46,47,48,49,42,27,28,29,30,31,32,33,34,35,36,50,57,58,59,51,26,52,60,61/62,63,64,65,66,67,68,69,70; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; counts entry=1000 L16#1=1/0 L29#1=1/0 L68#1=1/0 L77#1=1/0 L90#1=0/1 L8#1=9/1 L25#1=1/9 L31#1=9/1 L36#1=9/1 L37#1=9/1 L88#1=9/1 L89#1=1/9 L99#1=9/1 L107#1=9/1 L109#1=9/1 L54#1=9/1 L115#1=8/2 L119#1=9/1 L48#1=9/1 L52#1=9/1 L62#1=1/9 fill; speed off; reg _info$1 edi; prio _info$1 first; reg _before$1 esi; prio _before$1#1 2; prio _before$1#2 3; prio _before$1#3 4; reg _uses$1#2 ecx; reg _list$1 esi; reg _left$1 ecx; reg _end$1 ebx; prio _end$1 5; prio _list$1 6; prio _uses$2 last; reg _state$1 eax
int NumOPDTORACTION(Tuple *t, int numbering, int sync)
{
    unsigned kind = Pop(t)->how;
    int alive = 0;
    int dead = 0;
    EHUSE *uses = Pop(t)->uses;
    _eh_list *list = analyze_dtorlist(Pop(t)->list, Pop(t)->count);
    Tuple *end;
    if (numbering) {
        for (end = t; end; end = end->next) {
            if (end->opcode == 0x57c && Pop(end)->count == (int)t)
                break;
        }
        Tuple::Remove(t, 0);
    } else
        Pop(t)->list = list;
    if (!list) {
        if (numbering)
            Push(end)->info = tls_db40;
        return -1;
    }

    int onTop = 1;
    _eh_info *info;
    for (;;) {
        if (onTop)
            info = CurrentState();
        else
            info = info->next;
        if (!info)
            assert(g_1003d878, 0x103b);
        if (info->kind == 6) {
            onTop = 0;
            continue;
        }
        _eh_info *canonical = info->canonical ? info->canonical : info;
        if (list->info != canonical) {
            if (kind == info->kind) {
                onTop = 0;
                continue;
            }

            // The states above the first one of the list go, and come back as copies.
            _eh_info *first = ehstate_pop();
            _eh_list *popped = 0;
            int from = first->state;
            do {
                info = ehstate_pop();
                if (numbering)
                    info->uses--;
                else {
                    info->field_30--;
                    if (sync)
                        EhSyncCleanDtor(t, info, list);
                    else if (EhSyncCheckDead(t, info))
                        alive |= 1;
                    else
                        dead |= 1;
                }
                list = list->next;
                popped = ehlist_add(popped, info);
            } while (list);
            if (!numbering) {
                ehstate_push(first);
                break;
            }
            PushCopy(uses, first);
            int count = 0;
            for (popped = MscRevList(popped); popped->next; popped = popped->next) {
                PushCopy(uses, popped->info);
                count++;
            }
            info = tls_db40;
            Tuple *before = RemoveUse(uses);
            Tuple *update = EhgUpdateEhState(info->state, from, info, before);
            Pop(update)->count = 1;
            Pop(update)->info = info;
            for (; count; count--) {
                info = ehstate_pop();
                Tuple *before = RemoveUse(uses);
                Tuple *update = EhgUpdateEhState(info->outer, info->state, info, before);
                Pop(update)->count = 1;
                Pop(update)->info = info->next;
            }
            Push(end)->info = tls_db40;
            return -1;
        }

        int left = numbering ? info->uses : info->field_30;
        if (--left == 0) {
            if (onTop)
                PopState();
            else {
                while (ehstate_pop() != info)
                    ;
                onTop = 1;
            }
        } else
            onTop = 0;
        if (numbering) {
            info->uses = left;
            Tuple *before = RemoveUse(uses);
            Tuple *update = EhgUpdateEhState(info->outer, info->state, info, before);
            Pop(update)->count = 1;
            Pop(update)->info = info->next;
        } else {
            info->field_30 = left;
            if (sync)
                EhSyncCleanDtor(t, info, list);
            else if (EhSyncCheckDead(t, info))
                alive |= 1;
            else
                dead |= 1;
        }
        list = list->next;
        if (!list)
            break;
    }

    if (numbering) {
        Push(end)->info = tls_db40;
        return -1;
    }
    return dead * 2 | alive;
}
