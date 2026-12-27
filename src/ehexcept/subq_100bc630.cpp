// canon_OPDTORACTION (ehexcept.obj): turns one "destroy" tuple into what it stands for. It walks the stack of exception
// states, copies the destructor calls of each state behind the tuple, tests the flag of the states that have one, and
// puts a pair of markers around each group of states that can be destroyed together.
// build: ltcg /Zc:wchar_t-
// (ltcg: the original knows which registers InsertListAfter and SetLinenumbers leave alone.)

class Tuple;
struct tagSYM;
struct tagSYMBOL;

struct _eh_info {
    int field_0;
    _eh_info *next_all;
    _eh_info *next;                 // +8: the state below it on the stack
    _eh_info *canonical;
    unsigned kind : 8;              // +0x10
    unsigned hasFlag : 1;           // destroyed only when a bit of its flag variable is set
    unsigned cleaned : 1;
    unsigned field_10_10 : 22;
    int outer;
    int state;
    Tuple *tuples;                  // +0x1c: the destructor calls
    int field_20;
    unsigned long flag;             // +0x24
    tagSYM *flagSymbol;             // +0x28
    int uses;                       // +0x2c
};
struct _eh_list;
struct StateNode {                  // the "new state" tuples of a group
    StateNode *next;
    Tuple *tuple;
};
struct EHAUX {
    union { int count; Tuple *start; };             // of an end marker: the tuple that starts the group
    union { _eh_info *info; EHAUX *field_4; Tuple *nextGroup; _eh_list *states; };
    unsigned how : 3;                               // +8
    unsigned field_8_3 : 2;
    unsigned pops : 1;
    unsigned field_8_6 : 26;
    int field_c;
    StateNode *nodes;                               // +0x10
    int field_14;
    unsigned char field_18;
};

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
    unsigned long opcode;           // +8
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // +0x10
    int field_14;
    Tuple *prev;                    // +0x18
    int field_1c;
    unsigned short line;            // +0x20
    unsigned short field_22;
    int field_24;
    Tuple *funclet;                 // +0x28
    int field_2c;
    Tuple *src;
    Tuple *dst;                     // +0x34
    int field_38;
    EHAUX *aux;                     // +0x3c
    int field_40;

    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static void InsertListAfter(Tuple *, Tuple *);
    static __declspec(noinline) void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Unlink(Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakePragma(unsigned long);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *CopyUniqueList(Tuple *, Tuple **);
    static __declspec(noinline) void SetLinenumbers(Tuple *, Tuple *);
    static Tuple *GetListTail(Tuple *);
    static Tuple *GetListHead(Tuple *);
};

// The back end's state per thread. It is defined here: only then has the linked build the original's offsets.
struct ThreadState {
    char field_0[0xdb40];
    _eh_info *states;                       // the top of the stack of states
    char field_db44[0xdca0 - 0xdb44];
    TupleType noType;                       // of a tuple without a value
    char field_dca4[0xdcbc - 0xdca4];
    unsigned short line;                    // the line being compiled
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103fa54c;                        // the type of an int

_eh_info *ehstate_pop();
void ehstate_push(_eh_info *);
_eh_list *ehlist_add(_eh_list *, _eh_info *);
char *getmem(unsigned, unsigned);
tagSYMBOL *newlabel();
__declspec(noreturn) void assert(const unsigned short *, int);

// Two callees with their bodies, for the registers they leave alone.
void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}
void Tuple::SetLinenumbers(Tuple *first, Tuple *end)
{
    for (Tuple *t = first; t != end; t = t->next)
        t->line = tls_0.line;
}

// Other callers pass a last tuple. Without one in this file c2 would find that both take 0 only and drop the argument.
void SpliceForOthers(Tuple *where, Tuple *first, Tuple *last)
{
    Tuple::SetLinenumbers(first, last);
    Tuple::InsertListAfter(where, first, last);
}

// Read again at each use in the original.
static __forceinline _eh_info *TopState() { return *(_eh_info *volatile *)&tls_0.states; }
static __forceinline int CurrentLine()
{
    int line = *(volatile unsigned short *)&tls_0.line;
    __assume(line >= 0);
    return line;
}

static __forceinline Tuple *HeadOf(Tuple *list)
{
    Tuple *head;
    do {
        head = list;
        list = list->prev;
    } while (list);
    return head;
}
// Tells every group marker of a chain which states are left after it.
static __forceinline void SetStates(Tuple *group, _eh_list *states)
{
    while (group) {
        EHAUX *aux = group->aux;
        group = aux->nextGroup;
        aux->states = states;
    }
}

// The counts in the marker are not the measured ones as they stand: they began as the original's own branch counts while it
// compiled C++ with destructors, made to add up at every block. Branches that never ran there have 0 or a guess.
// @ 0x100bc630 forced 0,1,2,3,4,5,6,34,35,36,37,38,39,7,84,85,87,88,89,90,91,92,59,12,13,14,15,16,41,42,43,18,19,20,21,22,23,24,25,26,86,29,30,31,32,33,46,47,48,49,50,51,52,17,40,73,74,54,55,56,57,58,27,28,44,82,53,8,9,10,11,45,75,68,69,63,64,65,66,60,61,62,67,71/76,77,78,79,80,81,83,93,94,70,72; speed off; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; copyprop L119#3 off; copyprop L121#1 off; prio _node$1 47; reg s1427#2 edx; reg s1413#2 edx; reg _states$1#2 esi; reg _states$1#3 esi; reg _states$1#4 esi; reg _lastNode$1#1 ecx; counts entry=10000000 fill L16#1=10000000/0 L19#1=1018826/8981174 L23#1=8691240/2113503 L77#1=8482837/208403 L101#1=8440506/42331 L123#1=8691240/0 L154#1=0/8691240 L167#1=804743/10000000 L171#1=9999916/84 L173#1=10000000/0 L177#1=9878229/121771 L198#2=3708179/67411 L169#1=182896/621847 @21=10804743 @22=0 L77#2=187563/20840 L108#1=202026/27868 L110#1=1448/228446 L114#1=227515/2379 L179#1=82370/39401 L79#1=20840/0 L35#1=1685669/421417 @103=1685669 @104=421417 L66#1=2107086/0 L37#2=400346/0 L42#1=400346/21071 L32#1=906/0; order 5 4 < 3; corder _first$1 < _mark$1 < _pops$1 < _flags$1 < _leave$1 < _t$1 < _result$1 < _lastNode < tv1180
Tuple *canon_OPDTORACTION(Tuple *t)
{
    int left = t->aux->count;
    unsigned flags = *(unsigned *)((char *)t->aux + 8);
    unsigned kind = flags & 7;
    int pops = flags & 0x20;
    Tuple *first = 0;               // of the group being collected
    _eh_info *catchState = 0;
    Tuple *tail = 0;
    int groupCount = 0;
    _eh_list *states = 0;
    Tuple *groups = 0;
    StateNode *nodes = 0;
    StateNode *lastNode;
    Tuple *leave = 0;

    if (!tls_0.states)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ehexcept.c", 0x5d0);
    Tuple *result = t->next;
    _eh_info *info = pops ? ehstate_pop() : TopState();
    for (;;) {
        if (!info)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ehexcept.c", 0x5d8);
        if (info->kind != kind) {
            switch (info->kind) {
            case 1:
                catchState = info;
                left++;
                break;
            case 6:
                left++;
                if (info->tuples->field_40 == 0 || (info->tuples->funclet->aux->field_18 & 1)
                    || (tail && tail->opcode == 0x548))
                    break;
            default:
                if (groupCount) {
                    Tuple *start = Tuple::MakeExcept(0x57b, g_103fa54c);
                    if (first && first->prev) {
                        Tuple::InsertBefore(first, start);
                    } else {
                        start->next = first;
                        first->prev = start;
                        if (!tail)
                            tail = start;
                    }
                    start->aux = (EHAUX *)getmem(0, sizeof(EHAUX));
                    start->aux->nextGroup = groups;
                    groups = start;
                    *(unsigned *)((char *)start->aux + 8) = flags;
                    start->aux->count = groupCount;
                    groupCount = 0;
                    start->aux->nodes = nodes;
                    nodes = 0;
                    first = 0;
                    Tuple *end = Tuple::MakeExcept(0x57c, g_103fa54c);
                    Tuple::InsertListAfter(tail, end, 0);
                    tail = end;
                    end->aux = (EHAUX *)getmem(0, sizeof(EHAUX));
                    end->aux->start = start;
                }
                while (groups) {
                    EHAUX *aux = groups->aux;
                    groups = aux->nextGroup;
                    aux->states = states;
                }
                states = 0;
                if (info->kind == 6) {
                    Tuple::Insert insert = tail ? (Tuple::Insert)Tuple::InsertListAfter : 0;
                    tail = Tuple::MakeBranch(0x54f, 0, Tuple::MakeTmpReg(g_103fa54c), 0, 0, insert, tail);
                } else {
                    Tuple::Insert insert = tail ? (Tuple::Insert)Tuple::InsertListAfter : 0;
                    tail = Tuple::MakeBranch(0x548, 0, Tuple::MakeTmpReg(g_103fa54c), 0, 0, insert, tail);
                }
                leave = tail;
                break;
            }
        } else {
            if (groupCount && info->cleaned) {
                Tuple *start = Tuple::MakeExcept(0x57b, tls_0.noType);
                if (first->prev) {
                    Tuple::InsertBefore(first, start);
                } else {
                    start->next = first;
                    first->prev = start;
                }
                start->aux = (EHAUX *)getmem(0, sizeof(EHAUX));
                start->aux->nextGroup = groups;
                *(unsigned *)((char *)start->aux + 8) = flags;
                start->aux->count = groupCount;
                groupCount = 0;
                start->aux->nodes = nodes;
                nodes = 0;
                first = 0;
                Tuple *end = Tuple::MakeExcept(0x57c, g_103fa54c);
                Tuple::InsertListAfter(tail, end, 0);
                tail = end;
                end->aux = (EHAUX *)getmem(0, sizeof(EHAUX));
                end->aux->start = start;
                SetStates(start, states);
                groups = 0;
                states = 0;
            } else if (!info->cleaned) {
                states = ehlist_add(states, info);
                info->uses++;
                groupCount++;
                Tuple *mark = Tuple::MakeExcept(0x581, g_103fa54c);
                mark->aux = (EHAUX *)getmem(0, sizeof(EHAUX));
                mark->aux->info = info;
                if (tail)
                    Tuple::InsertListAfter(tail, mark, 0);
                if (!first)
                    first = mark;
                tail = mark;
                StateNode *node = (StateNode *)getmem(0, sizeof(StateNode));
                if (nodes) {
                    StateNode *before = lastNode;
                    lastNode = node;
                    before->next = node;
                } else {
                    nodes = lastNode = node;
                }
                lastNode->tuple = mark;
            }
            if (!info->hasFlag) {
                Tuple *list;
                if (pops) {
                    list = info->tuples;
                    info->tuples = 0;
                } else {
                    list = Tuple::CopyUniqueList(info->tuples, 0);
                }
                Tuple *item = list;
                do {
                    item->line = CurrentLine();
                    item = item->next;
                } while (item);
                if (tail)
                    Tuple::InsertListAfter(tail, list, 0);
                do {
                    tail = list;
                    list = list->next;
                } while (list);
            } else {
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple::Insert insert = tail ? (Tuple::Insert)Tuple::InsertListAfter : 0;
                Tuple *test = Tuple::MakeTmpBinary(0x531, g_103fa54c, Tuple::MakeSym(0x4fc, g_103fa54c, info->flagSymbol),
                    Tuple::MakeIntConst(g_103fa54c, info->flag), insert, tail);
                Tuple *compare = Tuple::MakeTmpCompare(0x53d, g_103fa54c, test->dst,
                    Tuple::MakeIntConst(g_103fa54c, 0), Tuple::InsertListAfter, test);
                Tuple *branch = Tuple::MakeBranch(0x546, 1, label, compare->dst, compare, Tuple::InsertListAfter, compare);
                Tuple *variable = Tuple::MakeSym(0x4fc, g_103fa54c, info->flagSymbol);
                tail = Tuple::MakeBinary(0x531, g_103fa54c, variable, variable,
                    Tuple::MakeIntConst(g_103fa54c, ~(__int64)info->flag), Tuple::InsertListAfter, branch);
                Tuple *list;
                if (pops) {
                    list = info->tuples;
                    info->tuples = 0;
                } else {
                    list = Tuple::CopyUniqueList(info->tuples, 0);
                }
                Tuple::SetLinenumbers(list, 0);
                Tuple::InsertListAfter(tail, list, 0);
                Tuple *last = Tuple::GetListTail(list);
                Tuple::InsertListAfter(last, label, 0);
                tail = label;
            }
        }
        if (--left <= 0)
            break;
        info = pops ? ehstate_pop() : info->next;
    }
    if (catchState)
        ehstate_push(catchState);
    if (!tail) {
        t->aux->states = states;
        return result;
    }
    if (groupCount) {
        Tuple *start = Tuple::MakeExcept(0x57b, g_103fa54c);
        if (first->prev) {
            Tuple::InsertBefore(first, start);
        } else {
            start->next = first;
            first->prev = start;
        }
        start->aux = (EHAUX *)getmem(0, sizeof(EHAUX));
        start->aux->nextGroup = groups;
        groups = start;
        *(unsigned *)((char *)start->aux + 8) = flags;
        start->aux->count = groupCount;
        start->aux->nodes = nodes;
        Tuple *end = Tuple::MakeExcept(0x57c, g_103fa54c);
        Tuple::InsertListAfter(tail, end, 0);
        tail = end;
        end->aux = (EHAUX *)getmem(0, sizeof(EHAUX));
        end->aux->start = start;
    }
    SetStates(groups, states);
    if (leave && t->next->opcode == 0x599) {
        Tuple *after = t->next;
        result = after->next;
        Tuple::Unlink(after);
        Tuple::InsertListAfter(t, Tuple::GetListHead(tail), 0);
        Tuple::InsertBefore(leave, after);
    } else {
        Tuple::InsertListAfter(t, HeadOf(tail), 0);
    }
    Tuple::InsertAfter(t, Tuple::MakePragma(0x5a7));
    Tuple::InsertAfter(tail, Tuple::MakePragma(0x5a8));
    Tuple::Remove(t, 0);
    return result;
}
