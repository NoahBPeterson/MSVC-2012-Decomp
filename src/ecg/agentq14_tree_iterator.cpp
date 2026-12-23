// @ 0x100fd210 layout
// _Tree_unchecked_const_iterator::operator++ for a tree whose value is an unsigned long.
#include <xtree>

typedef std::_Tree_val<std::_Tree_simple_types<unsigned long> > Val;

// The original keeps the call to _Min instead of inlining its loop, so this one is not inlined.
template <> __declspec(noinline)
std::_Tree_node<unsigned long, void *> *Val::_Min(std::_Tree_node<unsigned long, void *> *_Pnode)
{
    while (!_Pnode->_Isnil)
        _Pnode = _Pnode->_Left;
    return _Pnode;
}

template class std::_Tree_unchecked_const_iterator<Val>;
