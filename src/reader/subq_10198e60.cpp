// build: ltcg
// reader.obj: rewrite cmp(sub(x, y), 0) pairs into a subtract.
// Ported from the 2005 compiler's reader.c (reader.obj), with the 2012 names
// and offsets read off this function's disassembly.

struct tagSYM;
struct tagTUPSTACK;
enum tagMEMPOOL { tagMEMPOOL_0 };
enum TyBaseType { TyBaseType_0 };
enum TyFEAlign { TyFEAlign_0 };

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    explicit TupleType(unsigned value) : bits(value) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    // `volatile`: a caller that has just stored the bits still reads them back, as the original does.
    unsigned reload() const { return *(const volatile unsigned *)&bits; }
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
    friend Tuple *RdrCmpToSub(tagTUPSTACK **, Tuple *);
    friend unsigned OtherType(TyBaseType, unsigned short);
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    void *vtable;                                           // 0
    Tuple *next;                                            // 4
    int opcode;                                             // 8
    unsigned char kind;                                     // 0xc
    unsigned char flags;                                    // 0xd
    unsigned char field_e;                                  // 0xe
    unsigned char condition;                                // 0xf
    TupleType type;                                         // 0x10
    int field_14;                                           // 0x14
    Tuple *prev;                                            // 0x18
    unsigned operandFlags;                                  // 0x1c
    unsigned short line;                                    // 0x20
    unsigned short field_22;                                // 0x22
    tagSYM *sym;                                            // 0x24
    int field_28;                                           // 0x28
    int field_2c;                                           // 0x2c
    Tuple *src;                                             // 0x30
    Tuple *dst;                                             // 0x34
    static int CmpLeafs(Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void Free(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeIntConst(TupleType, __int64);
};

struct tagTUPSTACK {
    tagTUPSTACK *next;              // +0
    Tuple *head;                    // +4
    Tuple *tail;                    // +8
};

// The state of the thread, from where this file's own link puts it.
struct ThreadState {
    char pad_d0[0xdcf4 - 0xd0];
    int field_dcf4;
    char pad_dcf8[0xdd08 - 0xdcf8];
    int field_dd08;
};
extern __declspec(thread) ThreadState tls_d0;

class ValidateNoWorkerWrite;
template <class T, class Validate> class AccessControlled {
public:
    operator T() const { return value; }
private:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

Tuple *__fastcall RdrTupStackPop(tagTUPSTACK **);
void __fastcall RdrTupStackPush(tagTUPSTACK **, Tuple *);
int __fastcall MscCmpToSubIsLegal(Tuple *, unsigned char, Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// Exchange the two stacks on top.
static __forceinline void SwapTop(tagTUPSTACK **pstk)
{
    tagTUPSTACK *top = *pstk;
    *pstk = top->next;
    top->next = (*pstk)->next;
    (*pstk)->next = top;
}

static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (base & 0x1f) << 12 | (size & 0xfff);
}
// Another caller, with another base type: without one the link knows the argument and passes none.
unsigned OtherType(TyBaseType base, unsigned short size)
{
    TupleType type;
    type.Init(base, size, (TyFEAlign)0);
    return type.bits;
}

// @ 0x10198e60 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,25,26,13,14,15,16,17,18,19/20,21,22,23,24; spill k0; reg _head$1 ecx; reg _second$1 ecx; reg _cmp$1 ebx; reg _c$1 edi; reg _first$1 edi; reg _cmpHead$1 ebx; reg _cHead$1 edi; reg _third$1 edi; cse L19#2 off; cse L28#2 off; reg _bits$1 ebx; reg _sub$1#2 esi; reg t552 eax; reg t543 eax; reg t554 eax; corder _type < _sub$1; corder _sub$1 < _pstk$1; reg t559 eax; slot _t$1 -12
Tuple *__fastcall RdrCmpToSub(tagTUPSTACK **pstk, Tuple *t)
{
    tagTUPSTACK *first = *pstk;
    if (!tls_d0.field_dcf4 || FWvmSafe || !tls_d0.field_dd08)
        return 0;
    if (!first)
        return 0;
    Tuple *head = first->head;
    if (!head || NextOf(head)->next)
        return 0;
    Tuple *top = NextOf(head);
    if (!top || KindOf(top) != 7)
        return 0;
    tagTUPSTACK *second = first->next;
    if (!second)
        return 0;
    Tuple *cmpHead = second->head;
    if (!cmpHead || NextOf(cmpHead)->next)
        return 0;
    Tuple *cmp = NextOf(cmpHead);
    if (!cmp || cmp->opcode != 0x52d)
        return 0;
    tagTUPSTACK *third = second->next;
    if (!third)
        return 0;
    Tuple *cHead = third->head;
    if (!cHead || NextOf(cHead)->next)
        return 0;
    Tuple *c = NextOf(cHead);
    if (!c || c->opcode != 0x53d)
        return 0;
    if (Tuple::CmpLeafs(c->src, cmp->src) || Tuple::CmpLeafs(c->src->next, cmp->src->next))
        return 0;
    if (!MscCmpToSubIsLegal(c, (unsigned char)((c->dst->operandFlags >> 0xe) & 0xf), t))
        return 0;
    TupleType type = c->type;
    Tuple *sub = Tuple::MakeBinary(0x52d, type, Tuple::MakeTmpVar(type), c->src, c->src->next, 0, 0);
    Tuple *copy = Tuple::Copy(sub->dst, (tagMEMPOOL)0);
    SwapTop(pstk);
    RdrTupStackPop(pstk);
    Tuple::Free(cmp);
    RdrTupStackPush(pstk, copy);
    SwapTop(pstk);
    unsigned bits;                                          // of `type`, after Init
    if ((c->type.bits & 0x1f000) == 0x2000) {
        type.Init((TyBaseType)1, (unsigned short)(type.reload() & 0xfff), (TyFEAlign)0);
        bits = type.bits;
        tagSYM *sym = SymMakeEquiv(sub->dst->sym, TupleType(bits), TupleType(bits).size(), 0);
        Tuple::ReplaceSrc(c, c->src, Tuple::MakeSym(0x4fc, TupleType(bits), sym));
        c->type.bits = bits;
    } else {
        Tuple::ReplaceSrc(c, c->src, sub->dst);
        bits = type.reload();
    }
    Tuple::ReplaceSrc(c, c->src->next, Tuple::MakeIntConst(TupleType(bits), 0));
    return sub;
}
