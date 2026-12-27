// Equal loop indices. The signed coefficient difference determines the endpoint.
#include "context.h"
class Tuple;
struct tagDDReference;
class DDSafeIntException;

namespace msl { namespace utilities {
template<class T, class Policy> class SafeInt {
    T value;
public:
    SafeInt(T n) : value(n) {}
    T Value() const { return value; }
    SafeInt operator-() const;
    SafeInt operator+(SafeInt) const;
    SafeInt operator-(SafeInt) const;
    SafeInt operator*(SafeInt) const;
    template<class U> SafeInt operator*(U) const;
    template<class U> bool operator>=(U) const;
};
template<class U, class T, class Policy> SafeInt<T, Policy> operator+(U, SafeInt<T, Policy>);
}}

typedef msl::utilities::SafeInt<int, DDSafeIntException> Coeff;

// The checked difference is evaluated both for its sign and for its contribution.
#define POSITIVE_PART(x) ((x) >= 0 ? (x) : Coeff(0))
#define NEGATIVE_PART(x) ((x) >= 0 ? Coeff(0) : -(x))

#define WEIGHT(d) ((d) == 1 ? -1 : (d) == 3 ? 0 : 1)

class DataDependence {
    static int DD_ExtractLoopBoundCoeff(int, int, bool, int, Tuple *[], tagDDReference *, tagDDReference *);
    static void DD_ComputePositionEqual(int, unsigned, Coeff *, Coeff *, Coeff *const, Coeff *const, Coeff *const,
                                        Coeff *const, int, Tuple **const, tagDDReference *, tagDDReference *);
};

// @ 0x100ea6e0 forced 0,1,3,4,6,8,9,11,12,14,16,43,42,56,71,84,17,18,20,21,23,25,26,28,29,30,31,33,34,36,38,39,41~,72,73,74,76,78,79,81,83~,44,45,46,48,50,51,53,55~,10,13,2,5,19,24,7,75,80,32,37,40/15,22,27,35,47,49,52,54,77,82,57,58,59,60,61,62,63,64,65,66,67,68,69,70; conv ?DD_ExtractLoopBoundCoeff@DataDependence@@CIHHH_NHQAPAVTuple@@PAUtagDDReference@@2@Z dead=5,6; conv ??$?PH@?$SafeInt@HVDDSafeIntException@@@utilities@msl@@QBE_NH@Z dead=1
void DataDependence::DD_ComputePositionEqual(
    int level, unsigned directions, Coeff *low, Coeff *high,
    Coeff *const lowSource, Coeff *const lowSink, Coeff *const highSource, Coeff *const highSink,
    int common, Tuple **const loops, tagDDReference *source, tagDDReference *sink)
{
    Coeff lower = DD_ExtractLoopBoundCoeff(level, 0, false, common, loops, source, sink);
    Coeff upper = DD_ExtractLoopBoundCoeff(level, 0, true, common, loops, source, sink);
    tlsContext.overflow = false;
    *low = *low - NEGATIVE_PART(lowSource[level] - lowSink[level]) * upper
        + POSITIVE_PART(lowSource[level] - lowSink[level]) * lower;
    if (tlsContext.overflow)
        *low = Coeff((int)0x80000000);
    tlsContext.overflow = false;
    *high = *high + POSITIVE_PART(highSource[level] - highSink[level]) * upper
        - NEGATIVE_PART(highSource[level] - highSink[level]) * lower;
    if (tlsContext.overflow)
        *high = Coeff(0x7fffffff);

    // Accumulate each endpoint's signed movement over the outer dimensions.
    // Its sign selects the source or sink array for that endpoint.
    int lowerDelta = 0, upperDelta = 0;
    for (int i = 1; i <= level - 1; ++i) {
        Coeff lo = DD_ExtractLoopBoundCoeff(level, i, false, common, loops, source, sink);
        Coeff hi = DD_ExtractLoopBoundCoeff(level, i, true, common, loops, source, sink);
        unsigned direction = (directions >> (2 * i)) & 3;
        tlsContext.overflow = false;
        lowerDelta = (lowerDelta + lo * WEIGHT(direction)).Value();
        if (tlsContext.overflow)
            lowerDelta = 0x7fffffff;
        tlsContext.overflow = false;
        upperDelta = (upperDelta + hi * WEIGHT(direction)).Value();
        if (tlsContext.overflow)
            upperDelta = 0x7fffffff;
    }

    if (lowerDelta > 0) {
        for (int i = 1; i <= level - 1; ++i) {
            Coeff bound = DD_ExtractLoopBoundCoeff(level, i, false, common, loops, source, sink);
            tlsContext.overflow = false;
            lowSource[i] = lowSource[i] + POSITIVE_PART(lowSource[level] - lowSink[level]) * bound;
            if (tlsContext.overflow)
                lowSource[i] = Coeff(0x7fffffff);
            tlsContext.overflow = false;
            highSource[i] = highSource[i] - NEGATIVE_PART(highSource[level] - highSink[level]) * bound;
            if (tlsContext.overflow)
                highSource[i] = Coeff(0x7fffffff);
        }
    } else {
        for (int i = 1; i <= level - 1; ++i) {
            Coeff bound = DD_ExtractLoopBoundCoeff(level, i, false, common, loops, source, sink);
            tlsContext.overflow = false;
            lowSink[i] = lowSink[i] - POSITIVE_PART(lowSource[level] - lowSink[level]) * bound;
            if (tlsContext.overflow)
                lowSink[i] = Coeff(0x7fffffff);
            tlsContext.overflow = false;
            highSink[i] = highSink[i] + NEGATIVE_PART(highSource[level] - highSink[level]) * bound;
            if (tlsContext.overflow)
                highSink[i] = Coeff(0x7fffffff);
        }
    }

    if (upperDelta > 0) {
        for (int i = 1; i <= level - 1; ++i) {
            Coeff bound = DD_ExtractLoopBoundCoeff(level, i, true, common, loops, source, sink);
            tlsContext.overflow = false;
            lowSink[i] = lowSink[i] + NEGATIVE_PART(lowSource[level] - lowSink[level]) * bound;
            if (tlsContext.overflow)
                lowSink[i] = Coeff(0x7fffffff);
            tlsContext.overflow = false;
            highSink[i] = highSink[i] - POSITIVE_PART(highSource[level] - highSink[level]) * bound;
            if (tlsContext.overflow)
                highSink[i] = Coeff(0x7fffffff);
        }
    } else {
        for (int i = 1; i <= level - 1; ++i) {
            Coeff bound = DD_ExtractLoopBoundCoeff(level, i, true, common, loops, source, sink);
            tlsContext.overflow = false;
            lowSource[i] = lowSource[i] - NEGATIVE_PART(lowSource[level] - lowSink[level]) * bound;
            if (tlsContext.overflow)
                lowSource[i] = Coeff(0x7fffffff);
            tlsContext.overflow = false;
            highSource[i] = highSource[i] + POSITIVE_PART(highSource[level] - highSink[level]) * bound;
            if (tlsContext.overflow)
                highSource[i] = Coeff(0x7fffffff);
        }
    }
}
