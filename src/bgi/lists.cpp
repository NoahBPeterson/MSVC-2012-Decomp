// _tag_NSYMLIST, tagSYMLIST and tagTUPLIST helpers.
// build: ltcg
#include "fleet/bgi_s028.h"

void InsertSymbol(_tag_NSYMLIST *list, tagSYMLIST *node);
void InsertSymbol(_tag_NSYMLIST *list, tagSYMBOL *sym);
void InsertSymbolTail(_tag_NSYMLIST *list, tagSYMBOL *sym);

// @ 0x101c78b0 exact
void InsertSymbol(_tag_NSYMLIST *list, tagSYMLIST *node)
{
    if (list->count == 0)
        list->tail = node;
    node->next = list->head;
    ++list->count;
    list->head = node;
}

// @ 0x101c7890 forced shrinkwrap off
void InsertSymbol(_tag_NSYMLIST *list, tagSYMBOL *sym)
{
    tagSYMLIST *node = (tagSYMLIST *)getmem(list->pool, 8);
    node->symbol = sym;
    InsertSymbol(list, node);
}

// @ 0x101c78d0 exact
void InsertSymbolTail(_tag_NSYMLIST *list, tagSYMBOL *sym)
{
    tagSYMLIST *node = (tagSYMLIST *)getmem(list->pool, 8);
    node->next = 0;
    node->symbol = sym;
    if (list->count > 0)
        list->tail->next = node;
    else
        list->head = node;
    ++list->count;
    list->tail = node;
}

// @ 0x101c6810 exact
int Contains(_tag_NSYMLIST *list, tagSYMBOL *sym)
{
    for (tagSYMLIST *p = list->head; p; p = p->next) {
        if (p->symbol == sym)
            return 1;
    }
    return 0;
}

// Keep the general list parameter when LTCG sees the constant list below.
int ListContainsSymbol(_tag_NSYMLIST *list, tagSYMBOL *sym)
{
    return Contains(list, sym);
}

// Keep Contains visible to the linker: the list and symbol survive its call.
// @ 0x101c5f40 exact
void CollectUnsafeGlobal(tagSYMBOL *sym)
{
    if (!GlobalIsUnsafeCandidate(sym))
        return;
    if (Contains(&g_103e7954, sym))
        return;
    InsertSymbol(&g_103e7954, sym);
    tagSYM *info = SSGetBESym(sym);
    if (!info || !info->sym)
        return;
    info->sym->field_3c = 1;
}

// @ 0x101c8720 exact
int IsInList(tagTUPLIST *list, Tuple *t)
{
    for (; list; list = list->next) {
        if (list->tuple == t)
            return 1;
    }
    return 0;
}

// @ 0x101c8980 exact
void MergeLists(_tag_NSYMLIST *dst, _tag_NSYMLIST *src)
{
    if (!dst->head)
        dst->head = src->head;
    else
        dst->tail->next = src->head;
    if (src->head) {
        dst->tail = src->tail;
        dst->count += src->count;
        src->count = 0;
        src->head = 0;
        src->tail = 0;
    }
}

// @ 0x101c5ec0 forced frame align pad; reg pool ecx
_tag_NSYMLIST *CloneList(_tag_NSYMLIST *src)
{
    _tag_NSYMLIST *dst = (_tag_NSYMLIST *)getmem(src->pool, 16);
    unsigned pool = src->pool;
    tagSYMLIST *p = src->head;
    dst->count = 0;
    dst->head = 0;
    dst->tail = 0;
    dst->pool = pool;
    while (p) {
        InsertSymbolTail(dst, p->symbol);
        p = p->next;
    }
    return dst;
}

// @ 0x101c8d00 forced frame align pad
_tag_NSYMLIST *ReverseList(_tag_NSYMLIST *src)
{
    _tag_NSYMLIST *dst = (_tag_NSYMLIST *)getmem(src->pool, 16);
    unsigned pool = src->pool;
    dst->count = 0;
    dst->head = 0;
    dst->tail = 0;
    dst->pool = pool;
    for (tagSYMLIST *p = src->head; p; p = p->next)
        InsertSymbol(dst, p->symbol);
    return dst;
}
