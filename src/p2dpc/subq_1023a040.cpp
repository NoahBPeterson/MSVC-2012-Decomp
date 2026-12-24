// build: /EHs-c-
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::_Match_pat from p2dpc.obj.
//
// The text of <regex>, with what this build needs to make the original's calls: the two members of vector<bool>'s
// bit reference stay calls (their bodies are here: c2 then knows that they leave the node alone), and what the original has inline is __forceinline, as c2 inlines nothing else in a
// function that its profile never saw run. The flag tests are on int, since operator& of the flag enums is one of those.
#include <regex>

namespace std {

typedef _Vb_reference<_Wrap_alloc<allocator<unsigned int> > > BitRef;
template<> __declspec(noinline) BitRef::operator bool() const { return ((*_Getptr() & _Mask()) != 0); }
template<> __declspec(noinline) BitRef &BitRef::operator=(bool _Val)
{	// assign _Val to bit
	if (_Val)
		*(_Vbase *)_Getptr() |= _Mask();
	else
		*(_Vbase *)_Getptr() &= (~_Mask());
	return (*this);
}

template<> __forceinline const char *_Buf<char>::_Str() const { return (_Chrs); }
template<> __forceinline int _Buf<char>::_Size() const { return (_Nchrs); }

// The link folded _Tidy of vector<bool>'s words into the one of vector<char>.
struct CharVector : vector<char> {
	__forceinline void Clear() { _Tidy(); }
};
template<> __forceinline vector<unsigned int, allocator<bool> >::~vector() { ((CharVector *)this)->Clear(); }
template<> __forceinline _Vb_val<allocator<bool> >::~_Vb_val() {}
template<> __forceinline vector<bool>::~vector() { this->_Mysize = 0; }

template<> class _Bt_state_t<const char *>
{	// holds the state needed for backtracking
public:
	const char *_Cur;
	vector<bool> _Grp_valid;

	_Bt_state_t();
	_Bt_state_t(const _Bt_state_t &);
	__forceinline ~_Bt_state_t() {}
};

template<> __forceinline void _Tgt_state_t<const char *>::operator=(const _Bt_state_t<const char *> &_Other)
{	// assign from object of type _Bt_state_t
	_Cur = _Other._Cur;
	vector<bool> &_Bits = _Grp_valid;
	_Bits._Mysize = _Other._Grp_valid._Mysize;
	_Bits._Myvec = _Other._Grp_valid._Myvec;
}

typedef _Matcher<const char *, char, regex_traits<char>, const char *> Matcher;

// @ 0x1023a040 forced frame align on; conv ??A?$vector@_NV?$allocator@_N@std@@@std@@QAE?AV?$_Vb_reference@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@1@I@Z align; counts entry=0 fill; speed off
template<> bool Matcher::_Match_pat(_Node_base *_Nx)
{	// check for match
	if (0 < _Max_stack_count && --_Max_stack_count <= 0)
		_Xregex_error(regex_constants::error_stack);
	if (0 < _Max_complexity_count && --_Max_complexity_count <= 0)
		_Xregex_error(regex_constants::error_complexity);

	bool _Failed = false;
	while (_Nx != 0)
		{	// match current node
		switch (_Nx->_Kind)
			{	// handle current node's type
			case _N_nop:
				break;

			case _N_bol:
				if (((int)_Mflags & ((int)regex_constants::match_not_bol
					| (int)regex_constants::match_prev_avail))
						== regex_constants::match_not_bol)
					_Failed = true;
				else if ((int)_Mflags & (int)regex_constants::match_prev_avail
					|| _Tgt_state._Cur != _Begin)
					{	// check for preceding newline
					const char *_Tmp = _Tgt_state._Cur;
					if (*--_Tmp != _Meta_nl)
						_Failed = true;
					else
						_Failed = false;
					}
				break;

			case _N_eol:
				if (((int)_Mflags & (int)regex_constants::match_not_eol) != 0
					|| _Tgt_state._Cur != _End
						&& *_Tgt_state._Cur != _Meta_nl)
					_Failed = true;
				break;

			case _N_wbound:
				{	// check for word boundary
				bool _Is_bound;
				if (((int)_Mflags & (int)regex_constants::match_not_bow)
					&& _Tgt_state._Cur == _Begin
					|| ((int)_Mflags & (int)regex_constants::match_not_eow)
						&& _Tgt_state._Cur == _End)
					_Is_bound = false;
				else
					_Is_bound = _Is_wc(_Tgt_state._Cur, -1)
						!= _Is_wc(_Tgt_state._Cur, 0);
				bool _Neg = (_Nx->_Flags & _Fl_negate) != 0;
				if (_Is_bound == _Neg)
					_Failed = true;
				break;
				}

			case _N_dot:
				if (_Tgt_state._Cur == _End
					|| *_Tgt_state._Cur == _Meta_nl
					|| *_Tgt_state._Cur == _Meta_cr)
					_Failed = true;
				else
					++_Tgt_state._Cur;
				break;

			case _N_str:
				{	// check for string match
				_Node_str<char> *_Node = (_Node_str<char> *)_Nx;
				const char *_Res;
				if ((_Res = _Compare(_Tgt_state._Cur, _End,
					_Node->_Data._Str(),
					_Node->_Data._Str() + _Node->_Data._Size(),
					_Traits, _Sflags,
					((int)_Mflags & (int)regex_constants::_Match_partial) != 0))
						!= _Tgt_state._Cur)
					_Tgt_state._Cur = _Res;
				else
					_Failed = true;
				break;
				}

			case _N_class:
				{	// check for bracket expression match
				_Failed = _Tgt_state._Cur == _End
					|| !_Do_class(_Nx);
				break;
				}

			case _N_group:
				break;

			case _N_end_group:
				break;

			case _N_neg_assert:
			case _N_assert:
				{	// check assert
				const char *_Ch = _Tgt_state._Cur;
				bool _Neg = _Nx->_Kind == _N_neg_assert;
				_Bt_state_t<const char *> _St = _Tgt_state;
				if (_Match_pat(((_Node_assert *)_Nx)->_Child) == _Neg)
					{	// restore initial state and indicate failure
					_Tgt_state = _St;
					_Failed = true;
					}
				else
					_Tgt_state._Cur = _Ch;
				break;
				}

			case _N_end_assert:
				_Nx = 0;
				break;

			case _N_capture:
				{	// record current position
				_Node_capture *_Node = (_Node_capture *)_Nx;
				_Tgt_state._Grps._Myfirst[_Node->_Idx]._Begin = _Tgt_state._Cur;
				for (size_t _Idx = _Tgt_state._Grp_valid._Mysize;
					_Node->_Idx < _Idx; )
					_Tgt_state._Grp_valid[--_Idx] = false;
				break;
				}

			case _N_end_capture:
				{	// record successful capture
				_Node_end_group *_Node = (_Node_end_group *)_Nx;
				_Node_capture *_Node0 = (_Node_capture *)_Node->_Back;
				if (_Cap || _Node0->_Idx != 0)
					{	// update capture data
					vector<bool> &_Bits = _Tgt_state._Grp_valid;
					__assume(&_Bits != 0);
					_Bits[_Node0->_Idx] = true;
					_Tgt_state._Grps._Myfirst[_Node0->_Idx]._End = _Tgt_state._Cur;
					}
				break;
				}

			case _N_back:
				{	// check back reference
				_Node_back *_Node = (_Node_back *)_Nx;
				vector<bool> &_Bits = _Tgt_state._Grp_valid;
				__assume(&_Bits != 0);
				if (_Bits[_Node->_Idx])
					{	// check for match
					const char *_Res = _Tgt_state._Cur;
					const char *_Bx = _Tgt_state._Grps._Myfirst[_Node->_Idx]._Begin;
					const char *_Ex = _Tgt_state._Grps._Myfirst[_Node->_Idx]._End;
					if (_Bx != _Ex	// _Bx == _Ex for zero-length match
						&& (_Res = _Compare(_Tgt_state._Cur, _End,
							_Bx, _Ex, _Traits, _Sflags,
							((int)_Mflags & (int)regex_constants::_Match_partial) != 0))
								== _Tgt_state._Cur)
						_Failed = true;
					else
						_Tgt_state._Cur = _Res;
					}
				break;
				}

			case _N_if:
				if (!_Do_if((_Node_if *)_Nx))
					_Failed = true;
				_Nx = 0;
				break;

			case _N_endif:
				break;

			case _N_rep:
				if (!_Do_rep((_Node_rep *)_Nx,
					((int)_Nx->_Flags & (int)_Fl_greedy) != 0, 0))
					_Failed = true;
				_Nx = 0;
				break;

			case _N_end_rep:
				{	// return at end of loop
				_Node_rep *_Nr = ((_Node_end_rep *)_Nx)->_Begin_rep;
				_Loop_vals_t *_Psav = &_Loop_vals._Myfirst[_Nr->_Loop_number];

				if (_Nr->_Simple_loop == 0 && !_Do_rep(_Nr,
					((int)_Nr->_Flags & (int)_Fl_greedy) != 0, _Psav->_Loop_idx))
					_Failed = true;	// recurse only if loop contains if/do
				_Nx = 0;
				break;
				}

			case _N_begin:
				break;

			case _N_end:
				if (((int)_Mflags & ((int)regex_constants::match_not_null
						| (int)regex_constants::_Match_not_null))
					&& _Begin == _Tgt_state._Cur
						|| _Full && _Tgt_state._Cur != _End)
					_Failed = true;
				else if (!_Matched || _Better_match())
					{	// record successful match
					_Res = _Tgt_state;
					_Matched = true;
					}
				_Nx = 0;
				break;

			default:
				_Xregex_error(regex_constants::error_parse);
			}

		if (_Failed)
			_Nx = 0;
		else if (_Nx)
			_Nx = _Nx->_Next;
		}

	if (0 < _Max_stack_count)
		++_Max_stack_count;
	return (!_Failed);
	}

}

template class std::_Matcher<const char *, char, std::regex_traits<char>, const char *>;
