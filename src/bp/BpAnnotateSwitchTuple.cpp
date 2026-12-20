struct SwitchKey {
    char field_0[0x28];
    int value;
};
struct SwitchCount {
    char field_0[0x30];
    int lo;
    int hi;
    char field_38[0x18];
};
struct CaseCount {
    int lo;
    int hi;
    char field_8[0x18];
};
struct CaseEntry {
    CaseEntry *next;
    char field_4[8];
    int key;
    char field_10[0x18];
    int lo;
    int hi;
};
struct SwitchSucc;
struct SwitchTarget {
    char field_0[0x28];
    int key;
};
struct SwitchSucc {
    char field_0[4];
    SwitchSucc *next;
    char field_8[0x10];
    SwitchTarget *target;
    char field_1c[4];
    CaseCount *counts;
};
struct tagBLOCK {
    char field_0[0xc];
    CaseEntry *cases;
};
class Tuple {
public:
    char field_0[0x28];
    SwitchCount *info;
    char field_2c[0x10];
    SwitchTarget *selector;
    SwitchSucc *succs;
};
char *getmem(unsigned pool, unsigned size);

// Copies the profile counts of a switch's cases onto the tuple and its successors.
// @ 0x10191e30 layout
void BpAnnotateSwitchTuple(Tuple *t, tagBLOCK *block)
{
    if (t->selector) {
        for (CaseEntry *c = block->cases; c; c = c->next) {
            if (c->key == t->selector->key) {
                if (!t->info)
                    t->info = (SwitchCount *)getmem(0, sizeof(SwitchCount));
                SwitchCount *info = t->info;
                info->lo = c->lo;
                info->hi = c->hi;
            }
        }
    }
    for (SwitchSucc *s = t->succs; s; s = s->next) {
        for (CaseEntry *c = block->cases; c; c = c->next) {
            if (c->key == s->target->key) {
                if (!s->counts)
                    s->counts = (CaseCount *)getmem(0, sizeof(CaseCount));
                CaseCount *cc = s->counts;
                cc->lo = c->lo;
                cc->hi = c->hi;
            }
        }
    }
}
