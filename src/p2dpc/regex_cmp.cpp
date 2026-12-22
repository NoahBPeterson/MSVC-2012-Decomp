// std::_Cmp_cs comparison used by the regular-expression matcher in p2dpc.obj.
namespace std {

template<class _Traits> class regex_traits;

template<class _Traits> class _Cmp_cs {
public:
    bool operator()(char _Left, char _Right);
};

// @ 0x1022a980 exact
template<class _Traits>
bool _Cmp_cs<_Traits>::operator()(char _Left, char _Right)
{
    return _Left == _Right;
}

template class _Cmp_cs<regex_traits<char> >;

}
