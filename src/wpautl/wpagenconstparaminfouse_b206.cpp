// build: ltcg
// WpaGenConstParamInfoUse (wpautl.obj): puts the constants that the whole-program analysis found for a function's
// parameters into the function: an assignment after its entry, or, for the address of a symbol, the address itself in
// place of each use.
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, NoCodeGenPass;

enum tagMEMPOOL { MEMPOOL_9 = 9 };
struct s_realt;
struct tagBV { int field_0; unsigned char pool; };
struct tagCALLGRAPHNODE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x34];
    tagCALLGRAPHNODE *entry;        // 0x58
    char field_5c[0x31];
    unsigned char field_8d;         // 0x8d
    char field_8e[0x1c];
    tagSYMBOL *original;            // 0xaa
    unsigned flags_ae;              // 0xae
};
#pragma pack(pop)
struct tagSYM {
    unsigned type;                  // 0x00
    int field_4;
    unsigned char kind;             // 0x08: 5 for a parameter
    unsigned char field_9;
    unsigned char field_a[2];
    tagSYM *owner;                  // 0x0c
    int field_10;                   // 0x10
};
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    int field_14[4];
    tagSYM *sym;                    // 0x24
    int field_28;
    Tuple *params;                  // 0x2c: of the entry tuple
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    Tuple *members;                 // 0x3c: the tuples a group (0x555) stands for

    typedef void (*Insert)(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *FindNext(Tuple *, unsigned char kind);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeUserAddr(tagSYMBOL *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeUnary(unsigned long, Tuple *, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
};
struct tagBLOCK { int field_0[7]; Tuple *first; };
struct tagFUNCBODY { tagBLOCK *first; };
struct tagFUNC { tagSYMBOL *symbol; int hiddenParam; tagFUNCBODY *body; };
struct tagTUPLIST { tagTUPLIST *next; Tuple *tuple; };
struct tagPOSSYMLIST { tagPOSSYMLIST *next; tagSYM *sym; unsigned char position; };
struct tagCONSTPARAMINFO {
    unsigned char param;            // 0x00
    char field_1[7];
    unsigned char kind;             // 0x08: 1 integer, 2 floating, 3 and 4 the address of a symbol, 5 a symbol
    char field_9[7];
    union {                         // 0x10
        __int64 integer;
        s_realt *real;
        tagSYMBOL *symbol;
    };
};
struct ThreadState { char field_8[0x10734]; int inDPStub; };    // starts at 8 of the thread's block
__declspec(thread) ThreadState tls_8;

char *getmem(unsigned pool, unsigned size);
int initializers_available(tagSYMBOL *);
extern int g_103fa1b0;
__declspec(noinline) int MscCanReorderParams(tagSYMBOL *sym)
{
    if (g_103fa1b0 == 1 && (sym->flags_ae & 0x400))
        sym = sym->original;
    return !(sym->flags & 0x2440);
}
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned long SbvNext(tagBV *);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
tagCONSTPARAMINFO *WpaEntryConstParamInfo(tagSYMBOL *);
void WpaClearConstParamInfo(unsigned char, tagCONSTPARAMINFO *);
int WpaWpaParamIsConst(unsigned, tagSYMBOL *, unsigned char *);
tagPOSSYMLIST *WpaAddSymToPosSymList(tagPOSSYMLIST *, tagSYM *, unsigned char, int);
int WpaSymIsPosSymListMember(tagPOSSYMLIST *, tagSYM *, unsigned char *);

// The bodies of these tell the link which registers they leave alone.
int WpaEntryIsTrackable(tagSYMBOL *);
struct tagCALLGRAPHNODE { char field_0[0x28]; tagCONSTPARAMINFO *constants; };
__declspec(noinline) void WpaClearConstParamInfo(unsigned char index, tagCONSTPARAMINFO *info)
{
    if (PogoMasterFlag.value != 1)
        info[index].param = 0xff;
}
__declspec(noinline) int WpaWpaParamIsConst(unsigned param, tagSYMBOL *symbol, unsigned char *index)
{
    if (PogoMasterFlag.value == 1)
        return 0;
    if (!WpaEntryIsTrackable(symbol))
        return 0;
    if (param == 0xff)
        return 0;
    tagCONSTPARAMINFO *table = symbol->entry ? symbol->entry->constants : 0;
    if (table) {
        unsigned char i = 0;
        while (table[i].param != param && table[i].param)
            ++i;
        if (table[i].param == param) {
            *index = i;
            return 1;
        }
    }
    return 0;
}
__declspec(noinline) int WpaSymIsPosSymListMember(tagPOSSYMLIST *list, tagSYM *sym, unsigned char *position)
{
    for (; list; list = list->next) {
        if (list->sym == sym) {
            *position = list->position;
            return 1;
        }
    }
    return 0;
}
__declspec(noinline) tagPOSSYMLIST *WpaAddSymToPosSymList(tagPOSSYMLIST *list, tagSYM *sym, unsigned char position, int)
{
    tagPOSSYMLIST *entry = (tagPOSSYMLIST *)getmem(8, sizeof(tagPOSSYMLIST));
    entry->next = list;
    entry->sym = sym;
    entry->position = position;
    return entry;
}

// Its body tells the link which registers it leaves alone.
__declspec(noinline) Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}
// Keeps the kind a parameter of FindNext.
Tuple *NextOfKind(Tuple *t, unsigned char kind) { return Tuple::FindNext(t, kind); }

static __forceinline int InDPStub(ThreadState *state)
{
    int inDPStub = state->inDPStub;
    __assume(state != 0);
    return inDPStub;
}

static __forceinline int IsParam(Tuple *op) { return op->kind == 2 && op->sym->kind == 5; }

// @ 0x10106c30 open 96% regalloc: with the padding and about 40 forced lines, nearly all registers, only `uses` differs (3 instructions; jumps and block order not compared): the original clears it after the test of `t` (mov ebx, edx) and keeps it in ebx over that loop, while `info` leaves ebx there; ours stores the 0 and loads it. The callees' bodies matter (they tell which registers survive), and so do a second copy of the type for EquivType and cases 3 and 4 written apart. Tried on `uses`: one variable for both loops, a loop in an inline function, if (t) around it, copyprop off, numbered prio
void WpaGenConstParamInfoUse(tagFUNC *func)
{
    if (PogoMasterFlag.value == 1)
        return;
    tagSYMBOL *symbol = func->symbol;
    tagCONSTPARAMINFO *info = WpaEntryConstParamInfo(symbol);
    if (!info)
        return;
    Tuple *entry = Tuple::FindNext(func->body->first->first, 0x17);
    Tuple *after = Tuple::FindNext(entry, 0x16);
    while (after && after->opcode != 0x598)
        after = Tuple::FindNext(after, 0x16);
    tagBV *addresses = 0;           // the constants that are addresses, by their place in the table
    tagPOSSYMLIST *list = 0;        // their parameters
    unsigned char index;
    unsigned char param;
    if (func->hiddenParam) {
        if (WpaWpaParamIsConst(1, symbol, &index))
            WpaClearConstParamInfo(index, info);
        param = 2;
    } else {
        param = 1;
    }
    if (!NoCodeGenPass.value && (!(symbol->field_8d & 0x10) || !MscCanReorderParams(symbol))) {
        info->param = 0;
        return;
    }
    index = 0;
    for (Tuple *p = entry->params; p; p = p->next) {
        if (index == 0xfe)
            break;
        int found = WpaWpaParamIsConst(param, symbol, &index);
        if (found) {
            tagSYM *sym = p->sym;
            unsigned type = sym->type >> 12 & 0x1f;
            if (type == 6 || type == 7)
                WpaClearConstParamInfo(index, info);
            int place = index;
            unsigned char kind = info[place].kind;
            if (kind == 1) {
                if (!(1 << type & 0x1e))
                    WpaClearConstParamInfo(index, info);
            } else if (kind == 3) {
                if (!NoCodeGenPass.value && !(sym->field_9 & 6) && !sym->owner->field_10 && !InDPStub(&tls_8)) {
                    if (!addresses) {
                        addresses = BvAllocPbv(MEMPOOL_9);
                        addresses->pool = MEMPOOL_9;
                    }
                    SbvSetBit(addresses, place);
                    list = WpaAddSymToPosSymList(list, sym, index, 0);
                }
            } else if (kind == 2) {
                if (type != 5)
                    WpaClearConstParamInfo(index, info);
            } else if ((unsigned char)(kind - 4) <= 1) {       // 4 or 5
                if (info[place].symbol->flags & 0x480 && !initializers_available(info[place].symbol))
                    WpaClearConstParamInfo(index, info);
            }
        }
        ++param;
    }
    if (addresses) {
        int changed = 0;            // a parameter is assigned to: none of the uses is replaced
        tagTUPLIST *uses = 0;
        for (Tuple *t = func->body->first->first; t; t = t->next) {
            if (t->flags & 1) {
                if (t->opcode == 0x555) {
                    for (Tuple *member = t->members; member; member = member->next) {
                        if (!(member->flags & 1))
                            continue;
                        int pass = 0;
                        for (Tuple *part = member->dst;; part = part->next) {
                            if (!part) {
                                if (pass++)
                                    break;
                                part = member->src;
                                if (!part)
                                    break;
                            }
                            if (IsParam(part) && WpaSymIsPosSymListMember(list, part->sym, &index)) {
                                SbvClrBit(addresses, index);
                                if (SbvNext(addresses) == (unsigned long)-1) {
                                    changed = 1;
                                    uses = 0;
                                    break;
                                }
                            }
                        }
                    }
                    continue;
                }
                for (Tuple *op = t->dst; op; op = op->next) {
                    if (IsParam(op) && WpaSymIsPosSymListMember(list, op->sym, &index)) {
                        SbvClrBit(addresses, index);
                        if (SbvNext(addresses) == (unsigned long)-1) {
                            changed = 1;
                            uses = 0;
                            break;
                        }
                    }
                }
            }
            if (changed)
                break;
            if (t->kind == 0xe && IsParam(t->src) && WpaSymIsPosSymListMember(list, t->src->sym, &index)) {
                tagTUPLIST *use = (tagTUPLIST *)getmem(8, sizeof(tagTUPLIST));
                use->next = uses;
                use->tuple = t;
                uses = use;
            }
        }
        for (tagTUPLIST *replaced = uses; replaced; replaced = replaced->next) {
            Tuple *user = replaced->tuple;
            WpaSymIsPosSymListMember(list, user->src->sym, &index);
            unsigned bit = index;
            if (SbvTestBit(addresses, bit))
                Tuple::ReplaceSrc(user, user->src, Tuple::MakeUserAddr(info[bit].symbol));
        }
    }
    unsigned char number = (func->hiddenParam != 0) + 1;
    for (Tuple *q = entry->params; q; q = q->next) {
        if (WpaWpaParamIsConst(number, symbol, &index)) {
            TupleType type2 = q->type;
            TupleType wanted = type2;       // the one whose address is passed
            Tuple *value;
            int kind2 = info[index].kind;
            switch (kind2) {
            case 1:
                value = Tuple::MakeIntConst(type2, info[index].integer);
                break;
            case 2:
                value = Tuple::MakeFloatConst(type2, info[index].real);
                break;
            case 3:
                value = Tuple::MakeUserAddr(info[index].symbol);
                break;
            case 4:
                value = Tuple::MakeUserAddr(info[index].symbol);
                break;
            default:
                value = Tuple::MakeUserVar(info[index].symbol);
                break;
            }
            if (TupleType::EquivType(wanted, value->type)) {
                Tuple::MakeUnary(0x510, q, type2, value, Tuple::InsertAfter, after);
            } else {
                Tuple *convert = Tuple::MakeTmpUnary(0x514, type2, value, Tuple::InsertAfter, after);
                Tuple::MakeUnary(0x510, q, type2, convert->dst, Tuple::InsertAfter, convert);
            }
        }
        if (++number == 0xfe)
            break;
    }
    SbvFree(addresses);
}
