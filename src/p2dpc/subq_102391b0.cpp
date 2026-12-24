// @ 0x102391b0 forced 0,1,8,9,16,17,2,3,13,14,15,27,28,4,5,6,7,10,11,12,23,21,18,19,20,26,29,24,25,30,22; frame align pad; conv ?_Add_equiv@?$_Builder@PBDDV?$regex_traits@D@std@@@std@@QAEXPBD0H@Z dead=3; conv ?_Add_elts@?$_Builder@PBDDV?$regex_traits@D@std@@@std@@AAEXPAV?$_Node_class@DV?$regex_traits@D@std@@@2@FABV?$regex_traits@D@2@@Z dead=0; speed off; counts entry=160 fill
// std::_Parser<const char *, char, std::regex_traits<char> >::_Do_ex_class from p2dpc.obj.
#include <limits.h>
#include <regex>

typedef std::_Parser<const char *, char, std::regex_traits<char> > Parser;
typedef std::_Builder<const char *, char, std::regex_traits<char> > Builder;
typedef std::_Node_class<char, std::regex_traits<char> > ClassNode;

template <> __declspec(noinline) void Builder::_Add_elts(ClassNode *, std::_Regex_traits_base::char_class_type,
                                                         const std::regex_traits<char> &);
template <> __declspec(noinline) void Builder::_Add_coll(const char *, const char *, int);
template <> __declspec(noinline) void Builder::_Add_equiv(const char *, const char *, int);
template <> __declspec(noinline) void Parser::_Next();
template <> __declspec(noinline) void Parser::_Expect(std::_Meta_type, std::regex_constants::error_type);

// Forced inline, with the flag test below on int: under a guessed profile c2 inlines only what is __forceinline.
template <> __forceinline void Parser::_Error(std::regex_constants::error_type code)
{
    std::_Xregex_error(code);
}

// <regex> compares with a static variable here, which the whole-program link knows never changes.
template <> __forceinline void Builder::_Add_named_class(std::_Regex_traits_base::char_class_type kinds)
{
    ClassNode *node = (ClassNode *)_Current;
    _Add_elts(node, kinds, _Traits);
    if (std::_Bmp_max < CHAR_MAX)
        node->_Classes = (std::_Regex_traits_base::char_class_type)(node->_Classes | kinds);
}

template <> void Parser::_Do_ex_class(std::_Meta_type end)
{
    using namespace std;
    regex_constants::error_type code;
    if (end == _Meta_colon)
        code = regex_constants::error_ctype;
    else if (end == _Meta_equal)
        code = regex_constants::error_collate;
    else
        code = end == _Meta_dot ? regex_constants::error_collate : regex_constants::error_syntax;
    const char *first = _Pat;
    int length = 0;

    while (_Mchar != _Meta_colon && _Mchar != _Meta_equal && _Mchar != _Meta_dot && _Mchar != _Meta_eos) {
        _Next();
        ++length;
    }
    if (_Mchar != end)
        _Error(code);
    else if (end == _Meta_colon) {
        regex_traits<char>::char_class_type kinds =
            _Traits.lookup_classname(first, _Pat, ((int)_Flags & (int)regex_constants::icase) != 0);
        if (!kinds)
            _Error(regex_constants::error_ctype);
        _Nfa._Add_named_class(kinds);
    } else if (end == _Meta_equal) {
        if (first == _Pat)
            _Error(regex_constants::error_collate);
        else
            _Nfa._Add_equiv(first, _Pat, length);
    } else if (end == _Meta_dot) {
        if (first == _Pat)
            _Error(regex_constants::error_collate);
        else
            _Nfa._Add_coll(first, _Pat, length);
    }
    _Next();
    _Expect(_Meta_rsq, code);
}
