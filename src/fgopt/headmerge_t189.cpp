// Common-head merging of flow-graph blocks (fgopt.obj).
#include "decls.h"

// @ 0x10177ff0 open 57% other: full 788-byte body present (a state machine); instruction selection, register
// allocation and the profile's block order differ byte for byte
int __fastcall FgDoCommonHeadMerge(tagFUNC *f, Tuple *a, Tuple *b)
{
    int canShrink = (MdmCanShrinkWrap(f) != 0 && *(int *)((char *)f + 0xac) != 0);
    int result = 0, stage = 0, mode = 0, side = 0;
    Tuple *pa = a, *pb = b, *na, *nb, *tmp = nullptr;
    tagSYMBOL *label = nullptr;
    int count = 0;

    if ((int)a->opcode <= 0 || (int)a->opcode >= 0x4f5 ||
        (int)b->opcode <= 0 || (int)b->opcode >= 0x4f5)
        return 0;

    for (;;) {
        switch (stage) {
        case 0:
            na = (Tuple *)((char *)pa + 0x18);
            nb = (Tuple *)((char *)pb + 0x18);
            if (na->kind == 0x1a || nb->kind == 0x1a) { stage = 6; break; }
            if (na == b || nb == a) { stage = 18; break; }
            stage = 1;
            break;
        case 1:
            if (side) { stage = 2; break; }
            if (na->kind == 0xe || na->kind == 0x11) { mode = 1; stage = 2; break; }
            stage = 2;
            break;
        case 2:
            if (!FgMdInstrsMatch(na, nb)) { stage = 3; break; }
            stage = 4;
            break;
        case 3:
            if (!canShrink) {
                FgMergeInterferenceInfo((Tuple *)((char *)a + 0x18), (Tuple *)((char *)b + 0x18),
                                        (Tuple *)f, (Tuple *)((char *)f + 0x18), 0);
                label = newlabel();
                tmp = Tuple::MakeLabel(label);
                Tuple::InsertBefore((Tuple *)((char *)a + 0x18), tmp);
                Tuple::MoveRangeBefore(tmp, (Tuple *)((char *)b + 0x18), (Tuple *)((char *)b + 0x18));
                Tuple::RemoveRange(a, (Tuple *)((char *)a + 0x18));
                Tuple::ReplaceBranchTarget(a, tmp, 0);
                Tuple::ReplaceBranchTarget(b, tmp, 0);
                result = 1;
            }
            stage = 18;
            break;
        case 4:
            sub_10178a20();
            stage = 5;
            break;
        case 5:
            if (mode) {
                FgRelocateLabelsForMerge(pa, pb, a, b, 1, 0);
                FgRemoveDeadRelocatedLabels();
            }
            stage = 18;
            break;
        case 6:
            if (na->kind == 0x1a) { side = 1; }
            else { side = 2; }
            stage = 7;
            break;
        case 7:
            if (side == 1) {
                if (na->kind == 0x1a && na->opcode != 0x54d) {
                    pa = pa->next; count++; stage = 0; break;
                }
            } else {
                if (nb->kind == 0x1a && nb->opcode != 0x54d) {
                    pb = pb->next; stage = 0; break;
                }
            }
            stage = 8;
            break;
        case 8:
            if (!Tuple::HasBranchLabel(pa)) { stage = 18; break; }
            PogoFgFixMerge(pa, pb, a, b, (Tuple *)f);
            stage = 18;
            break;
        case 18:
            if (!Tuple::FindAnAdjacentLabel(a))
                PogoOptExtendCodesegAfterTuple(a);
            (void)count;
            (void)canShrink;
            return result;
        default:
            stage = 18;
            break;
        }
    }
}
