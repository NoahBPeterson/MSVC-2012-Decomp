// build: ltcg
// Vectoriser: is there anything in a loop that keeps its length from being computed before it runs?
struct tagBLOCK;
struct LoopInfo;

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    char field_10[0x18];
    tagBLOCK *block;                // 0x28
    char field_2c[0x10];
    LoopInfo *loop;                 // 0x3c
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *start;                   // 0x1c
    Tuple *end;                     // 0x20
};

struct Coefficient {
    Coefficient *next;
    Tuple *iv;
};

struct LoopInfo {
    char field_0[0x24];
    Tuple *first;                   // 0x24
    char field_28[0x80];
    Coefficient *lowerCoefficients; // 0xa8
    Coefficient *upperCoefficients; // 0xac
};

bool VNF_IsTriangularLoop(Tuple *);

// Is there a call or a triangular loop in the loop's blocks?
// @ 0x101e8a90 exact
bool sub_101e8a90(Tuple *loop)
{
    tagBLOCK *end = loop->next->block;
    for (tagBLOCK *b = loop->loop->first->block; b && b != end; b = b->next) {
        for (Tuple *t = b->start->next; t != b->end; t = t->next) {
            if (t->flags & 1) {
                if (t->kind == 0xe)
                    return true;
                if (t->kind == 0x1f && VNF_IsTriangularLoop(t))
                    return true;
            }
        }
    }
    return false;
}

// The callee's body (its marker is in vect_vnf/loops.cpp): the link sees that it leaves edx alone.
bool VNF_IsTriangularLoop(Tuple *t)
{
    LoopInfo *info = t->loop;
    Coefficient *c;
    for (c = info->lowerCoefficients; c; c = c->next) {
        if (c->iv)
            return true;
    }
    for (c = info->upperCoefficients; c; c = c->next) {
        if (c->iv)
            return true;
    }
    return false;
}
