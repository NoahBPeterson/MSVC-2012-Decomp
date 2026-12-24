// build: ltcg
// std::_Parser<const char *, char, std::regex_traits<char> >::_CharacterClassEscape from p2dpc.obj.
#include <limits.h>
#include <regex>

typedef std::_Parser<const char *, char, std::regex_traits<char> > Parser;
typedef std::_Builder<const char *, char, std::regex_traits<char> > Builder;
typedef std::_Node_class<char, std::regex_traits<char> > ClassNode;

template <> __declspec(noinline) void Builder::_Add_elts(ClassNode *, std::_Regex_traits_base::char_class_type,
                                                         const std::regex_traits<char> &);
// Without a body: with it the link sees that this one caller always asks for the same class and drops the argument.
template <> __declspec(noinline) bool std::_Regex_traits<char>::isctype(char, std::_Regex_traits_base::char_class_type) const;

// Forced inline, with the flag test below on int: under a guessed profile c2 inlines only what is __forceinline.
// <regex> compares with a static variable here, which the whole-program link knows never changes.
template <> __forceinline void Builder::_Add_named_class(std::_Regex_traits_base::char_class_type kinds)
{
    ClassNode *node = (ClassNode *)_Current;
    _Add_elts(node, kinds, _Traits);
    if (std::_Bmp_max < CHAR_MAX)
        node->_Classes = (std::_Regex_traits_base::char_class_type)(node->_Classes | kinds);
}
template <> __forceinline void Builder::_Negate()
{
    _Current->_Flags = (std::_Node_flags)((int)_Current->_Flags ^ (int)std::_Fl_negate);
}

// @ 0x102389c0 forced 0,3,4,5,6,7,8,1,2; counts entry=160 fill; speed off; conv ?_Add_elts@?$_Builder@PBDDV?$regex_traits@D@std@@@std@@AAEXPAV?$_Node_class@DV?$regex_traits@D@std@@@2@FABV?$regex_traits@D@2@@Z dead=0
template <>
bool Parser::_CharacterClassEscape(bool _Addit)
{	// check for character class escape
	std::regex_traits<char>::char_class_type _Cls;
	const char *_Ch0 = _Pat;
	if (_Ch0 == _End
		|| (_Cls = _Traits.lookup_classname(_Pat, ++_Ch0,
			((int)_Flags & (int)std::regex_constants::icase) != 0)) == 0)
		return (false);

	if (_Addit)
		_Nfa._Add_class();
	_Nfa._Add_named_class(_Cls);
	if (_Traits.isctype(_Char, std::regex_traits<char>::_Ch_upper))
		_Nfa._Negate();
	_Next();
	return (true);
}
