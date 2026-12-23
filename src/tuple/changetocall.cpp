// build: ltcg /Ob1
// Replaces an instruction by a call that takes over its operands, definitions and position.
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagSYM;
struct tagREGION;
class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
    char field_14[0xc];
    unsigned char flags;
};
struct tagSYM {
    char field_0[0xc];
    tagSYMBOL *base;
    char field_10[8];
    Tuple *def;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    tagREGION *region;
    unsigned short line, field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; };
    int field_28;
    int field_2c;
    Tuple *src, *dst;
    int field_38;
    int field_3c;
    void set_region(tagREGION *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void CopyDebugTags(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
    static Tuple *ChangeToCall(Tuple *, unsigned long, Tuple *, unsigned char);
};
struct ThreadState {
    char pad_0[0x1073c];
    int keepLoopTags;
    char pad_10740[0x123f4 - 0x10740];
    int keepDevirtTags;
};
__declspec(thread) ThreadState tls_0;
void SymSetSyDef(tagSYM *, Tuple *);
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
// @ 0x101517c0 forced 0,3,4,5,9,10,11,14,1,2,6,8,7/12,13; frame align pad; reg t299 ecx
Tuple *Tuple::ChangeToCall(Tuple *t, unsigned long op, Tuple *callee, unsigned char convention)
{
    Tuple *call = MakeCall(op, t->type, 0, callee, convention, 0, 0);
    CopyDebugTags(call, t);
    call->set_region(t->region);
    if (tls_0.keepDevirtTags && (callee->symbol->flags & 0x40))
        call->field_3c = t->field_3c;
    call->src->next = t->src;
    call->dst = t->dst;
    t->src = 0;
    t->dst = 0;
    for (Tuple *d = call->dst; d; d = d->next) {
        if (In(d->kind, 6)) {
            tagSYM *sym = d->sym;
            if (sym->def) {
                if (sym->base->field_10)
                    SymSetSyDef(sym, call);
                else
                    sym->def = call;
            }
        }
    }
    if (tls_0.keepLoopTags && t->field_28) {
        call->field_28 = t->field_28;
        t->field_28 = 0;
    }
    InsertBefore(t, call);
    Unlink(t);
    Free(t);
    return call;
}
