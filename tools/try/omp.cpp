// A program for tools/plain.py --try. It is only compiled, never run: OpenMP, and a loop for the automatic parallelisation of /Qpar.
double total(const double *x, int n) {
    double s = 0;
#pragma omp parallel for reduction(+ : s) schedule(static, 16)
    for (int i = 0; i < n; ++i)
        s += x[i] * x[i];
    return s;
}
void grid(float *a, int w, int h) {
#pragma omp parallel
    {
        int mine = 0;
#pragma omp for schedule(dynamic) nowait
        for (int y = 1; y < h - 1; ++y)
            for (int x = 1; x < w - 1; ++x) {
                a[y * w + x] = (a[y * w + x - 1] + a[y * w + x + 1]) * .5f;
                ++mine;
            }
#pragma omp critical
        a[0] += mine;
#pragma omp barrier
#pragma omp single
        a[1] = 0;
    }
}
void matrix(double (*c)[100], double (*a)[100], double (*b)[100]) {
#pragma loop(hint_parallel(4))
    for (int i = 0; i < 100; ++i)
        for (int j = 0; j < 100; ++j)
            for (int k = 0; k < 100; ++k)
                c[i][j] += a[i][k] * b[k][j];
}
