// @ 0x10187770 open 95% regalloc: with counts entry=1000000 fill, speed and shrinkwrap off, the second argument of Remove dropped, and func edi, next ebx, end eax forced, the instructions agree but for the reloads of the spilled end into eax: the original has them after the kind test and once after the region test; line weights for the tests at lines 24 to 35 move them but did not give that; the block order is not proven
// RgnDeadRegionElimination from rgn.obj: marks the regions that still own code,
// lets the region pass mark the dead ones, then drops their instructions and
// finally the regions themselves.

struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType();
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagREGION;
struct tagREGIONLIST;

class Tuple {
public:
    void *vtable;                   // +0x00
    Tuple *next;                    // +0x04
    int opcode;                     // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d
    unsigned char field_e;          // +0x0e
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;                   // +0x14
    Tuple *prev;                    // +0x18
    union { void *block; unsigned operandFlags; tagREGION *region; };  // +0x1c
    unsigned short line;            // +0x20
    unsigned short field_22;        // +0x22
    union { int field_24; tagSYM *sym; };   // +0x24
    union { int field_28; tagSYM *reg; };   // +0x28
    union { int field_2c; tagSYM *indirectSym; };  // +0x2c
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34

    void set_region(tagREGION *);
    static void Remove(Tuple *, int);
    static void RemoveLabel(Tuple *);
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *label;                   // +0x37
};
#pragma pack(pop)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // +0x1c
    Tuple *last;                    // +0x20
};

struct tagBLOCKS {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagREGIONLIST {
    tagREGION *region;
    tagREGIONLIST *next;
};

struct tagREGION {
    int field_0;
    int kind;
    Tuple *start;
    tagREGIONLIST *children;
    tagREGION *parent;
    char field_14[0xc];
    union { tagREGION *catchParent; void *finallyInfo; };
    int field_24;
    int field_28, field_2c, field_30;
    char field_34[0x10];
    unsigned flags;
    char field_48[0x14];
    unsigned state;                 // +0x5c
    tagREGION *replacement;         // +0x60
};

struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;              // +0x08
    char field_c[0x20];
    tagREGION *region;              // +0x2c
    tagREGIONLIST *regions;         // +0x30
    char field_34[0xb0];
    unsigned field_e4;              // +0xe4
};

typedef void (__fastcall *RegionVisitor)(tagREGION *);
void RgnPreOrderTraversal(tagREGION *, RegionVisitor);
void RgnKillDeadRegionsInList(tagREGIONLIST **);
void RgnDREHandleRegion(tagREGION *);
void RgnDeleteDeadRegions(tagREGION *);
void RgnMdOptimize(tagFUNC *);
unsigned long MapOpcode(unsigned long);

static __forceinline unsigned char IsInstr(Tuple *t)
{
    return t->flags & 1;
}

void __fastcall RgnDeadRegionElimination(tagFUNC *func)
{
    if (func->field_e4 & 0x80000)
        return;
    for (tagREGIONLIST *l = func->regions; l; l = l->next) {
        tagREGION *region = l->region;
        region->replacement = 0;
        region->state &= ~3u;
    }
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if ((t->flags & 1) && t->region)
            t->region->state |= 1;
    }
    func->region->state |= 1;
    for (tagREGIONLIST *l = func->regions; l; l = l->next) {
        if (l->region->kind == 7)
            l->region->state |= 1;
    }
    RgnPreOrderTraversal(func->region, RgnDREHandleRegion);

    Tuple *end = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        if (!IsInstr(t) && t->kind != 0x1a)
            continue;
        tagREGION *region = t->region;
        if (!region)
            continue;
        if (t->kind == 0x1a && region->replacement) {
            t->set_region(region->replacement);
        } else if (IsInstr(t) && (region->state & 2)) {
            Tuple::Remove(t, 0);
        } else if (IsInstr(t) && region->replacement) {
            tagREGION *replacement = region->replacement;
            if (t->opcode == 0x54f && (((tagSYM *)t->src->sym)->label->region == replacement || replacement->kind == 8))
                t->opcode = MapOpcode(0x103);
            else
                t->set_region(replacement);
        }
    }
    RgnMdOptimize(func);
    RgnPreOrderTraversal(func->region, RgnDeleteDeadRegions);
    RgnKillDeadRegionsInList(&func->regions);
}
