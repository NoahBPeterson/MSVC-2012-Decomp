// A program for tools/plain.py --try. It is only compiled, never run: __try, C++ exceptions, large and variable stack frames, virtual bases, bit fields, setjmp, recursion.
#include <stdarg.h>
#include <setjmp.h>
#include <malloc.h>
#include <excpt.h>
int filter(unsigned code, void *p);
void work(int *);
int guarded(int *p) {
    int r = 0;
    __try {
        __try {
            work(p);
            r = *p;
        } __finally {
            r += 5;
            work(&r);
        }
    } __except (filter(_exception_code(), _exception_info())) {
        r = -1;
    }
    return r;
}
struct Big {
    char a[5000];
    Big();
    ~Big();
    int use(int);
};
int large(int n) {
    Big b;
    int t = 0;
    for (int i = 0; i < n; ++i)
        t += b.use(i);
    return t;
}
int various(const char *f, ...) {
    va_list a;
    va_start(a, f);
    int t = 0;
    for (; *f; ++f)
        switch (*f) {
        case 'd':
            t += va_arg(a, int);
            break;
        case 'f':
            t += (int)va_arg(a, double);
            break;
        case 's':
            t += *va_arg(a, char *);
            break;
        case 'l':
            t += (int)va_arg(a, long long);
            break;
        case 'x':
            t ^= 1;
            break;
        default:
            return -t;
        }
    va_end(a);
    return t;
}
jmp_buf jump;
int leap(int n) {
    volatile int k = n;
    if (setjmp(jump))
        return k;
    k += 3;
    work((int *)&k);
    return k * 2;
}
int stack(int n) {
    int *p = (int *)_alloca(n * 4 + 32);
    for (int i = 0; i < n; ++i)
        p[i] = i * n;
    work(p);
    return p[n / 2];
}
struct Err {
    int c;
    Err(int c) : c(c) {}
    virtual ~Err();
};
struct Sub : Err {
    Sub(int c) : Err(c) {}
};
int thrower(int n) {
    try {
        if (n > 3)
            throw Sub(n);
        if (n < 0)
            throw n;
        Big b;
        work(&n);
    } catch (const Sub &s) {
        return s.c;
    } catch (Err &e) {
        return e.c + 1;
    } catch (int i) {
        return i;
    } catch (...) {
        work(0);
        throw;
    }
    return n;
}
struct A {
    virtual int f(int);
    int a;
};
struct B {
    virtual int g();
    int b;
};
struct C : virtual A, virtual B {
    int f(int);
    int g();
    int c;
};
int C::f(int x) { return a * x + c; }
int C::g() { return b + f(3); }
int member(C *c, int (C::*m)(int)) { return (c->*m)(c->g()); }
struct Bits {
    unsigned a : 3, b : 11, c : 18;
    long long d : 40;
};
int bits(Bits *b, int v) {
    b->b = v;
    b->d += v;
    b->a ^= b->c;
    return b->b + (int)b->d;
}
int recurse(int n) { return n < 2 ? n : recurse(n - 1) + recurse(n - 2); }
int tail(int n, int a) { return n ? tail(n - 1, a * n) : a; }
