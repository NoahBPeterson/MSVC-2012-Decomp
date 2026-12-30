#include "program.h"

int g_calls;

int main(int argc, char **argv)
{
    int n = argc > 1 ? atoi(argv[1]) : 2000;
    unsigned h = 17;
    double sum = 0;
    Node *root = 0;
    std::vector<float> a(n), b(n);
    std::map<int, int> classes;
    std::vector<std::string> names;
    for (int i = 0; i < n; i++) {
        a[i] = i * 0.5f;
        b[i] = (float)(n - i);
        Shape *shape = make(i % 5, i * 0.25, i + 1.0);
        sum += shape->area() * (shape->id() + 1);
        delete shape;
        classes[classify(i % 300)] += i;
        h = hash(&i, sizeof i, h) ^ (unsigned)mix(i, h, i % 7, 3);
        root = insert(root, (int)(h % 1000), sum);
        h += bits(((unsigned long long)h << 21) ^ i);
        if (i % 37 == 0) {
            char name[32];
            sprintf_s(name, "k%u", h % 5000);
            names.push_back(name);
        }
        h += guarded(i);
    }
    sum += kernel(&a[0], &b[0], n, 1.25f);
    sort_unique(names);
    for (auto it = classes.begin(); it != classes.end(); ++it)
        h = h * 31 + it->first * 7 + it->second;
    for (size_t i = 0; i < names.size(); i++)
        h = hash(names[i].c_str(), names[i].size(), h);
    int five = 5;
    printf("%u %.9g %.9g %d %d %d\n", h, sum, walk(root, 0), g_calls, seh(&five), seh(0));
    return 0;
}
