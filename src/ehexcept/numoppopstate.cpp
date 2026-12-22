// Turns a pop of exception states into the store of the state that is left, and returns -1 when the tuple is gone.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    static Tuple *FindUse(Tuple *, Tuple **);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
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
    EHUSE *uses;
};
struct EHPUSH {
    struct tagBLOCK *block;
    _eh_info *info;
};
static __forceinline EHPOP *Pop(Tuple *t) { return (EHPOP *)t->field_3c; }
static __forceinline EHPUSH *Push(Tuple *t) { return (EHPUSH *)t->field_3c; }
static __forceinline _eh_info *Canonical(_eh_info *info) { return info->canonical ? info->canonical : info; }
struct TLSSTATE {
    char field_0[0xdb38];
    _eh_info *current;
};
extern __declspec(thread) TLSSTATE tls_8;

unsigned long MapOpcode(unsigned long);
int pop_mbargs(Tuple *, int, int);
_eh_list *analyze_dtorlist(_eh_list *, int);
_eh_info *ehstate_pop();
Tuple *EhgUpdateEhState(int, int, _eh_info *, Tuple *);
// @ 0x1007c5e0 forced 0,2,4,5,6,7,9,10,1,8/3; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _state$1 eax; frame align pad; reg t231 eax; reg t233 eax
int NumOPPOPSTATE(Tuple *t, int count, int flag)
{
    int how = Pop(t)->how;
    if (how == 2 && how == 2)
        return pop_mbargs(t, count, flag);
    t->opcode = MapOpcode(0x4f6);
    if (t->dst) {
        Tuple *use;
        Tuple *user = Tuple::FindUse(t, &use);
        Tuple::RemoveSrc(user, use);
        Tuple::RemoveDst(t, t->dst);
    }
    t->opcode = MapOpcode(0x4f6);
    _eh_list *list = analyze_dtorlist(Pop(t)->list, Pop(t)->count);
    if (list) {
        TLSSTATE *state = &tls_8;
        __assume(state != 0);
        int from = state->current->state;
        _eh_info *info;
        do {
            info = ehstate_pop();
            list = list->next;
        } while (list);
        if (!(Pop(t)->keep))
            EhgUpdateEhState(info->outer, from, info, t);
    }
    Tuple::Remove(t, 0);
    return -1;
}
