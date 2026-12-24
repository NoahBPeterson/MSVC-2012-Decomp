// std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::_Tidy from workqueue.obj.
// Hand-declared, as in src/imeta/subq_101f1f70.cpp: only what _Tidy touches, with the layout the
// original shows (_Map at +4, _Mapsize at +8).
extern "C" __declspec(dllimport) void __cdecl free(void *);
struct tagSYMBOL;
template<int Pool, class T> class UTCPoolAllocator;

namespace std {

template<class T, class Alloc> class deque {
public:
    bool empty() const;
    void pop_back();
protected:
    void _Tidy();
    void *_Myproxy;
    T **_Map;
    unsigned int _Mapsize;
    unsigned int _Myoff;
    unsigned int _Mysize;
};

}

// @ 0x100f2f40 forced 0,1,2,3,4,5,10,7,8,9,6; counts entry=1000 bi@5.0=0:0:0 fill; speed off; shrinkwrap off
void std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::_Tidy()
{   // free all storage
    while (!empty())
        pop_back();
    for (unsigned _Block = _Mapsize; 0 < _Block; )
        {   // free storage for a block
        if (_Map[--_Block] != 0)
            free(_Map[_Block]);
        }
    if (_Map != 0)
        free(_Map);
    _Mapsize = 0;
    _Map = 0;
}
