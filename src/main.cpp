#include <iostream>
#include "vectorforge/kmeans.h"
using namespace std;

int main() {
    vector<vector<float>> points = {{1, 2}, {8, 9}, {2, 1}, {9, 8}};

    for (auto c : kmeans(points, 2, 10)) {
        cout << c[0] << " " << c[1] << "\n";
    }
}