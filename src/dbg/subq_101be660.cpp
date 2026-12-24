// @ 0x101be660 forced frame align pad
// build: ltcg /EHs-c-
// std::make_pair for a symbol and its line ranges from dbg.obj. The std pieces are declared here as in the
// compiler's headers, with the pair constructors kept out of line so that they stay calls, as in the original;
// the whole-program link sees that neither reads its enable_if dummy.

struct tagSYMBOL;

namespace std {

template <class T> struct remove_reference { typedef T type; };
template <class T> struct remove_reference<T &> { typedef T type; };
template <class T> struct remove_reference<T &&> { typedef T type; };

template <class T> inline T &&forward(typename remove_reference<T>::type &_Arg)
{
    return static_cast<T &&>(_Arg);
}

template <class T> inline typename remove_reference<T>::type &&move(T &&_Arg)
{
    return static_cast<typename remove_reference<T>::type &&>(_Arg);
}

template <class T> class allocator {
};

template <class T, class A = allocator<T> > class vector {
public:
    vector(vector &&_Right);
    ~vector() { _Tidy(); }
protected:
    void _Tidy();
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
};

template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    template <class O1, class O2>
    pair(O1 &&_Val1, O2 &&_Val2, void ** = 0);
    template <class O1, class O2>
    pair(pair<O1, O2> &&_Right, void ** = 0);
};

template <class T1, class T2>
template <class O1, class O2>
__declspec(noinline)
pair<T1, T2>::pair(O1 &&_Val1, O2 &&_Val2, void **)
    : first(std::forward<O1>(_Val1)), second(std::forward<O2>(_Val2))
{
}

template <class T1, class T2>
template <class O1, class O2>
__declspec(noinline)
pair<T1, T2>::pair(pair<O1, O2> &&_Right, void **)
    : first(std::forward<O1>(_Right.first)), second(std::forward<O2>(_Right.second))
{
}

template <class T> struct _Unrefwrap { typedef typename remove_reference<T>::type type; };

template <class _Ty1, class _Ty2> inline
pair<typename _Unrefwrap<_Ty1>::type, typename _Unrefwrap<_Ty2>::type>
make_pair(_Ty1 &&_Val1, _Ty2 &&_Val2)
{
    typedef pair<typename _Unrefwrap<_Ty1>::type, typename _Unrefwrap<_Ty2>::type> _Mypair;
    return (_Mypair(std::forward<_Ty1>(_Val1), std::forward<_Ty2>(_Val2)));
}

} // namespace std

template std::pair<tagSYMBOL *, std::vector<unsigned long> >
    std::make_pair<tagSYMBOL *&, std::vector<unsigned long> >(
        tagSYMBOL *&, std::vector<unsigned long> &&);
