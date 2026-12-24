// @ 0x10239030 forced inline ?_Find@_Bitmap@std@@QBE_NI@Z no; frame align pad
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::_Do_class from p2dpc.obj.
#include <limits.h>
#include <regex>

typedef std::regex_traits<char> Traits;
typedef std::_Matcher<const char *, char, Traits, const char *> Matcher;
typedef std::_Node_class<char, Traits> ClassNode;

// The original calls these.
namespace std {
template <> __declspec(noinline) const ctype<char> *_Regex_traits<char>::_Getctype() const;
template <> __declspec(noinline) char _Regex_traits<char>::translate(char) const;
template <> __declspec(noinline) bool _Regex_traits<char>::isctype(char, char_class_type) const;
template <> __declspec(noinline) const char *_Lookup_coll(const char *, const char *, const _Sequence<char> *);
template <> __declspec(noinline) bool _Lookup_range(char, const _Buf<char> *);
template <> __declspec(noinline) bool _Lookup_equiv(char, const _Sequence<char> *, const Traits &);
template <> __declspec(noinline) const char *_Find(const char *, const char *, const char &);
}

static __forceinline char Fold(const Traits &traits, char ch) { return traits._Getctype()->tolower(ch); }
static __forceinline bool Contains(const std::_Buf<char> *buffer, const char & ch)
{
    const char *first = buffer->_Str();
    const char *last = first + buffer->_Size();
    return std::_Find(first, last, ch) != last;
}

// The body of <regex>, with what it inlines written out.
template <> bool Matcher::_Do_class(std::_Node_base *base)
{
    using namespace std;
    bool found;
    char ch, shown;    // the same character; only the address of `shown` is taken
    ch = shown = *_Tgt_state._Cur;
    if ((int)_Sflags & (int)regex_constants::icase)
        ch = shown = Fold(_Traits, shown);
    const char *current = _Tgt_state._Cur;
    const char *next = current + 1;
    const char *element;
    ClassNode *node = (ClassNode *)base;
    if (node->_Coll && (element = _Lookup_coll(current, _End, node->_Coll)) != current) {
        next = element;
        found = true;
    } else if (node->_Ranges
        && _Lookup_range((char)((int)_Sflags & (int)regex_constants::collate ? (int)_Traits.translate(shown) : (int)ch),
                         node->_Ranges))
        found = true;
    else if (0 <= ch && ch < 256)
        found = node->_Small && node->_Small->_Find(ch);
    else if (node->_Large && Contains(node->_Large, shown))
        found = true;
    else if (node->_Classes != 0 && _Traits.isctype(shown, node->_Classes))
        found = true;
    else if (node->_Equiv && _Lookup_equiv(ch, node->_Equiv, _Traits))
        found = true;
    else
        found = false;
    if (found == (node->_Flags & _Fl_negate))
        return false;
    _Tgt_state._Cur = next;
    return true;
}
