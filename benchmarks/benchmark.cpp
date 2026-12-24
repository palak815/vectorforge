#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>
#include <random>
#include <set>
#include "vectorforge/ivf.h"
using namespace std;

double msSince(chrono::steady_clock::time_point start) {
    return chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
}

int main() {
    const int DIM = 128;
    mt19937 gen(42);
    uniform_real_distribution<float> dist(-1, 1);
    normal_distribution<float> noise(0, 0.3f);

    // 100 centers, har vector kisi ek ke aas-paas
    vector<vector<float>> centers(100, vector<float>(DIM));
    for (auto& c : centers)
        for (float& x : c) x = dist(gen);
    uniform_int_distribution<int> pick(0, 99);

    auto randomVector = [&]() {
        vector<float> v = centers[pick(gen)];
        for (float& x : v) x += noise(gen);
        return v;
    };

    ofstream csv("benchmarks/results.csv");
    csv << "vectors,method,recall,ms_per_query\n";

    for (int n : {1000, 10000, 100000}) {
        vector<vector<float>> points, queries;
        for (int i = 0; i < n; i++) points.push_back(randomVector());
        for (int i = 0; i < 100; i++) queries.push_back(randomVector());

        int groups = static_cast<int>(sqrt(n));
        VectorStore brute;
        IVFIndex ivf;

        auto start = chrono::steady_clock::now();
        ivf.train(points, groups);
        for (int i = 0; i < n; i++) ivf.add(i, points[i]);
        double buildMs = msSince(start);
        for (int i = 0; i < n; i++) brute.add(i, points[i]);

        double mb = n * (DIM * sizeof(float) + sizeof(int)) / 1e6;
        cout << "\n" << n << " vectors, " << groups << " groups\n";
        cout << "build: " << buildMs << " ms, data: about " << mb << " MB\n";

        vector<set<int>> correct(queries.size());
        start = chrono::steady_clock::now();
        for (size_t i = 0; i < queries.size(); i++)
            for (auto r : brute.search(queries[i], 10)) correct[i].insert(r.second);
        double ms = msSince(start) / 100;
        cout << "brute-force  time: " << ms << " ms\n";
        csv << n << ",brute,100," << ms << "\n";

        for (int nprobe : {1, 5, 10, 20}) {
            int found = 0;
            start = chrono::steady_clock::now();
            for (size_t i = 0; i < queries.size(); i++)
                for (auto r : ivf.search(queries[i], 10, nprobe)) found += correct[i].count(r.second);
            ms = msSince(start) / 100;
            cout << "nprobe " << nprobe << "  recall: " << found / 10.0 << "%  time: " << ms << " ms\n";
            csv << n << ",nprobe " << nprobe << "," << found / 10.0 << "," << ms << "\n";
        }
    }
}