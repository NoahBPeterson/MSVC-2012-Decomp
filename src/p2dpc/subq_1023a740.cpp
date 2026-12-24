// @ 0x1023a740 forced frame align pad; speed off; counts entry=0 fill; reg s609 eax; reg _Found al

// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::_Skip
// Hand-declared <regex> scaffolding: the calls the original keeps out of line stay
// extern declarations (no body to inline).

namespace std {

// --- constants (values from the VC11 <regex> header)
enum _Meta_type
{
    _Meta_nl = '\n'
};

namespace regex_constants {

enum syntax_option_type
{
    ECMAScript = 0x01,
    collate = 0x0800
};

enum match_flag_type
{
    match_not_bol = 0x0001,
    match_not_eol = 0x0002,
    _Match_partial = 0x0080
};

}

enum _Node_flags
{
    _Fl_none = 0x00,
    _Fl_negate = 0x01
};

enum _Node_type
{
    _N_none, _N_nop, _N_bol, _N_eol, _N_wbound, _N_dot, _N_str, _N_class,
    _N_group, _N_end_group, _N_assert, _N_neg_assert, _N_end_assert,
    _N_capture, _N_end_capture, _N_back, _N_if, _N_endif, _N_rep,
    _N_end_rep, _N_begin, _N_end
};

class _Node_base
{
public:
    char _pad0[4];          // vfptr in the real class
    _Node_type _Kind;
    _Node_flags _Flags;
    _Node_base *_Next;
    _Node_base *_Prev;
};

template<class _Elem>
struct _Buf
{
    __forceinline int _Size() const
        {   // return number of characters held in buffer
        return (_Nchrs);
        }

    __forceinline const _Elem *_Str() const
        {   // return pointer to first character
        return (_Chrs);
        }

    unsigned int _Sz;
    unsigned int _Nchrs;
    _Elem *_Chrs;
};

template<class _Elem>
struct _Sequence
{
    unsigned int _Sz;
    _Buf<_Elem> _Data;
    _Sequence *_Next;
};

struct _Bitmap
{
    bool _Find(unsigned int) const;
    unsigned char _Chrs[32];
};

template<class _Elem>
class _Regex_traits
{
public:
    typedef short char_class_type;

    _Elem translate(_Elem) const;
    bool isctype(_Elem, char_class_type) const;
};

template<class _Elem>
class regex_traits
    : public _Regex_traits<_Elem>
{
};

template<class _Elem>
class _Node_str
    : public _Node_base
{
public:
    _Buf<_Elem> _Data;
};

template<class _Elem, class _RxTraits>
class _Node_class
    : public _Node_base
{
public:
    _Sequence<_Elem> *_Coll;
    _Bitmap *_Small;
    _Buf<_Elem> *_Large;
    _Buf<_Elem> *_Ranges;
    typename _RxTraits::char_class_type _Classes;
    _Sequence<_Elem> *_Equiv;
};

class _Node_if
    : public _Node_base
{
public:
    _Node_base *_Endif;
    _Node_if *_Child;
};

// --- helpers the original calls out of line: declared, never defined here
template<class _BidIt, class _Elem>
_BidIt _Lookup_coll(_BidIt, _BidIt, const _Sequence<_Elem> *);

template<class _Elem>
bool _Lookup_range(_Elem, const _Buf<_Elem> *);

template<class _Elem, class _RxTraits>
bool _Lookup_equiv(_Elem, const _Sequence<_Elem> *, const _RxTraits &);

template<class _BidIt1, class _BidIt2, class _RxTraits>
_BidIt1 _Compare(_BidIt1, _BidIt1, _BidIt2, _BidIt2, const _RxTraits &,
    regex_constants::syntax_option_type, bool);

template<class _Iter, class _Elem>
_Iter _Find(_Iter, _Iter, const _Elem &);

// --- the matcher, with the members _Skip reads at their real offsets
template<class _BidIt, class _Elem, class _RxTraits, class _It>
class _Matcher
{
public:
    _BidIt _Skip(_BidIt, _BidIt, _Node_base * = 0);

private:
    char _pad0[0x58];
    _Node_base *_Rep;
    regex_constants::syntax_option_type _Sflags;
    regex_constants::match_flag_type _Mflags;
    char _pad1[0x0c];
    const _RxTraits &_Traits;
};

template<class _Elem>
__forceinline bool _Contains(const _Buf<_Elem> *_Buffer, const _Elem &_Ch)
{
    const _Elem *_First = _Buffer->_Str();
    const _Elem *_Last = _First + _Buffer->_Size();
    return _Find(_First, _Last, _Ch) != _Last;
}

template<class _BidIt, class _Elem, class _RxTraits, class _It>
inline _BidIt _Matcher<_BidIt, _Elem, _RxTraits, _It>::_Skip(
    _BidIt _First, _BidIt _Last, _Node_base *_Node_arg)
{   // skip until possible match
    _Node_base *_Nx = _Node_arg != 0 ? _Node_arg : _Rep;

    while (_First != _Last && _Nx != 0)
        {   // check current node
        switch (_Nx->_Kind)
            {   // handle current node's type
            case _N_nop:
                break;

            case _N_bol:
                {   // check for embedded newline
                if ((int)_Mflags & (int)regex_constants::match_not_bol)
                    return (_Last);
                for (; _First != _Last; ++_First)
                    {   // look for character following meta newline
                    _It _Prev = _First;
                    if (*--_Prev == _Meta_nl)
                        break;
                    }
                return (_First);
                }

            case _N_eol:
                if ((int)_Mflags & (int)regex_constants::match_not_eol)
                    return (_Last);
                for (; _First != _Last; ++_First)
                    if (*_First == _Meta_nl)
                        break;
                return (_First);

            case _N_str:
                {   // check for string match
                _Node_str<_Elem> *_Node = (_Node_str<_Elem> *)_Nx;
                for (; _First != _Last; ++_First)
                    {   // look for starting match
                    _BidIt _Next = _First;
                    if (_Compare(_First, ++_Next,
                        _Node->_Data._Str(),
                        _Node->_Data._Str() + 1,
                        _Traits, _Sflags,
                        ((int)_Mflags & (int)regex_constants::_Match_partial) != 0)
                            != _First)
                        break;
                    }
                return (_First);
                }

            case _N_class:
                {   // check for string match
                for (; _First != _Last; ++_First)
                    {   // look for starting match
                    bool _Found;
                    _Elem _Ch, _Shown;  // the same character; only the address of _Shown is taken
                    _Ch = _Shown = *_First;
                    _Node_class<_Elem, _RxTraits> *_Node =
                        (_Node_class<_Elem, _RxTraits> *)_Nx;
                    _It _Next = _First;
                    ++_Next;

                    if (_Node->_Coll
                        && _Lookup_coll(_First, _Next, _Node->_Coll)
                            != _First)
                        _Found = true;
                    else if (_Node->_Ranges
                        && (_Lookup_range(
                            (_Elem)((int)_Sflags & (int)regex_constants::collate
                                ? (int)_Traits.translate(_Shown)
                                : (int)_Ch), _Node->_Ranges)))
                        _Found = true;
                    else if (0 <= _Ch && _Ch < 256)
                        _Found = _Node->_Small && _Node->_Small->_Find(_Ch);
                    else if (_Node->_Large
                        && _Contains(_Node->_Large, _Shown))
                        _Found = true;
                    else if (_Node->_Classes
                        && _Traits.isctype(_Shown, _Node->_Classes))
                        _Found = true;
                    else if (_Node->_Equiv
                        && _Lookup_equiv(_Ch, _Node->_Equiv, _Traits))
                        _Found = true;
                    else
                        _Found = false;

                    if (_Found != (_Node->_Flags & _Fl_negate))
                        return (_First);
                    }
                }
                return (_First);

            case _N_group:
                break;

            case _N_end_group:
                break;

            case _N_end_assert:
                _Nx = 0;
                break;

            case _N_capture:
                break;

            case _N_end_capture:
                break;

            case _N_if:
                {   // check for soonest string match
                _Node_if *_Node = (_Node_if *)_Nx;

                for (; _First != _Last && _Node != 0; _Node = _Node->_Child)
                    _Last = _Skip(_First, _Last, _Node->_Next);
                return (_Last);
                }

            case _N_begin:
                break;

            case _N_end:
                _Nx = 0;
                break;

            default:
                return (_First);
            }
        if (_Nx)
            _Nx = _Nx->_Next;
        }
    return (_First);
}

template class _Matcher<const char *, char, regex_traits<char>, const char *>;

}
