#include <iostream>
#include "vectorforge/ivf.h"
using namespace std;

int main() {
    vector<vector<float>> points = {{1, 9}, {9, 1}, {2, 8}, {8, 2}};

    IVFIndex index;
    index.train(points, 2);

    for (int i = 0; i < 4; i++) {
        index.add(i + 1, points[i]);
    }

    for (auto result : index.search({1, 8}, 2)) {
        cout << "ID: " << result.second << "  Score: " << result.first << "\n";
    }
}