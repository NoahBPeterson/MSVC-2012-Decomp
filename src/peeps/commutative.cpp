extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
enum tagMEMPOOL { DEFAULT_POOL = 0 };
struct tagSYM {
    char field_0[0x44];
    int field_44;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[0xb];
    Tuple *prev;
    char field_1c[8];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
};
int MscIsTupCopy(Tuple *, int);
int PpIsStoreDstSameAsSrc2(Tuple *);

// Exchange the copy's input with the second input of this commutative operation.
// @ 0x10199810 forced 0,1,2,3,6,7,8,9,20,21,22,11,12,13,15,16,17,19,4,5,10,14/18; reg copy edi; reg src edx; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; reg dst edx
void __fastcall PpCommutativePeep(Tuple *t)
{
    Tuple *src = t->src;
    if (src->kind != 1)
        return;
    Tuple *second = src->next;
    if (second->kind != 1)
        return;
    tagSYM *sym = src->sym;
    if (second->sym == sym)
        return;

    Tuple *copy = t->prev;
    if (!MscIsTupCopy(copy, 0) && copy->opcode != 0x15a && copy->opcode != 0x155)
        return;
    Tuple *input = copy->src;
    unsigned char destKind = copy->dst->kind;
    // Keep the byte load separate from the comparison and reread the destination.
    _ReadWriteBarrier();
    if (destKind != 1 || copy->dst->sym != sym)
        return;
    if (input->kind == 1 && !PpIsStoreDstSameAsSrc2(t))
        return;

    Tuple *dst = t->dst;
    bool overwrites = dst->kind == 1 && dst->sym == sym;
    if (copy->dst->sym->field_44 > 1 && !overwrites)
        return;

    Tuple *replacement = Tuple::Copy(second, DEFAULT_POOL);
    if (input->kind == 1) {
        Tuple::ReplaceSrc(t, second, input);
        Tuple::ReplaceSrc(copy, input, replacement);
    } else {
        Tuple::ReplaceSrcMemOpt(t, second, input);
        Tuple::ReplaceSrcMemOpt(copy, input, replacement);
    }
}
