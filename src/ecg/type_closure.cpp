struct tagBV;
struct TypeModifier {
    unsigned flags;
    TypeModifier *next;
};
struct tagRICHTYPE {
    unsigned long id;
    union { unsigned flags; unsigned char kind; };
    int field_8[2];
    union { TypeModifier *modifiers; tagRICHTYPE *pointee; };
    tagRICHTYPE *base;
};
namespace TypeSystem {
    void FieldTypeClosure(tagRICHTYPE *, tagBV *, unsigned char);
}
void SbvSetBit(tagBV *, unsigned long);

static __forceinline int Is(tagRICHTYPE *t, unsigned k) { return *(volatile unsigned char *)&t->kind == k; }
static __forceinline unsigned TypeKind(tagRICHTYPE *t)
{
    unsigned kind = *(volatile unsigned *)&t->flags & 0xff;
    __assume(t != 0);
    return kind;
}

// @ 0x10053680 forced 0,1,8,10,11,12,13,14,19,20,21,23,24,27,28,9,25,26,22,2,6,3,5,7,15,16,17,18,4; frame align pad
tagRICHTYPE *ECGInvasionAnalysisGetTypeClosure(tagRICHTYPE *type, tagBV *bits, int includeIndirect)
{
    int depth = 0;
    for (;;) {
        if (Is(type, 5)) {
            for (TypeModifier *m = type->modifiers; m; m = m->next)
                if (m->flags & 0x40)
                    ++depth;
            type = type->base;
        } else if (Is(type, 7)) {
            type = type->pointee;
            ++depth;
        } else
            break;
    }
    unsigned kind = TypeKind(type);
    if (kind == 3 || kind == 4 || (kind != 8 && kind == 9)) {
        switch (depth) {
        case 0:
            TypeSystem::FieldTypeClosure(type, bits, 0);
            type = 0;
            break;
        case 1:
            TypeSystem::FieldTypeClosure(type, bits, (unsigned char)includeIndirect);
            if (!includeIndirect)
                type = 0;
            break;
        default:
            TypeSystem::FieldTypeClosure(type, bits, 1);
            break;
        }
        return type;
    }
    if (kind == 8 || kind == 6) {
        switch (depth) {
        case 0:
            return 0;
        case 1:
            if (!includeIndirect)
                return 0;
        }
        SbvSetBit(bits, type->id);
    }
    return 0;
}
