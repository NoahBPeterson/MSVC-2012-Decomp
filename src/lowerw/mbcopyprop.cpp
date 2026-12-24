// Forward the destination of a symbol copy to the preceding definition.
struct tagBV;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcf4;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 31; }
};

struct tagSYM {
    TupleType type;
    char field_4[5];
    unsigned char flags;
    char field_a[2];
    tagSYM *root;
    tagSYM *next;
    char field_14[12];
    unsigned long number;
    long size;
    long offset;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    int field_20;
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;

    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static Tuple *ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static void Remove(Tuple *, int);
};

void SbvSetBit(tagBV *, unsigned long);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// @ 0x101b41a0 open 92% layout: all forwarding and overlap checks lie in the cold section
int WvmTryMBCopyProp(Tuple *t, tagBV *bv, int pass)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    if (!tls_dcf4 || FWvmSafe.value || src->kind != 2 || dst->kind != 2)
        return 0;

    Tuple *prev = t->prev;
    tagSYM *to = dst->sym;
    tagSYM *from = src->sym;
    if (!(prev->flags & 1) || !prev->dst || prev->dst->kind != 2)
        return 0;
    tagSYM *def = prev->dst->sym;
    TupleType type = def->type;
    if (type.BaseType() == 6 || type.BaseType() == 7)
        return 0;
    long size = def->size;
    if (size != from->size || to->size != size ||
        from->root != def->root || from->offset != def->offset)
        return 0;
    if ((src->operandFlags & 0x100) || !(src->operandFlags & 0x4000))
        return 0;

    // In the first pass, defer a copy if a differently sized view overlaps it.
    if (pass == 1) {
        tagSYM *part = from->root;
        for (; part; part = part->next) {
            if ((part == from || (part->offset < from->offset + from->size &&
                                  from->offset < part->offset + part->size)) &&
                part->size != from->size)
                break;
        }
        if (part) {
            if (!(from->flags & 2))
                SbvSetBit(bv, from->root->number);
            return 0;
        }
    }

    dst->sym = SymMakeEquiv(to->root, type, size, to->offset);
    Tuple::UnlinkDst(t, dst);
    dst->type = def->type;
    Tuple::ReplaceDstMemOpt(prev, prev->dst, dst);
    Tuple::Remove(t, 0);
    return 1;
}
