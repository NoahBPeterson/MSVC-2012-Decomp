// std::_Iterator_base12::_Getcont and related iterator helpers from <xutility>.
namespace std {

struct _Container_base12;
struct _Container_proxy {
    _Container_base12 *_Mycont;
};

class _Iterator_base12 {
public:
    _Container_proxy *_Myproxy;
    const _Container_base12 *_Getcont() const;
};

// @ 0x10096bc0 exact
const _Container_base12 *_Iterator_base12::_Getcont() const
{
    return _Myproxy ? _Myproxy->_Mycont : 0;
}

}
