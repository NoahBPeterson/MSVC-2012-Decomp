// Can a loop be vectorised? The answer is 0, or the number of the reason for the diagnostic.
#include "statements_b163.h"


struct tagFUNC { char field_0[0xe8]; unsigned flags; };

int __fastcall sub_101e7ef0(tagFUNC *func, Tuple *loop);
void SbvSetBit(tagBV *, unsigned long);
bool __fastcall sub_101e80d0(tagSYM *sym, Tuple *loop);
bool __fastcall sub_101e8100(Tuple *t);
bool __fastcall sub_101e8150(Tuple *loop);

// @ 0x101e7ce0 forced conv ?sub_101e7ef0@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0; frame align on; reg t438 edx; order 16 2 < 1
int __fastcall sub_101e7ce0(tagFUNC *func, Tuple *loop, tagBV *written, Tuple **__restrict badInstr, Tuple **__restrict badLeaf, int *unroll)
{
    DoLoop *info = (DoLoop *)loop->field_3c;
    *badInstr = 0;
    *badLeaf = 0;
    if (info->field_4c)
        return 0x31;
    if (info->field_b2)
        return 0x2b;
    if (func->flags & 0x800000)
        return 0x32;
    if (!info->field_38 && !info->field_b1)
        return 0x36;
    if (*(Tuple *volatile *)&info->exit && Tuple::FindNextInstr(info->exit))
        return 0x30;
    if (!sub_101e8100(info->iv))
        return 0x33;
    if (sub_101e8150(loop))
        return 0x2e;
    if (!sub_101e8100(LoopOf(loop)->lower))
        return 0x34;
    if (LoopOf(loop)->field_b1 && !sub_101e8100(LoopOf(loop)->stride))
        return 0x34;
    if (!LoopOf(loop)->field_b1 && !sub_101e8100(LoopOf(loop)->upper))
        return 0x34;
    int reason = sub_101e7ef0(func, loop);
    info = (DoLoop *)loop->field_3c;
    if (info->field_45) {
        if (reason && !info->field_4f)
            return reason;
        *unroll = info->field_48;
    } else {
        if (reason)
            return reason;
        double count = info->field_c8;
        double ratio = count / (info->field_d0 + 0.1);
        __assume(info != 0);       // keeps the quotient ahead of the first test
        if (count < 2000000.0 || ratio < 50.0)
            return 0x35;
        *unroll = 0;
    }
    if (info->field_b1)
        return 0;
    tagBLOCK *end = BlockOf(loop->next);
    for (tagBLOCK *stmt = BlockOf(info->body); stmt && stmt != end; stmt = stmt->next) {
        for (Tuple *t = stmt->first->next; t != stmt->last; t = t->next) {
            if ((t->flags & TUPLE_IS_INSTR) && t->kind != 0x1f && t->opcode != 0x529) {
                for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                    if (leaf->kind == 2) {
                        if (!sub_101e80d0(leaf->sym, loop)) {
                            *badInstr = t;
                            *badLeaf = leaf;
                            return 0x2d;
                        }
                        SbvSetBit(written, ((tagSYM *)leaf->sym->base)->number);
                    }
                }
            }
        }
    }
    return 0;
}
