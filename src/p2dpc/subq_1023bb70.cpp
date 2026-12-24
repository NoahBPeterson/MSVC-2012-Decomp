// @ 0x1023bb70 forced frame align pad; conv ?_Insert_n@?$vector@_NV?$allocator@_N@std@@@std@@QAE?AV?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@2@V?$_Vb_const_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@2@IAB_N@Z params; slot $T37948 -12; cwidth __Val$32859 4
#include <vector>

// Constant-argument clone: the original link specialized resize for _Val == false,
// so the bool argument is dead and a literal false is passed to _Insert_n.
template<> void std::vector<bool, std::allocator<bool> >::resize(
	std::vector<bool, std::allocator<bool> >::size_type _Newsize, bool)
{	// determine new length, padding with false elements as needed
	bool _Val = false;
	if (size() < _Newsize)
		_Insert_n(end(), _Newsize - size(), _Val);
	else if (_Newsize < size())
		{
		const_iterator _Last = end();
		const_iterator _First = begin();
		_First += _Newsize;
		erase(_First, _Last);
		}
}

// odr-use, or the compiler drops the specialization
void (std::vector<bool, std::allocator<bool> >::*g_resize)(
	std::vector<bool, std::allocator<bool> >::size_type, bool) =
	&std::vector<bool, std::allocator<bool> >::resize;
