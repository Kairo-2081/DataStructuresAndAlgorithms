// Benchmark for the AVL tree in "AVL Trees/2405010/AVLTree.h".
// Inserts, finds and erases N shuffled keys, for N = 10k, 100k and 1M, and runs std::set
// (a red-black tree) on the same keys as a reference. Prints nanoseconds per operation,
// the median of RUNS runs. Build and run with bench/run.sh.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <numeric>
#include <random>
#include <set>
#include <vector>
#include "../AVL Trees/2405010/AVLTree.h"

using Clock = std::chrono::steady_clock;

struct Result { double insert, find, erase; };

static double per_op(Clock::time_point a, Clock::time_point b, int n) {
    return std::chrono::duration<double, std::nano>(b - a).count() / n;
}

template <class Tree, class Insert, class Find, class Erase>
Result run(const std::vector<int> &keys, std::mt19937 &rng, Insert ins, Find fnd, Erase ers) {
    Tree t;
    std::vector<int> k = keys;
    const int n = (int)k.size();
    auto a = Clock::now();
    for (int x : k) ins(t, x);
    auto b = Clock::now();
    std::shuffle(k.begin(), k.end(), rng);
    long long found = 0;
    auto c = Clock::now();
    for (int x : k) found += fnd(t, x);
    auto d = Clock::now();
    if (found != n) { std::fprintf(stderr, "find missed %lld keys\n", n - found); std::exit(1); }
    std::shuffle(k.begin(), k.end(), rng);
    auto e = Clock::now();
    for (int x : k) ers(t, x);
    auto f = Clock::now();
    return {per_op(a, b, n), per_op(c, d, n), per_op(e, f, n)};
}

static double median(std::vector<double> v) {
    std::sort(v.begin(), v.end());
    return v[v.size() / 2];
}

int main(int argc, char **argv) {
    const int runs = argc > 1 ? std::atoi(argv[1]) : 3;
    std::mt19937 rng(42);
    std::printf("%-9s %-9s %10s %10s %10s\n", "keys", "tree", "insert", "find", "erase");
    for (int n : {10000, 100000, 1000000}) {
        std::vector<int> keys(n);
        std::iota(keys.begin(), keys.end(), 0);
        std::shuffle(keys.begin(), keys.end(), rng);
        for (int which = 0; which < 2; which++) {
            std::vector<double> in, fi, er;
            for (int r = 0; r < runs; r++) {
                Result x = which == 0
                    ? run<AVLTree<int>>(keys, rng,
                          [](AVLTree<int> &t, int v) { t.insert(v); },
                          [](AVLTree<int> &t, int v) { return (int)t.find(v); },
                          [](AVLTree<int> &t, int v) { t.erase(v); })
                    : run<std::set<int>>(keys, rng,
                          [](std::set<int> &t, int v) { t.insert(v); },
                          [](std::set<int> &t, int v) { return (int)t.count(v); },
                          [](std::set<int> &t, int v) { t.erase(v); });
                in.push_back(x.insert); fi.push_back(x.find); er.push_back(x.erase);
            }
            std::printf("%-9d %-9s %8.0f ns %8.0f ns %8.0f ns\n", n, which == 0 ? "AVLTree" : "std::set",
                        median(in), median(fi), median(er));
        }
    }
}
