struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct tagMOD {
    char field_0[0x24];
    tagSYMLIST *initializers;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    tagSYMBOL *segment;
    char field_10[0x10];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[0x27];
    unsigned char initFlags;
};
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) tagSYMLIST *tls_3b8;
tagSYMBOL *SsrAddInitializerSeg(tagSYMBOL *);
tagSYMBOL *SsrInitGetFirstSymbolic(tagSYMBOL *);
template<class T> T *MscListNew(int, T **);
template<class T> T *MscListGetTail(T *);

// @ 0x100f4820 forced 0,1,2,3,4,5,7,14,15,16,6,8,9,10,11,12,13; shrinkwrap off
void SsrAddInitializerSyms(tagSYMBOL *sym)
{
    if (sym->module != tls_850 || sym->kind != 1 || !(sym->flags & 0x400000))
        return;
    if (!(sym->flags & 0x20))
        SsrAddInitializerSeg(sym->segment);
    tagSYMLIST *node = MscListNew(31, &tls_3b8);
    node->symbol = sym;
    if (!tls_850->initializers) {
        tls_850->initializers = node;
        return;
    }
    tagSYMLIST *tail;
    if (SsrInitGetFirstSymbolic(sym)->initFlags & 1) {
        tagSYMLIST **link = &tls_850->initializers;
        while (*link) {
            tail = *link;
            if (!(SsrInitGetFirstSymbolic(tail->symbol)->initFlags & 1)) {
                node->next = tail;
                *link = node;
                return;
            }
            link = &(*link)->next;
        }
    } else
        tail = MscListGetTail(tls_850->initializers);
    node->next = tail->next;
    tail->next = node;
}
