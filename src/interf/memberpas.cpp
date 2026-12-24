// build: /O2 /Oy-
// Resolve extended indices before checking membership in a points-at set.
struct tagSYM;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct Symbol {
    char pad_0[0x20];
    unsigned flags;
};
struct tagSYM {
    char pad_0[4];
    Symbol *symbol;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[0x28];
    tagPAS *members;
};
struct Extended {
    unsigned index;
    char pad_4[0xc];
};
struct ThreadState {
    char pad_0[0xebf0];
    tagPAS **symbols;
    char pad_ebf4[0x28];
    Extended *extended;
    char pad_ec20[0x10];
    tagSYM *first;
    tagSYM *second;
    char pad_ec38[0x10];
    unsigned count;
    char pad_ec4c[0x14];
    unsigned lower;
};
extern __declspec(thread) ThreadState tls_0;

// @ 0x100de090 forced 0,1,2,3,9,10~,29,4,5,6,7,8,19,20,21,22,23,24,25,30,31,13,14,15,16,17,18,28~,11,12,34,32,33~,27,26,37,41,38,39,40~,35,36; counts entry=18892600 fill L2#1=18829900/62700 L5#1=10288200/8541700 L11#1=3519900/8162000 L13#1=1919600/1600300 L14#1=1164400/1800700 L15#1=629000/1171700 L16#1=767600/2908900 L17#1=2504800/404100 L19#1=597200/31800 L24#1=995100/500500 L31#1=1129400/168300 L33#1=3700/1126200 L33#2=130400/995800 L34#1=208600/1207500 L35#1=171400/1036100 L35#2=416600/619500 L38#1=114300/51200 v@1=1:5850300,2:11600000,4:81900,6:1254500,8:43200 vflags@1=2; reg _index$1 esi
int __fastcall ItfIsMemberOfPas(tagSYM *sym, unsigned index)
{
    if (index == 1)
        return 1;
    tagSYM *s = sym->base;
    if (index >= *(volatile unsigned *)&tls_0.count)
        // read again below: the original has the count in memory twice
        index = tls_0.extended[index - tls_0.count].index;
    switch (s->kind) {
    case 4:
    case 5:
        if (!(s->flags & 2))
            return 0;
        if (s->flags & 4) {
            for (tagPAS *p = tls_0.symbols[index]; p; p = p->next) {
                if (p->sym->kind == 12) {
                    for (tagPAS *m = p->sym->members; m; m = m->next)
                        if (m->sym == s)
                            return 1;
                } else if (p->sym == s) {
                    return 1;
                }
            }
        } else if (index >= tls_0.lower) {
            for (tagPAS *p = tls_0.symbols[index]; p; p = p->next)
                if (p->sym == s)
                    return 1;
        }
        break;
    case 7:
    case 8:
        if ((s->flags & 4) && !(s->flags & 2))
            return 0;
        if (!s->symbol || (s->symbol->flags & 0x2000)) {
            for (tagPAS *p = tls_0.symbols[index]; p; p = p->next)
                if (p->sym == s || p->sym == tls_0.first)
                    return 1;
        } else {
            for (tagPAS *p = tls_0.symbols[index]; p; p = p->next)
                if (p->sym == s || p->sym == tls_0.second)
                    return 1;
        }
        break;
    }
    return 0;
}
