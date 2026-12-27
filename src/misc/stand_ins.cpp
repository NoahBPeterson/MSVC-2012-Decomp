// What single files use to show the compiler something it saw in the whole program: that a pointer gets out, that a value is
// needed, or that a function has more than one caller. What did that in the original is not known. None of this does
// anything; most of it is never even called. The comments where they are used say what each is for.
#include <map>
#include "pool.h"

// The constructor iterator (??_H) has many callers with different sizes and counts.
struct ArrayElement { ArrayElement(); };
struct ArrayElementA { ArrayElementA(); };
struct ArrayElementB { ArrayElementB(); };
struct OtherElement { OtherElement(); };
struct Other { Other(); };
struct Counted { Counted(); };
ArrayElement::ArrayElement() {}
ArrayElementA::ArrayElementA() {}
ArrayElementB::ArrayElementB() {}
OtherElement::OtherElement() {}
Other::Other() {}
Counted::Counted() {}
void UseOthers(Other *) {}
void UseOthers(OtherElement *) {}
void UseCounted(Counted *) {}

// Counts the calls of a stand-in for vector::_Xlen (dbg/subq_101bdfb0.cpp).
namespace std { extern int g_tooLong; int g_tooLong; }

// Addresses that get out.
struct CContext;
struct tagSYM;
struct tagSYMBOL;
class Tuple;
extern const void *lastAdvanced;
const void *lastAdvanced;
void Opaque(const void *) {}
void UseThreadBlock(CContext *) {}
void Seen(tagSYMBOL **) {}
void ltcg_keep_mbyte_buf_aliased(char **) {}
void MscIsTupCopyExtern(Tuple *) {}
void subq_101bebe0_sink(void *) {}
void UseSyms(tagSYM *, tagSYM *) {}
int IsKept(const volatile int *, int) { return 0; }

union _LARGE_INTEGER;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagSYMBOL *const, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > TimingVal;
typedef std::_Tree_unchecked_const_iterator<TimingVal, std::_Iterator_base0> TimingPosition;
void RegisterPosition(const TimingVal *, const TimingPosition *) {}
