// build: ltcg
// OptDbg::CDbgInfoGenerator::GenLocBlkWorkList (optdbg.obj): builds the work list of lexical blocks,
// one entry per inline frame, nested under the entry of the frame that inlined it.
// The list members carry the library's names; the original calls them. The body of _Insert below is a
// stand-in, simpler than the library's: it is only here so that the link sees that it keeps no address.
template <int Pool, class T> class UTCPoolAllocator;
struct InlinedFrame {
    InlinedFrame *outer;           // 0x00
};
struct tagLOCBLK {
    void *sym;                     // 0x00
    void *syms;                    // 0x04
    int field_8;                   // 0x08
    tagLOCBLK *nextBlock;          // 0x0c
    InlinedFrame *frame;           // 0x10
};
struct tagFUNC {
    char field_0[0x28];
    tagLOCBLK *blocks;             // 0x28
};
char *__fastcall getmem(unsigned pool, unsigned size);

namespace std {
struct _Iterator_base0 {};
template <class _Ty> struct _List_simple_types { typedef _Ty value_type; };
template <class _Ty, class _Voidptr> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};
template <class _Val_types> class _List_val {
public:
    typedef _List_node<typename _Val_types::value_type, void *> *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;
};
template <class _Mylist, class _Base = _Iterator_base0> class _List_unchecked_const_iterator {
public:
    explicit _List_unchecked_const_iterator(typename _Mylist::_Nodeptr _Pnode) : _Ptr(_Pnode) {}
    typename _Mylist::_Nodeptr _Ptr;
};
template <class _Ty, class _Alloc> class list : public _List_val<_List_simple_types<_Ty> > {
public:
    typedef _List_unchecked_const_iterator<_List_val<_List_simple_types<_Ty> >, _Iterator_base0> _Unchecked_const_iterator;
    void clear();
    template <class _V0_t> __declspec(noinline) void _Insert(_Unchecked_const_iterator _Where, _V0_t &&_Val)
    {
        typename _List_val<_List_simple_types<_Ty> >::_Nodeptr _Pnode = _Where._Ptr;
        typename _List_val<_List_simple_types<_Ty> >::_Nodeptr _Newnode =
            (typename _List_val<_List_simple_types<_Ty> >::_Nodeptr)getmem(8, sizeof(*_Newnode));
        _Newnode->_Next = _Pnode;
        _Newnode->_Prev = _Pnode->_Prev;
        _Newnode->_Myval = _Val;
        ++this->_Mysize;
        _Pnode->_Prev = _Newnode;
        _Newnode->_Prev->_Next = _Newnode;
    }
    void push_front(const _Ty &_Val) { _Insert(_Unchecked_const_iterator(this->_Myhead->_Next), _Val); }
};
}

namespace OptDbg {

class CDbgInfoGenerator {
public:
    struct LocBlkList {
        tagLOCBLK *head;           // 0x00
        LocBlkList *next;          // 0x04
        LocBlkList *parent;        // 0x08
        LocBlkList *child;         // 0x0c: the entries of the frames inlined here
    };
    virtual void CollectBinaryAnnotation();
    void *syms;                    // 0x04
    char field_8[0xc];
    tagFUNC *func;                 // 0x14
    char field_18[0xc];
    std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> > frames; // 0x24
protected:
    void MergeSymList(tagLOCBLK *blk, LocBlkList *list);
    LocBlkList *ScanWorkListForInlineFrame(LocBlkList *list);
    LocBlkList *GenLocBlkWorkList();
};

// @ 0x101dbfa0 forced frame align pad; reg _this$1 ecx; reg _frame$1 edx; headmerge L45#1 off
CDbgInfoGenerator::LocBlkList *CDbgInfoGenerator::GenLocBlkWorkList()
{
    LocBlkList *list = 0;
    LocBlkList *last = 0;          // the last entry of the outermost level
    LocBlkList *cur = 0;
    for (tagLOCBLK *blk = func->blocks; blk; blk = blk->nextBlock) {
        if (!blk->syms && !blk->frame)
            continue;
        InlinedFrame *frame = blk->frame;
        if (cur && cur->head->frame == frame) {
            MergeSymList(blk, cur);
        } else if (!frame) {
            if (!last) {
                list = (LocBlkList *)getmem(8, sizeof(LocBlkList));
                last = list;
                list->next = 0;
                list->child = 0;
                list->parent = 0;
                list->head = blk;
            } else if (list->head->frame) {
                LocBlkList *entry = (LocBlkList *)getmem(8, sizeof(LocBlkList));
                entry->child = 0;
                entry->parent = 0;
                entry->next = list;
                entry->head = blk;
                list = entry;
            } else
                MergeSymList(blk, list);
            cur = list;
        } else {
            InlinedFrame *outer = frame->outer;
            if (!outer) {
                for (cur = list; cur; cur = cur->next)
                    if (cur->head->frame == frame)
                        break;
                if (cur)
                    MergeSymList(blk, cur);
                else {
                    cur = (LocBlkList *)getmem(8, sizeof(LocBlkList));
                    LocBlkList *prev = last;
                    cur->next = 0;
                    cur->child = 0;
                    cur->parent = 0;
                    cur->head = blk;
                    last = cur;
                    if (!prev)
                        list = cur;
                    else
                        prev->next = cur;
                }
            } else {
                LocBlkList *parent;
                if (cur && cur->head->frame == outer)
                    parent = cur;
                else {
                    InlinedFrame *value = outer;
                    std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> > *pending = &frames;
                    pending->clear();
                    InlinedFrame *f = outer;
                    pending->push_front(value);
                    // volatile: the original reads outer once for the test and again for the step
                    while (*(InlinedFrame *volatile *)&f->outer) {
                        f = f->outer;
                        value = f;
                        pending->push_front(value);
                    }
                    parent = ScanWorkListForInlineFrame(list);
                }
                LocBlkList *prev = 0;
                for (cur = parent->child; cur; cur = cur->next) {
                    if (cur->head->frame == frame)
                        break;
                    prev = cur;
                }
                if (cur)
                    MergeSymList(blk, cur);
                else {
                    cur = (LocBlkList *)getmem(8, sizeof(LocBlkList));
                    cur->next = 0;
                    cur->child = 0;
                    cur->head = blk;
                    cur->parent = parent;
                    if (prev)
                        prev->next = cur;
                    else
                        parent->child = cur;
                }
            }
        }
    }
    return list;
}

} // namespace OptDbg
