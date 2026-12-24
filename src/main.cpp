#include <iostream>
#include <random>
#include <set>
#include "vectorforge/ivf.h"
using namespace std;

int main() {
    mt19937 gen(42);  // har baar same random data
    uniform_real_distribution<float> dist(-1, 1);

    auto randomVector = [&]() {
        vector<float> v(16);
        for (float& x : v) x = dist(gen);
        return v;
    };

    // 1000 random vectors
    vector<vector<float>> points;
    for (int i = 0; i < 1000; i++) points.push_back(randomVector());

    VectorStore brute;
    IVFIndex ivf;
    ivf.train(points, 10);
    for (int i = 0; i < 1000; i++) {
        brute.add(i, points[i]);
        ivf.add(i, points[i]);
    }

    // 100 random queries
    vector<vector<float>> queries;
    for (int i = 0; i < 100; i++) queries.push_back(randomVector());

    for (int nprobe : {1, 2, 5, 10}) {
        int found = 0;
        for (auto& q : queries) {
            set<int> correct;
            for (auto r : brute.search(q, 10)) correct.insert(r.second);
            for (auto r : ivf.search(q, 10, nprobe)) found += correct.count(r.second);
        }
        cout << "nprobe " << nprobe << "  recall: " << found / 10.0 << "%\n";
    }
}