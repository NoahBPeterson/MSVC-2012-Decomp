// ecg.obj: the counter the extended call graph's complexity is measured against.

class ValidateNoWorkerWrite {};

// The counter itself, with no public name: it is zeroed when a compilation starts, and compared with
// 100,000,000 by ECGComplexityExceedsThreshold.
extern unsigned __int64 g_103e72a8;

// A value only the main thread may write.
template<class T, class V> class AccessControlledBase {
public:
    const T operator+=(T value);
};

// Adds to the counter and returns what it holds now. (The only object of the class is the counter itself: the
// whole-program link put it in place of `this`, so the function never reads `this`.)
// @ 0x10190510 exact
const unsigned __int64 AccessControlledBase<unsigned __int64, ValidateNoWorkerWrite>::operator+=(unsigned __int64 value)
{
    return g_103e72a8 += value;
}
