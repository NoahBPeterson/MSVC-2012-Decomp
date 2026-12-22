struct Module { char field_0[0x398]; unsigned char flags; };
extern __declspec(thread) Module *tls_850;
struct tagSYM {
    char field_0[10];
    unsigned char flags;
    char field_b[9];
    int lifetime;
    char field_18[0x19];
    unsigned char managed;
};
class Tuple {
public:
    char field_0[12];
    unsigned char kind, flags, managed;
    char field_f[21];
    tagSYM *sym;
    void set_isGcPtrRef(unsigned char);
    static void SetManagedInfoFromTuple(Tuple *, Tuple *);
    __forceinline bool HasSymbol() { return ((1u << kind) & 0xe) != 0; }
};

// @ 0x1008cac0 forced 0,4,5,6,7,9,10,11,12,13,14,8,1,2,3
void Tuple::SetManagedInfoFromTuple(Tuple *dst, Tuple *src)
{
    if (tls_850->flags & 2) {
        dst->set_isGcPtrRef(src->flags >> 7);
        if (src->HasSymbol() && dst->HasSymbol())
            dst->sym->flags = (dst->sym->flags & ~0x40) | ((src->flags >> 1) & 0x40);
    } else {
        unsigned char value = (src->managed & 2) || (src->HasSymbol() && (src->sym->managed & 1));
        value &= 1;
        dst->managed = (dst->managed & ~2) | (value << 1);
        if (dst->HasSymbol())
            dst->sym->managed = (dst->sym->managed & ~1) | value;
        if (src->HasSymbol() && dst->HasSymbol())
            dst->sym->lifetime = src->sym->lifetime;
    }
}
