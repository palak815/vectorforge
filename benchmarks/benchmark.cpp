#include <chrono>
#include <iostream>
#include <random>
#include <set>
#include "vectorforge/ivf.h"
using namespace std;

double msSince(chrono::steady_clock::time_point start) {
    return chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
}

int main() {
    mt19937 gen(42);
    uniform_real_distribution<float> dist(-1, 1);
    auto randomVector = [&]() {
        vector<float> v(16);
        for (float& x : v) x = dist(gen);
        return v;
    };

    vector<vector<float>> points, queries;
    for (int i = 0; i < 10000; i++) points.push_back(randomVector());
    for (int i = 0; i < 100; i++) queries.push_back(randomVector());

    VectorStore brute;
    IVFIndex ivf;
    ivf.train(points, 100);
    for (int i = 0; i < 10000; i++) {
        brute.add(i, points[i]);
        ivf.add(i, points[i]);
    }

    vector<set<int>> correct(queries.size());
    auto start = chrono::steady_clock::now();
    for (size_t i = 0; i < queries.size(); i++)
        for (auto r : brute.search(queries[i], 10)) correct[i].insert(r.second);
    cout << "brute-force: " << msSince(start) / 100 << " ms per query\n";

    for (int nprobe : {1, 5, 10, 20}) {
        int found = 0;
        start = chrono::steady_clock::now();
        for (size_t i = 0; i < queries.size(); i++)
            for (auto r : ivf.search(queries[i], 10, nprobe)) found += correct[i].count(r.second);
        double ms = msSince(start) / 100;
        cout << "nprobe " << nprobe << "  recall: " << found / 10.0 << "%  time: " << ms << " ms\n";
    }
}