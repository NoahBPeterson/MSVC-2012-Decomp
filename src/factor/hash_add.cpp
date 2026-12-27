#include "context.h"
struct FactorInfo;
class Tuple {
public:
    char field_0[0x14];
    FactorInfo *info;
    union {
        unsigned hash;
        struct { unsigned short field_18; unsigned char cost; };
    };
    static int CmpInstrs(Tuple *, Tuple *);
};
struct FactorInfo {
    FactorInfo *next;
    Tuple *expr;
    int uses, cost;
};
char *getmem(unsigned, unsigned);

// @ 0x10189aa0 forced 0,5,6,1,2,3,4
void FactHashAdd(Tuple *expr)
{
    unsigned bucket = ((expr->hash >> 8) ^ expr->hash) & 15;
    FactorInfo *p = ((FactorInfo **)tlsContext.tls_dc00)[bucket];
    while (p && Tuple::CmpInstrs(expr, p->expr))
        p = p->next;
    if (p) {
        ++p->uses;
    } else {
        p = (FactorInfo *)getmem(8, sizeof(FactorInfo));
        p->uses = 1;
        p->cost = expr->cost + 1;
        p->expr = expr;
        p->next = ((FactorInfo **)tlsContext.tls_dc00)[bucket];
        ((FactorInfo **)tlsContext.tls_dc00)[bucket] = p;
    }
    expr->info = p;
}
