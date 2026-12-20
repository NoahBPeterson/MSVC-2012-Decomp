// build: ltcg /Ob1
#include "vect.h"

class DataDependence {
    static Coefficient *DD_SortCoefficientList(Coefficient *);
public:
    static int DD_DeriveDoLoopLevelFromIv(Tuple *);
};

// Keep the level lookup visible so LTCG knows which registers it preserves (same as analyze.cpp).
int DataDependence::DD_DeriveDoLoopLevelFromIv(Tuple *iv)
{
    Tuple *loop = iv->prev;
    if (loop->opcode != 0x556)
        loop = loop->prev;
    return ((VectInfo *)loop->field_3c)->level;
}

// Selection sort by loop level: repeatedly move the coefficient with the deepest level to the front of the result.
// @ 0x100ed040 layout
Coefficient *DataDependence::DD_SortCoefficientList(Coefficient *head)
{
    Coefficient *sorted = 0;
    while (head) {
        Coefficient *prev = 0, *before = 0;
        Coefficient *c = head, *largest = head;
        int largestLevel = !head->iv ? 0 : DD_DeriveDoLoopLevelFromIv(head->iv);
        for (; c; c = c->next) {
            int level = !c->iv ? 0 : DD_DeriveDoLoopLevelFromIv(c->iv);
            if (level > largestLevel) {
                largest = c;
                before = prev;
                largestLevel = level;
            }
            prev = c;
        }
        if (before)
            before->next = largest->next;
        else
            head = head->next;
        largest->next = sorted;
        sorted = largest;
    }
    return sorted;
}
