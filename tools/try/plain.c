/* A program for tools/plain.py --try. It is only compiled, never run: plain C, with loops, switches, strings, divisions. */
#include <string.h>
#include <stdlib.h>
typedef struct {
    unsigned state[4];
    unsigned char buf[64];
} Md;
#define R(a, b, c, d, k, s, t)                                                                                         \
    a += (b & c | ~b & d) + k + t;                                                                                     \
    a = (a << s | a >> (32 - s)) + b
void block(Md *m, const unsigned *x) {
    unsigned a = m->state[0], b = m->state[1], c = m->state[2], d = m->state[3];
    int i;
    for (i = 0; i < 16; i += 4) {
        R(a, b, c, d, x[i], 7, 0xd76aa478);
        R(d, a, b, c, x[i + 1], 12, 0xe8c7b756);
        R(c, d, a, b, x[i + 2], 17, 0x242070db);
        R(b, c, d, a, x[i + 3], 22, 0xc1bdceee);
    }
    m->state[0] += a;
    m->state[1] += b;
    m->state[2] += c;
    m->state[3] += d;
}
int compare(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
int find(int *v, int n, int k) {
    int lo = 0, hi = n;
    qsort(v, n, sizeof *v, compare);
    while (lo < hi) {
        int m = (lo + hi) / 2;
        if (v[m] < k)
            lo = m + 1;
        else
            hi = m;
    }
    return lo;
}
char *upper(char *s) {
    char *p = s;
    size_t n = strlen(s);
    while (*p) {
        if (*p >= 'a' && *p <= 'z')
            *p -= 32;
        ++p;
    }
    memmove(s, s + n / 2, n - n / 2);
    memset(p, 0, 3);
    return strcmp(s, "ABC") ? s : 0;
}
int state(const char *s) {
    int st = 0;
    for (;; ++s)
        switch (st) {
        case 0:
            if (*s == '/')
                st = 1;
            else if (!*s)
                return 0;
            break;
        case 1:
            st = *s == '*' ? 2 : *s == '/' ? 4 : 0;
            break;
        case 2:
            if (*s == '*')
                st = 3;
            else if (!*s)
                return 2;
            break;
        case 3:
            st = *s == '/' ? 0 : *s == '*' ? 3 : 2;
            break;
        case 4:
            if (*s == '\n')
                st = 0;
            else if (!*s)
                return 0;
        }
}
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    while (b) {
        unsigned long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}
long double poly(long double x) {
    static const double c[] = {1.5, -2.25, 3.125, 0.1, 7};
    long double r = 0;
    int i;
    for (i = 0; i < 5; ++i)
        r = r * x + c[i];
    return r;
}
int crypt(unsigned char *d, int n, const unsigned char key[16]) {
    int i, j, s = 0;
    for (i = 0; i < n; ++i)
        for (j = 0; j < 8; ++j) {
            s = s << 1 ^ (d[i] >> j & 1 ? key[(i + j) % 16] : 0);
            d[i] = (unsigned char)(d[i] * 13 / 7 + s);
        }
    return s;
}
