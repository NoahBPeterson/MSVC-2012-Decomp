// PointsToAnalysis: address-of propagation and preprocessing passes.
class Tuple;
struct tagSYM;
class PointsToAnalysis {
    void WalkSrcs(tagSYM *, Tuple *, int, int);
    void TrackSym(tagSYM *);
    void WalkSDSU(tagSYM *, Tuple *, int, int);
};

struct tagBV;
void SbvSetBit(tagBV *, unsigned long);
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[2];
    unsigned char flags;                 // 0xb
    tagSYM *base;
    char pad_10[8];
    Tuple *def;                          // 0x18
    int field_1c;                        // 0x1c
    unsigned key;                        // 0x20
    char pad_24[0x18];
    tagBV *pointsTo, *deps, *loads, *stores; // 0x3c..0x48
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char pad_d[0x17];
    tagSYM *sym;                         // 0x24
    __int64 integer;                     // 0x28
    Tuple *src, *dst;
    bool HasSymbol() const { return ((1u << kind) & 6) != 0; }
};
struct callStubInfo {
    char pad[0x8c];
    tagSYM *field_8c;                    // 0x8c
};
callStubInfo *sub_102342d0();
int sub_10234a50(Tuple *);

// Whether one of the operands is the address of a symbol.
static __forceinline int HasAddress(Tuple *operand)
{
    int found = 0;
    for (; operand; operand = operand->next)
        if (operand->kind == 3)
            found = 1;
    return found;
}

// @ 0x10237ac0 forced frame align on; reg _sym$1 edi; prio _target$1 first; prio _p$1 first; prio _sym$1 first; reg _op$1 esi; reg t354 eax; reg _found$1 edx; reg s21 ecx
void PointsToAnalysis::WalkSrcs(tagSYM *target, Tuple *t, int store, int address)
{
    unsigned op = t->opcode;
    if (store) {
        if (HasAddress(t->src)) {
            tagSYM *dest = t->dst->sym;
            TrackSym(dest);
            SbvSetBit(target->stores, dest->key);
            target = dest;
            store = 0;
        }
    }
    if ((op == 0x510 || op == 0x50d) && t->src->kind == 7 && !t->src->integer)
        SbvSetBit(target->pointsTo, sub_102342d0()->field_8c->key);

    for (Tuple *p = t->src; p; p = p->next) {
        if (op == 0x552 && p == t->src)
            continue;
        if (p->kind == 3) {
            SbvSetBit(target->pointsTo, p->sym->base->key);
            address = 1;
        } else if (p->HasSymbol() && sub_10234a50(p)) {
            tagSYM *sym = p->sym;
            if (sym->def) {
                WalkSDSU(target, sym->def, store, address);
            } else {
                if (address && sym->kind != 3 && !(sym->flags & 0x20) && op != 0x552)
                    continue;
                if (sym->flags & 0x20)
                    address = 1;
                TrackSym(sym);
                if (store)
                    SbvSetBit(target->stores, sym->key);
                else
                    SbvSetBit(target->deps, sym->key);
            }
        }
    }
}
