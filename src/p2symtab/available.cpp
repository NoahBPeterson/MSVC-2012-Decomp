class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
struct tagMOD;
struct Record {
    int kind;
    Record *next;
    unsigned long key;
};
struct initil { int kind; Record *first; };
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0[2];
    tagMOD *module;
    tagSYMBOL *segment;
    char field_10[0x10];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[2];
    initil *initializer;
    unsigned attributes;
    char field_3f[13];
    unsigned char segmentKind;
};
#pragma pack(pop)
tagSYMBOL *symlook(unsigned long, tagMOD *);
void CgMarkInstantiateAndPropagate(tagSYMBOL *, int);
void consider_initializer(tagSYMBOL *, tagMOD *);

// @ 0x100f1800 forced 0,2,3,5,16,17,6,7,8,9,15,4,19,20,10,11,1/12,13,14,18; shrinkwrap off; reg module ebx; reg p edi
int initializers_available(tagSYMBOL *s)
{
    if (s->flags & 0x400000) {
        CgMarkInstantiateAndPropagate(symlook(s->initializer->first->key, s->module), 0);
        return s->segment->segmentKind != 0x1d;
    }
    if (s->kind == 1 && (s->flags & 0x4000))
        consider_initializer(s, s->module);
    else {
        tagMOD *module = s->module;
        for (Record *p = s->initializer->first; p; p = p->next) {
            if (p->kind == 2 || p->kind == 0x12 || p->kind == 0x14 || p->kind == 0x1a) {
                tagSYMBOL *ref = symlook(p->key, module);
                if (ref->kind == 4 && (ref->attributes & 0x20000) &&
                    !(ref->attributes & 0x40000) && (!Ltcg.value || (s->attributes & 0x8000)))
                    return 0;
            }
        }
    }
    return 1;
}
