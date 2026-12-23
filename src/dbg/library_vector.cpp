// Small std::vector helper functions from <vector>.
namespace std {

template<class T> struct _Simple_types {
    typedef T value_type;
};

template<class T> class _Vector_val {
public:
    typedef typename T::value_type value_type;
    value_type *_Myfirst;
};

template<class T> class _Vector_const_iterator {
public:
    typename T::value_type *_Ptr;
    bool operator<(const _Vector_const_iterator &_Right) const;
};

// @ 0x101be750 exact
template<class T>
bool _Vector_const_iterator<T>::operator<(const _Vector_const_iterator &_Right) const
{
    return _Ptr < _Right._Ptr;
}

template class _Vector_const_iterator<_Vector_val<_Simple_types<unsigned long>>>;

template<class T> class _Vector_iterator {
public:
    typename T::value_type *_Ptr;
};

template<class RanIt> class move_iterator {
public:
    typedef RanIt iterator_type;
    template<class _RanIt2>
    bool _Equal(const move_iterator<_RanIt2> &_Right) const;
protected:
    iterator_type current;
};

template<class RanIt1, class RanIt2> inline
bool operator==(const move_iterator<RanIt1> &_Left, const move_iterator<RanIt2> &_Right)
{
    return _Left._Equal(_Right);
}

// @ 0x101bdf10 exact
template<class RanIt1, class RanIt2> inline
bool operator!=(const move_iterator<RanIt1> &_Left, const move_iterator<RanIt2> &_Right)
{
    return !(_Left == _Right);
}

typedef _Vector_iterator<_Vector_val<_Simple_types<unsigned long> > > VI;
template bool operator!=<VI, VI>(const move_iterator<VI> &, const move_iterator<VI> &);

}
