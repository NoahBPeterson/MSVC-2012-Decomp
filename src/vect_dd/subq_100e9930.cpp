// Independent loop indices. Each side uses the bounds of its own reference.
class Tuple;
struct tagDDReference;
class DDSafeIntException;
struct DependenceState { char field_0[0xf5d6]; bool overflow; };
extern __declspec(thread) DependenceState tls_0;

namespace msl { namespace utilities {
template<class T, class Policy> class SafeInt {
    T value;
public:
    SafeInt(T n) : value(n) {}
    SafeInt operator-() const;
    SafeInt operator+(SafeInt) const;
    SafeInt operator-(SafeInt) const;
    SafeInt operator*(SafeInt) const;
    template<class U> bool operator>=(U) const;
};
}}

typedef msl::utilities::SafeInt<int, DDSafeIntException> Coeff;

// Split signed coefficients before the checked arithmetic on each endpoint.
#define POSITIVE_PART(x) ((x) >= 0 ? (x) : Coeff(0))
#define NEGATIVE_PART(x) ((x) >= 0 ? Coeff(0) : -(x))

class DataDependence {
    static int DD_ExtractLoopBoundCoeff_ForRef(int, int, bool, int, Tuple *[], tagDDReference *);
    static void DD_ComputePositionAny(int, Coeff *, Coeff *, Coeff *const, Coeff *const, Coeff *const,
                                      Coeff *const, int, Tuple **const, tagDDReference *, tagDDReference *);
};

// @ 0x100e9930 open 94% frame: checked expression temporaries and shared sign tests differ
void DataDependence::DD_ComputePositionAny(
    int level, Coeff *low, Coeff *high,
    Coeff *const lowSource, Coeff *const lowSink, Coeff *const highSource, Coeff *const highSink,
    int common, Tuple **const loops, tagDDReference *source, tagDDReference *sink)
{
    Coeff lowerA = DD_ExtractLoopBoundCoeff_ForRef(level, 0, false, common, loops, source);
    Coeff upperA = DD_ExtractLoopBoundCoeff_ForRef(level, 0, true, common, loops, source);
    Coeff lowerB = DD_ExtractLoopBoundCoeff_ForRef(level, 0, false, common, loops, sink);
    Coeff upperB = DD_ExtractLoopBoundCoeff_ForRef(level, 0, true, common, loops, sink);

    tls_0.overflow = false;
    *low = *low - NEGATIVE_PART(lowSource[level]) * upperA + POSITIVE_PART(lowSource[level]) * lowerA
        - POSITIVE_PART(lowSink[level]) * upperB + NEGATIVE_PART(lowSink[level]) * lowerB;
    if (tls_0.overflow)
        *low = Coeff((int)0x80000000);
    tls_0.overflow = false;
    *high = *high + POSITIVE_PART(highSource[level]) * upperA - NEGATIVE_PART(highSource[level]) * lowerA
        + NEGATIVE_PART(highSink[level]) * upperB - POSITIVE_PART(highSink[level]) * lowerB;
    if (tls_0.overflow)
        *high = Coeff(0x7fffffff);

    for (int i = 1; i <= level - 1; ++i) {
        Coeff loA = DD_ExtractLoopBoundCoeff_ForRef(level, i, false, common, loops, source);
        Coeff hiA = DD_ExtractLoopBoundCoeff_ForRef(level, i, true, common, loops, source);
        Coeff loB = DD_ExtractLoopBoundCoeff_ForRef(level, i, false, common, loops, sink);
        Coeff hiB = DD_ExtractLoopBoundCoeff_ForRef(level, i, true, common, loops, sink);

        tls_0.overflow = false;
        lowSource[i] = lowSource[i] - NEGATIVE_PART(lowSource[level]) * hiA + POSITIVE_PART(lowSource[level]) * loA;
        if (tls_0.overflow)
            lowSource[i] = Coeff(0x7fffffff);
        tls_0.overflow = false;
        lowSink[i] = lowSink[i] + POSITIVE_PART(lowSink[level]) * hiB - NEGATIVE_PART(lowSink[level]) * loB;
        if (tls_0.overflow)
            lowSink[i] = Coeff(0x7fffffff);
        tls_0.overflow = false;
        highSource[i] = highSource[i] + POSITIVE_PART(highSource[level]) * hiA - NEGATIVE_PART(highSource[level]) * loA;
        if (tls_0.overflow)
            highSource[i] = Coeff(0x7fffffff);
        tls_0.overflow = false;
        highSink[i] = highSink[i] - NEGATIVE_PART(highSink[level]) * hiB + POSITIVE_PART(highSink[level]) * loB;
        if (tls_0.overflow)
            highSink[i] = Coeff(0x7fffffff);
    }
}
