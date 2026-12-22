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

// @ 0x10053680 open 81% regalloc: type and bits occupy edi and ebx instead of esi and edi; the modifier and pointer tests share a byte load.
tagRICHTYPE *ECGInvasionAnalysisGetTypeClosure(tagRICHTYPE *type, tagBV *bits, int includeIndirect)
{
    int depth = 0;
    for (;;) {
        if (type->kind == 5) {
            for (TypeModifier *m = type->modifiers; m; m = m->next)
                if (m->flags & 0x40)
                    ++depth;
            type = type->base;
        } else if (type->kind == 7) {
            type = type->pointee;
            ++depth;
        } else
            break;
    }
    unsigned kind = type->flags & 0xff;
    __assume(kind <= 0xff);
    switch (kind) {
    case 3: case 4: case 9:
        switch (depth) {
        case 0:
            TypeSystem::FieldTypeClosure(type, bits, 0);
            return 0;
        case 1:
            TypeSystem::FieldTypeClosure(type, bits, (unsigned char)includeIndirect);
            if (!includeIndirect)
                type = 0;
            return type;
        default:
            TypeSystem::FieldTypeClosure(type, bits, 1);
            return type;
        }
    case 8: case 6:
        switch (depth) {
        case 0: return 0;
        case 1: if (!includeIndirect) return 0;
        }
        SbvSetBit(bits, type->id);
    }
    return 0;
}
