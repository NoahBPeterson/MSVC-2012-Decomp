// Is a stack symbol sensitive to scope (stack.obj).

class TupleType {
public:
    unsigned bits;                                  // bits 0..11 the size, 12..16 the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYM {
    TupleType type;                                 // +0
    void *name;                                     // +4
    unsigned char kind;                             // +8
    unsigned char flags;                            // +9
    char pad_a[2];
    tagSYM *owner;                                  // +0xc
    char pad_10[0x24 - 0x10];
    int size;                                       // +0x24
};

extern TupleType g_103f3398;
extern TupleType g_103f339c;
extern TupleType g_103f33a0;

// Whether the variable a symbol belongs to is a large local whose slot has to follow its scope.
// @ 0x100cc8f0 forced 0,1,2,16,17,3,4,5,6,8,10,12,14,15,13,7,9,11
int StkIsScopeSensitiveLocal(tagSYM *sym)
{
    int sensitive = 0;
    tagSYM *variable = sym->owner;
    if (!variable->owner->name || variable->kind != 4 || !(variable->flags & 2))
        return 0;
    const TupleType &type = variable->type;
    if (!TupleType::EquivType(type, g_103f3398) && !TupleType::EquivType(type, g_103f339c) &&
        !TupleType::EquivType(type, g_103f33a0)) {
        if (!(type.BaseType() == 0xc && type.Size() <= 16) && !(type.BaseType() == 0xd && type.Size() <= 16) &&
            !(type.BaseType() == 0xe && type.Size() <= 16) && variable->size > 16)
            sensitive = 1;
    }
    return sensitive;
}
