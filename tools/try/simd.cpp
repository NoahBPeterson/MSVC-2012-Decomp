// A program for tools/plain.py --try. It is only compiled, never run: intrinsics (SSE, AVX, 64-bit arithmetic, atomics), loops that become vector code, conversions.
#include <intrin.h>
#include <math.h>
__m128 dot(const __m128 *a, const __m128 *b, int n) {
    __m128 s = _mm_setzero_ps();
    for (int i = 0; i < n; ++i)
        s = _mm_add_ps(s, _mm_mul_ps(a[i], b[i]));
    return _mm_hadd_ps(s, s);
}
__m256d fma(__m256d a, __m256d b, __m256d c) {
    return _mm256_add_pd(_mm256_mul_pd(a, b), _mm256_permute2f128_pd(c, a, 0x21));
}
__m128i shuffle(__m128i a, __m128i b) {
    return _mm_xor_si128(_mm_shuffle_epi32(a, 0x1b), _mm_blend_epi16(_mm_alignr_epi8(a, b, 5), b, 0x5a));
}
int crc(const unsigned char *p, int n) {
    unsigned c = ~0u;
    while (n--)
        c = _mm_crc32_u8(c, *p++);
    return __popcnt(c) + _mm_extract_epi16(_mm_cvtsi32_si128(c), 1);
}
void copy(unsigned long long *d, const unsigned long long *s, size_t n) {
    __movsq(d, s, n);
    __stosb((unsigned char *)s, 0, n * 8);
}
long long wide(long long a, long long b, long long *h) {
    long long l = _mul128(a, b, h);
    *h = __shiftleft128(l, *h, 13);
    return _rotl64(l, 7) + _byteswap_uint64(a) + __readgsqword(0x30);
}
long atomics(volatile long *p, volatile long long *q) {
    long r = _InterlockedExchangeAdd(p, 3);
    _InterlockedCompareExchange64(q, r, 5);
    _InterlockedOr(p, 16);
    _mm_mfence();
    return r + _interlockedbittestandset(p, 4);
}
void saxpy(float *__restrict y, const float *__restrict x, float a, int n) {
    for (int i = 0; i < n; ++i)
        y[i] += a * x[i];
}
int sum(const short *x, int n) {
    int s = 0;
    for (int i = 0; i < n; ++i)
        s += x[i] * x[i];
    return s;
}
void norm(double *x, int n) {
    for (int i = 0; i < n; ++i)
        x[i] = sqrt(fabs(x[i])) + sin(x[i]);
}
void clampb(unsigned char *d, const int *s, int n) {
    for (int i = 0; i < n; ++i)
        d[i] = (unsigned char)(s[i] < 0 ? 0 : s[i] > 255 ? 255 : s[i]);
}
void transpose(float (*a)[64], float (*b)[64]) {
    for (int i = 0; i < 64; ++i)
        for (int j = 0; j < 64; ++j)
            b[j][i] = a[i][j];
}
float conv(double d, unsigned u, long long l, unsigned long long w) {
    return (float)d + u + (float)l + (float)w + (float)(int)d + (unsigned)d;
}
