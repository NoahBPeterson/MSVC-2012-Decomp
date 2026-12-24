// For a wrapped interval (a >= b), a definition before b or after a qualifies.
// Only definitions in b's block count. Neither endpoint is included.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};

extern __declspec(thread) unsigned *tls_f650;       // tuple -> block number

// @ 0x100ca070 forced 0,10,11,1,2,9,13,14,3,4,5,6,12,7,8~
int NColInterveningDef(unsigned a, unsigned b, tagNCOLTUPNUMLIST *list)
{
    unsigned block = tls_f650[b];
    for (; list; list = list->next) {
        unsigned num = list->num;
        if (num == a || tls_f650[num] != block)
            continue;
        if (num < b ? (a < num || a >= b) : (a >= b && a < num))
            return 1;
    }
    return 0;
}
