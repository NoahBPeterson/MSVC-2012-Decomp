// @ 0x101739c0 open 64%
#include "lur.h"

namespace {
struct IvTuple {
    unsigned int field_0;     // 0x00
    unsigned int field_4;     // 0x04
    unsigned int field_8;     // 0x08
    unsigned int field_0c;    // 0x0c
    Tuple *field_10;          // 0x10
    IvTuple *field_14;        // 0x14
    Tuple *field_18;          // 0x18
    char pad_1c[4];
    unsigned short field_20;  // 0x20
    char pad_22[0x34 - 0x22];
    Tuple *field_34;          // 0x34
};

struct LurTail {
    char pad[0x48];
    void *field_48;           // 0x48
    Tuple *field_4c;          // 0x4c
};

extern "C" {
void __fastcall InsertAfter(Tuple *where, Tuple *t);
Tuple *__fastcall Copy(Tuple *t, int pool, void *fn, Tuple *where);
Tuple *__fastcall ChangeLeafType(Tuple *t);
Tuple *__fastcall MakeUnary(unsigned long op, unsigned int type, Tuple *dst);
int __fastcall LurCanRenameSecondaryIV(void *sec);
int __fastcall assert(int a, int b);
}
}  // namespace

void __fastcall LurRestoreIvStrides(tagLOOP *loop)
{
    Tuple *t20 = loop->latch->field_20;
    if (loop->field_44 != 0)
        return;

    LurTail *lt = (LurTail *)loop->lur;
    IvTuple *sec = (IvTuple *)lt->field_4c;
    void *ebx = lt->field_48;
    IvTuple *f18 = (IvTuple *)((char *)t20 + 0x18);
    void (__fastcall *ins)(Tuple *, Tuple *) = InsertAfter;

    if (sec->field_8 != 0x52c) {
        while (sec != 0) {
            if (LurCanRenameSecondaryIV(sec) == 0)
                break;
            IvTuple *esi = (IvTuple *)(unsigned int)sec->field_8;
            Tuple *saved0 = (Tuple *)sec->field_0;
            if (esi->field_8 != 0x52c)
                break;
            if (sec->field_0c != 0) {
                assert(g_10017760, 0x2b60);
                break;
            }
            Tuple *eax = f18->field_18;
            InsertAfter(((IvTuple *)eax)->field_18, (Tuple *)esi);
            esi = (IvTuple *)esi->field_34;
            Tuple *copy1 = Copy((Tuple *)esi, 0, (void *)ins, (Tuple *)sec->field_8);
            Tuple *eax2 = esi->field_10;
            Tuple *copy2 = Copy((Tuple *)ebx, 0, (void *)eax2, copy1);
            Tuple *clt = ChangeLeafType(copy2);
            esi = (IvTuple *)(unsigned int)sec->field_8;
            Tuple *eax3 = esi->field_34;
            Tuple *unary = MakeUnary(0x510, (unsigned int)(void *)clt, ((IvTuple *)eax3)->field_10);
            unsigned short w = esi->field_20;
            *(unsigned short *)((char *)unary + 0x20) = w;
            sec = sec->field_14;
        }
    } else {
        Tuple *eax = f18->field_18;
        InsertAfter(((IvTuple *)eax)->field_18, (Tuple *)sec);
        IvTuple *esi = (IvTuple *)sec->field_34;
        Tuple *copy1 = Copy((Tuple *)esi, 0, (void *)ins, (Tuple *)sec);
        Tuple *eax2 = esi->field_10;
        Tuple *copy2 = Copy((Tuple *)ebx, 0, (void *)eax2, copy1);
        Tuple *clt = ChangeLeafType(copy2);
        MakeUnary(0x510, (unsigned int)(void *)clt, ((IvTuple *)sec->field_34)->field_10);
    }
}
