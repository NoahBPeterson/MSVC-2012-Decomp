// build: ltcg

struct tagFUNC;

struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;                 // 0x0c
};

struct tagWRAPRGN {
    char field_0[0x10];
    tagWRAPRGN *parent;              // 0x10
    char field_14[0x18];
    unsigned char field_2c;         // 0x2c
    unsigned char prologSize;       // 0x2d
    unsigned char slots;            // 0x2e
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;
    tagUWLIST *codes;               // 0x34
    char field_38[0x20];
    unsigned char flags;            // 0x58
};

struct UnwindOptions {
    char field_0[0x394];
    unsigned int flags;              // 0x394
};
extern __declspec(thread) UnwindOptions *tls_850;

// These two (0x10114df0 and 0x10254490) are here with their bodies because the original was linked as one program:
// c2 sees that neither changes edx, where w still is.
__declspec(noinline) int UWShouldEmitEpilogUnwind()
{
    return (tls_850->flags >> 29) & 1;
}

__declspec(noinline) tagWRAPRGN *__fastcall UWFindEmittedParent(tagWRAPRGN *r)
{
    r = r->parent;
    while (r) {
        if (!(r->flags & 8))
            return r;
        r = r->parent;
    }
    return 0;
}

tagUWLIST *__fastcall UWBuildEpilogUnwindOpList(tagFUNC *f, tagWRAPRGN *w,
                                                unsigned int &a, int &b, int &c);
tagUWLIST *__fastcall UWMakeEpilogUnwindOp(tagUWLIST *prev, unsigned char b, unsigned char a);
template <class T> T *__fastcall MscRevList(T *list);
extern template tagUWLIST *__fastcall MscRevList<tagUWLIST>(tagUWLIST *);

// @ 0x10114dd0 forced 0,1,2/3,8,9,4,5,6,7,12,13,14,23,24,15,16,17,18,19,20,21,22,10,11; frame align pad; counts entry=1000 fill; speed off; conv ?UWBuildEpilogUnwindOpList@@YIPAUtagUWLIST@@PAUtagFUNC@@PAUtagWRAPRGN@@AAIAAH3@Z dead=0; spill _c$1
int __fastcall UWBuildEpilogUnwindCodes(tagFUNC *f, tagWRAPRGN *w)
{
    if (!UWShouldEmitEpilogUnwind())
        return 0;
    if ((!w->parent || !UWFindEmittedParent(w)) && !w->codes)
        return 0;
    if (w->flags & 8)
        return 0;
    unsigned int a = 0;
    int b;
    int c;
    tagUWLIST *list = UWBuildEpilogUnwindOpList(f, w, a, b, c);
    if (c) {
        int nonEmpty = list != 0;
        unsigned int total = 0;
        int odd = 0;
        for (tagUWLIST *p = list; p; p = p->next)
            total += p->slots;
        if (!nonEmpty && !b) {
            w->field_2c = (unsigned char)((w->field_2c & 0xfa) | 2);
            return 0;
        }
        total++;
        if (total & 1) {
            odd = 1;
            total++;
        }
        if (w->slots + total > 0x100)
            return 0;
        w->field_2c = (unsigned char)((w->field_2c & 0xfa) | 2);
        list = MscRevList(list);
        if (odd)
            list = UWMakeEpilogUnwindOp(list, 0, 0);
        while (list) {
            tagUWLIST *next = list->next;
            list->next = w->codes;
            w->slots++;
            w->codes = list;
            list = next;
        }
        tagUWLIST *op = UWMakeEpilogUnwindOp(w->codes, (unsigned char)a, b == 1);
        op->slots = 1;
        w->slots++;
        w->codes = op;
    }
    return c;
}
