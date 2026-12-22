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

}
