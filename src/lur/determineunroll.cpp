// How often to unroll a do loop (lur.obj).

struct tagLUR {
    int field_0;                                     // 0: why the loop is not unrolled
};

struct tagLOOP {
    char field_0[0x40];
    tagLUR *lur;                                     // 0x40
};

extern __declspec(thread) __int64 tls_ed68;          // the count from which the profile calls code hot
extern __declspec(thread) int tls_1073c;             // 2: with a profile

// noalias: the original was linked as a whole program and knew that this callee keeps none of the addresses it gets
// (its body is in counttuples.cpp), so it does not read the counts again after the call of LurCompletelyUnroll.
__declspec(noalias)
int LurCountTuples(tagLOOP *loop, int *tupleCount, int *blockCount, int *loadCount, int *storeCount,
                   int *sourceCount, int *destinationCount, int *floatCount, int *multiplyCount,
                   int *divisionCount, int *float53dCount, int *doubleIndirCount, int *alwaysZero);
int LurCompletelyUnroll(tagLOOP *loop, __int64 tripCount);

// `tripCount` is 0 when it is not known; `averageTrips` comes from the profile.
// @ 0x10086ac0 forced 0,3,4,14,8,2,5,6,9,10,11,15,16,17,12,13,19,21,22,23,24,25,49,63,50,51,52,54,55,56,18,28,29,30,31,32,33,7,1,20~,57,58,89,60,61,62,87,88,48,59,53,37,38,71,72,73,76,64,65,94,95,74,75/26,27,39,40,34,35,36,41,42,43,81,86,82,83,93,84,44,45,46,47,85,66,67,68,69,70,90,91,92,77,78,79,80; counts entry=1000 fill; speed off; spill _tripCount$2; prio _loop$1 last; prio _completeAmount$1 last; reg _tripCount$1 ebx; corder _tuples < _stores
int LurDetermineDoUnrollAmount(tagLOOP *loop, __int64 entries, __int64 averageTrips, __int64 tripCount,
                               int *blockCount, int *tupleCount, int *floatCount, int *completeAmount)
{
    int tuples, blocks, loads, stores, sources, destinations, floats, multiplies, divisions, float53ds, doubleIndirs;
    int unused;
    if (!LurCountTuples(loop, &tuples, &blocks, &loads, &stores, &sources, &destinations, &floats, &multiplies,
                        &divisions, &float53ds, &doubleIndirs, &unused)) {
        loop->lur->field_0 = 0x13;
        return 0;
    }
    *tupleCount = tuples;
    *blockCount = blocks;
    *floatCount = floats;
    int amount = 0;
    *completeAmount = 0;
    if (tripCount != 0) {
        int complete = LurCompletelyUnroll(loop, tripCount);
        if (complete) {
            *completeAmount = complete;
            return complete;
        }
    }

    if (tuples > (floats ? 0x80 : 0x18))
        return 0;
    if (stores && !loads)
        return 0;
    if (!floats) {
        if (!sources && !loads)
            return 0;
        if (!destinations && !stores)
            return 0;
    }

    if (stores == loads && !floats) {
        // A copy loop.
        if ((tripCount >= 25 || (averageTrips >= 25 && entries * averageTrips >= tls_ed68)) && tuples <= 28) {
            int copies = 2;
            if (tripCount >= 1000 && tripCount % 3 == 0)
                copies = 3;
            return copies;
        }
        return 0;
    }

    *floatCount = floats;
    if (floats || tuples <= 50) {
        if (blocks >= 16)
            return 0;
        // The largest amount that divides the trip count.
        if (tripCount > 1) {
            for (int i = floats && !float53ds ? 10 : 6; i >= 2; --i)
                if (tripCount % i == 0)
                    return i;
        }
        if (floats > 0 && !loads && tuples <= 84 && !stores)
            return 8;
        if (averageTrips != 0) {
            for (int i = floats && !float53ds ? 10 : 6; i >= 2; --i)
                if (averageTrips % i == 0)
                    return i;
        }
        amount = tls_1073c == 2 && averageTrips < 2 ? 0 : tripCount != 0 ? 8 : 4;
    } else {
        if (tripCount > 0 && tripCount % 5 == 0)
            amount = 5;
        else if (tripCount > 0 && tripCount % 4 == 0)
            amount = 4;
        else if (tripCount > 0 && tripCount % 3 == 0)
            amount = 3;
        else if (tripCount > 0 && tripCount % 2 == 0)
            amount = 2;
        else if (averageTrips >= 75)
            amount = 2;
    }
    return amount;
}
