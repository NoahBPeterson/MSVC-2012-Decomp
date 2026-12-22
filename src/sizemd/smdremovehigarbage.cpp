// Removes a zero or sign extension whose high bits nothing reads, for 4, 2 and 1 byte sources.
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
struct tagSYM {
    char field_0[0x18];
    struct Tuple *def;              // 0x18
    char field_1c[0x1d];
    unsigned char field_39;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                    // 0x24
    char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
int SmdRemoveOpCausesPartialRegStall(Tuple *);
int SzoRemoveOpImp(Tuple *, int, TupleType *);
static __forceinline int IsIntOfSize(Tuple *s, int size)
{
    return (1 << (s->type.bits >> 12 & 0x1f) & 0x1e) && s->type.size() == size;
}
static __forceinline int HighBitsDead(Tuple *t, int bits)
{
    Tuple *d = t->dst;
    return (1 << d->kind & 6) && d->sym->def && !SmdRemoveOpCausesPartialRegStall(t) && 0x40 - t->dst->sym->field_39 <= bits;
}
// @ 0x10144470 forced 0,22,23,1,2,3,4,5,6,7,8,9,14,15,16,17,18,19,20,10,11,12,13,21; reg t313 edx; reg t344 eax; reg t312 ecx; order 0 8 < 5
int SmdRemoveHiGarbage(Tuple *t)
{
    if (t->opcode == 0x514 && IsIntOfSize(t->src, 4) && HighBitsDead(t, 0x20) ||
        t->opcode == 0x514 && IsIntOfSize(t->src, 2) && HighBitsDead(t, 0x10) ||
        t->opcode == 0x514 && IsIntOfSize(t->src, 1) && HighBitsDead(t, 8)) {
        SzoRemoveOpImp(t, 1, 0);
        return 1;
    }
    return 0;
}
