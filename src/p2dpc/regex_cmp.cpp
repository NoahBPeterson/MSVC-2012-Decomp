// Character comparison functors used by the regular-expression matcher in p2dpc.obj.
namespace std {

template<class _Elem> class _Regex_traits {
public:
    char translate(char _Ch) const;
};

template<class _Elem> class regex_traits : public _Regex_traits<_Elem> {
};

template<class _Traits> class _Cmp_cs {
public:
    bool operator()(char _Left, char _Right);
};

template<class _Traits> class _Cmp_collate {
public:
    bool operator()(char _Left, char _Right);
    const _Traits &_Mytraits;
};

// @ 0x1022a980 exact
template<class _Traits>
bool _Cmp_cs<_Traits>::operator()(char _Left, char _Right)
{
    return _Left == _Right;
}

// @ 0x1022a950 exact
template<class _Traits>
bool _Cmp_collate<_Traits>::operator()(char _Left, char _Right)
{
    return _Mytraits.translate(_Left) == _Mytraits.translate(_Right);
}

template class _Cmp_cs<regex_traits<char> >;
template class _Cmp_collate<regex_traits<char> >;

}
