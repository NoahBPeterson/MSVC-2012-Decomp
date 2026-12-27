// A program for tools/plain.py --try. It is only compiled, never run: the standard library: templates, lambdas, containers, streams, a regular expression.
#include <algorithm>
#include <functional>
#include <map>
#include <regex>
#include <string>
#include <vector>
#include <sstream>
#include <memory>
struct Item {
    std::string name;
    double price;
    std::shared_ptr<int> stock;
};
bool cheap(const Item &a, const Item &b) { return a.price < b.price; }
std::map<std::string, std::vector<Item>> group(std::vector<Item> v) {
    std::map<std::string, std::vector<Item>> m;
    std::sort(v.begin(), v.end(), cheap);
    std::for_each(v.begin(), v.end(), [&](const Item &i) { m[i.name.substr(0, 1)].push_back(i); });
    return m;
}
int words(const std::string &s) {
    std::regex r("[a-z]+(\\d*)");
    int n = 0;
    for (std::sregex_iterator i(s.begin(), s.end(), r), e; i != e; ++i)
        ++n;
    return n;
}
std::string join(const std::vector<int> &v) {
    std::ostringstream o;
    for (size_t i = 0; i < v.size(); ++i)
        o << (i ? "," : "") << v[i];
    return o.str();
}
#include <list>
#include <set>
#include <numeric>
#include <iostream>
#include <fstream>
#include <unordered_map>
int count(std::istream &in) {
    std::unordered_map<std::string, int> m;
    std::string w;
    while (in >> w)
        ++m[w];
    int t = 0;
    for (auto &p : m)
        t += p.second * p.second;
    std::cout << t << std::endl;
    return t;
}
std::set<int> primes(int n) {
    std::set<int> s;
    for (int i = 2; i < n; ++i)
        if (std::none_of(s.begin(), s.end(), [i](int p) { return i % p == 0; }))
            s.insert(i);
    return s;
}
double mean(const std::list<double> &l) { return l.empty() ? 0 : std::accumulate(l.begin(), l.end(), 0.0) / l.size(); }
