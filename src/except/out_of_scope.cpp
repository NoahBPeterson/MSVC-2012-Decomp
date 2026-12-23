// Marks the try scopes a jump leaves and records its target with the outermost one, or unwinds locally when it leaves a __finally.
class Tuple {
public:
    char field_0[0x2c];
    int field_2c;
};
struct tagFUNC;
struct tagLABELLIST {
    tagLABELLIST *next;
    int label;
};
struct tagSEHINFO {
    int field_0;
    int kind;
    int field_8;
    int level;          // 0xc
    int field_10;
    int parent;         // 0x14
    char field_18[0x28];
    int flags;          // 0x40
    char field_44[0x60];
    tagLABELLIST *targets;      // 0xa4
};
extern __declspec(thread) tagSEHINFO *tls_dbf4;
extern __declspec(thread) int tls_dd48;
tagSEHINFO *current_try();
tagSEHINFO *find_ti(tagSEHINFO *, int);
Tuple *iv_local_unwind(int, Tuple *, Tuple *);
char *getmem(unsigned, unsigned);
// @ 0x101a1800 forced 0,1,16,17,2/3,4,5,6,7,8,9,10,11,12,13,14,15; conv ?iv_local_unwind@@YIPAVTuple@@HPAV1@0@Z dead=0; frame align pad
Tuple *out_of_scope(tagFUNC *func, Tuple *t, int level, Tuple *target)
{
    tagSEHINFO *outer = 0;
    tagSEHINFO *cur = current_try();
    if (!cur || cur->level == level)
        return 0;
    for (tagSEHINFO *s = cur; s && s->level > level; s = find_ti(tls_dbf4, s->parent)) {
        if (!(s->flags & 8) && s->kind == 2) {
            outer = s;
            s->flags |= 2;
        }
    }
    if (outer) {
        tagLABELLIST *node = (tagLABELLIST *)getmem(8, 8);
        node->next = outer->targets;
        node->label = target->field_2c;
        outer->targets = node;
    }
    for (tagSEHINFO *s = cur; s->level != level; s = find_ti(tls_dbf4, s->parent)) {
        if (s->kind == 2)
            return iv_local_unwind(0, t, target);
        if (s->parent == tls_dd48)
            break;
    }
    return 0;
}
