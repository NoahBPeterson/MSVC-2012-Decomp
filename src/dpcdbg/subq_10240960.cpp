// @ 0x10240960 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17
// build: ltcg
// std::basic_string<char, std::char_traits<char>, std::allocator<char> >::append(const char *, unsigned)
// from dpcdbg.obj: the whole-program clone where _Ptr is the constant g_1001b198.
// The helpers stay out of line as in the original; _Myptr and _Eos are spelled out because
// inline_depth(0) would keep them as calls too.
#include <string>


typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > CharString;

#pragma inline_depth(0)
template<>
CharString &CharString::append(const char *, CharString::size_type _Count)
{
    if (_Inside("_tag"))
        return append(*this, "_tag" - (_BUF_SIZE <= this->_Myres ? this->_Bx._Ptr : this->_Bx._Buf), _Count);
    if (npos - this->_Mysize <= _Count)
        _Xlen();
    size_type _Num;
    if (0 < _Count && _Grow(_Num = this->_Mysize + _Count))
        {
        traits_type::copy((_BUF_SIZE <= this->_Myres ? this->_Bx._Ptr : this->_Bx._Buf) + this->_Mysize,
                          "_tag", _Count);
        this->_Mysize = _Num;
        (_BUF_SIZE <= this->_Myres ? this->_Bx._Ptr : this->_Bx._Buf)[this->_Mysize] = char();
        }
    return *this;
}
#pragma inline_depth()

// the address keeps the specialization in the object
CharString &(CharString::*subq_10240960_append_fn)(const char *, CharString::size_type) = &CharString::append;
