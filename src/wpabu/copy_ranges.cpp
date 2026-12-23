struct tagWPACONSTINFO {
    unsigned char kind;
    __int64 value;
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    tagWPACONSTINFO low, high;
    unsigned char condition, flags;
};
struct tagWPARANGEPARAMINFO {
    unsigned char index;
    tagWPARANGEDESC *ranges;
};
extern const unsigned char TupCCInverse[];
char *getmem(unsigned, unsigned);
unsigned char WpaEqualConditionConst(tagWPARANGEDESC *, tagWPACONSTINFO, tagWPACONSTINFO, unsigned char);

// @ 0x1019ce90 open 97% schedule: guarding the inner loop hoists the condition byte but spills the argument addresses; loading it inside the loop restores the frame but repeats the load.
void WpaBUCopyRanges(unsigned char index, tagWPARANGEPARAMINFO *info, tagWPARANGEDESC *ranges)
{
    tagWPARANGEDESC *head = info[index].ranges;
    for (; ranges; ranges = ranges->next) {
        tagWPARANGEDESC *p = head;
        while (p) {
            unsigned char cc = ranges->condition;
            // Both comparisons use the head, even as the cursor advances.
            if (WpaEqualConditionConst(head, ranges->low, ranges->high, cc) ||
                WpaEqualConditionConst(head, ranges->low, ranges->high, TupCCInverse[cc]))
                break;
            p = p->next;
        }
        if (!p) {
            tagWPARANGEDESC *copy = (tagWPARANGEDESC *)getmem(18, sizeof(tagWPARANGEDESC));
            *copy = *ranges;
            copy->next = head;
            head = copy;
        }
    }
    info[index].ranges = head;
}
