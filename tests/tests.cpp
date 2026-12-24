#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include "vectorforge/ivf.h"
using namespace std;

int total = 0, passed = 0;

void check(bool ok, const string& name) {
    total++;
    if (ok) passed++;
    else cout << "FAILED: " << name << "\n";
}

bool close(float a, float b) {
    return fabs(a - b) < 0.0001f;
}

int main() {
    // metrics
    check(close(dotProduct({1, 2, 3}, {4, 5, 6}), 32), "dot product");
    check(close(euclideanDistance({1, 2, 3}, {4, 5, 6}), 5.19615f), "euclidean");
    check(close(cosineSimilarity({1, 2, 3}, {4, 5, 6}), 0.974632f), "cosine");
    check(close(cosineSimilarity({0, 0}, {1, 1}), 0), "cosine with zero vector");

    // brute-force
    vector<vector<float>> points = {{1, 9}, {9, 1}, {2, 8}, {8, 2}};
    VectorStore store;
    for (int i = 0; i < 4; i++) store.add(i + 1, points[i]);
    check(store.search({1, 9}, 1)[0].second == 1, "nearest vector");
    check(store.search({1, 9}, 10).size() == 4, "k bigger than size");

    // k-means parts
    check(nearestCentroid({8, 9}, {{0, 0}, {10, 10}}) == 1, "nearest centroid");
    vector<float> mean = meanVector({{1, 2}, {2, 3}, {3, 4}});
    check(close(mean[0], 2) && close(mean[1], 3), "mean vector");

    // IVF
    IVFIndex index;
    index.train(points, 2);
    for (int i = 0; i < 4; i++) index.add(i + 1, points[i]);
    auto expected = store.search({1, 8}, 4);
    check(index.search({1, 8}, 4, 2) == expected, "IVF with all groups equals brute-force");

    // save and load
    check(index.save("test_index.tmp"), "save");
    IVFIndex loaded;
    check(loaded.load("test_index.tmp"), "load");
    check(loaded.search({1, 8}, 4, 2) == expected, "same results after load");
    remove("test_index.tmp");

    cout << passed << "/" << total << " tests passed\n";
    return passed == total ? 0 : 1;
}