// Whether any inline assembly block of the function branches to a label outside it or touches what the optimizer cannot follow.
#include "accessors.h"
CHECKED_READ(next)
struct tagSYMBOL;
struct tagSWITCHINFO {
    char field_0[0x47];
    unsigned char flags;
};
struct tagSEGINFO {
    char field_0[8];
    unsigned char kind;
};
class Tuple;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char storage;
    char field_35[2];
    Tuple *label;
};
#pragma pack(pop)
class Tuple {
public:
    int field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    Tuple *target;
    char field_14[0x10];
    tagSYMBOL *symbol;
    int field_28;
    union { tagSWITCHINFO *info; tagSEGINFO *seg; };
    Tuple *src;
    int field_34;
    int field_38;
    Tuple *list;
    static int HasBranchLabel(Tuple *);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    int field_0;
    int field_4;
    tagBLOCK **blocks;
};
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    return kind == wanted;
}
CHECKED_READ(kind)
// @ 0x101d5590 exact
int MscCheckAsm(tagFUNC *f)
{
    int result = 0;
    for (Tuple *t = f->blocks[0]->first; t; t = t->next) {
        if (Read_kind(t) != 0x15 || t->opcode != 0x555)
            continue;
        for (Tuple *u = t->list; u; u = u->next) {
            if (u->kind == 0x11) {
                if (Read_kind(u->src) != 4)
                    result = 1;
                else if (Tuple::HasBranchLabel(u)) {
                    Tuple *l = t->list;
                    if (!l)
                        result = 1;
                    else {
                        Tuple *label = u->src->symbol->label;
                        for (; l; l = Read_next(l))
                            if (l == label)
                                break;
                        if (!l)
                            result = 1;
                    }
                }
            } else if (u->kind == 0x1a) {
                for (Tuple *c = u->src; c; c = c->next) {
                    Tuple *l;
                    for (l = t->list; l; l = l->next)
                        if (l == c->target)
                            break;
                    if (!l) {
                        result = 1;
                        break;
                    }
                }
                if (u->info->flags & 1) {
                    result = 1;
                    break;
                }
            } else if (u->flags & 1) {
                for (Tuple *s = u->src; s; s = s->next) {
                    if (s->kind == 5 ? s->seg && s->seg->kind == 0xb : s->kind == 4 && s->symbol && s->symbol->storage == 3) {
                        result = 1;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
